#include "UI/Window/UIEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Shop/ItemDrawing.h"
#include "UI/Items/UIGradeEnchantWnd.h"
#include "Client/Mode/CMode.h"

#include "Client/Application/ApplicationWindow.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeDragState.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Tables/MessageTable.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Network/Packets/ModeResultEnums.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Json/JsonCppLoader.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include <cstring>

#include <windows.h>
#include <shellapi.h>
#include <timeapi.h>

#pragma pack(push, 1)
struct GradeEnchantSelectPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t index;
};

struct GradeEnchantRequestPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t index;
  /* 0004 */ int material;
  /* 0008 */ unsigned char useBlessing;
  /* 0009 */ int blessingCount;
  /* 000D */ unsigned char protect;
};

struct GradeEnchantClosePacket {
  /* 0000 */ std::int16_t id;
};
#pragma pack(pop)

// OFFSET: 0x007E6CC0
// FUNCTION: fn_51264
UIGradeEnchantWnd::~UIGradeEnchantWnd() = default;

// OFFSET: 0x007E68F0
// FUNCTION: fn_09738
UIGradeEnchantWnd::UIGradeEnchantWnd()
    : UIFrameWnd(0), startButton(nullptr), enhancedUpButton(nullptr), enhancedDownButton(nullptr), state(GRADEENCHANT_STATE_EMPTY), result(-1),
      itemFrameInterval(200), wheelFrameInterval(100), stateTick(0), wheelTick(0), itemFrame(1), wheelFrame(1), resultTick(0),
      selectedMaterial(-1), hoverMaterial(-1), materials(), protect(0), unknown_0111(0), blessingAmount(0), baseSuccessRate(0),
      messageIds(), item(0) {
  this->requestPending = 0;
  this->info = {};
  std::memset(&this->enchantOption, 0, sizeof this->enchantOption);
}

// OFFSET: 0x007E6A60
// FUNCTION: fn_09739
UIGradeEnchant_BtnEnhancedDown::UIGradeEnchant_BtnEnhancedDown() : UIBitmapButton() {
}

// OFFSET: 0x007E6AC0
// FUNCTION: fn_09740
UIGradeEnchant_BtnEnhancedUp::UIGradeEnchant_BtnEnhancedUp()
    : UIBitmapButton(), tooltipValue(0), tooltipEnabled(0) {
}

// OFFSET: 0x007E6B30
// FUNCTION: fn_09741
UIGradeEnchant_BtnStart::UIGradeEnchant_BtnStart() : UIBitmapButton() {
}

// OFFSET: 0x007E7500
// FUNCTION: fn_09749
void UIGradeEnchantWnd::DragAndDrop(int x, int y, std::intptr_t value) {
  const ModeDragState* drag = reinterpret_cast<const ModeDragState*>(value);
  if (x >= 53 && x <= 99 && y >= 114 && y <= 160 && drag->source == DRAG_ITEM_INVENTORY) {
    this->SendMsg(this, UM_REFRESHITEM, drag->id, 0, 0, 0);
  }

  g_modeMgr.GetGameMode()->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
}

// OFFSET: 0x007E6E00
// FUNCTION: fn_48526
UIGradeEnchant_BtnStart::~UIGradeEnchant_BtnStart() = default;

// OFFSET: 0x007E6DB0
// FUNCTION: fn_48525
UIGradeEnchant_BtnEnhancedUp::~UIGradeEnchant_BtnEnhancedUp() = default;

// OFFSET: 0x007E6D60
// FUNCTION: fn_48524
UIGradeEnchant_BtnEnhancedDown::~UIGradeEnchant_BtnEnhancedDown() = default;

// OFFSET: 0x007E7560
// FUNCTION: fn_09750
void UIGradeEnchantWnd::ResetItem() {
  this->requestPending = 0;
  this->itemFrame = 1;
  this->wheelFrame = 1;
  this->item = ITEM_INFO(0);

  this->materials.clear();
  this->selectedMaterial = -1;
  this->info = GradeEnchantInfo{};
  std::memset(&this->enchantOption, 0, sizeof this->enchantOption);
  this->blessingAmount = 0;
  this->protect = 0;
  this->baseSuccessRate = 0;
  this->resultTick = 0;

  this->SetResult(GRADEENCHANT_STATE_EMPTY, -1);
  this->Invalidate();
}

// OFFSET: 0x007E76A0
// FUNCTION: fn_09751
int UIGradeEnchantWnd::SelectedMaterialZeny() {
  if (this->item.itemIndex > 0 && this->materials.size() > 0 && this->selectedMaterial >= 0 &&
      this->materials.size() > static_cast<unsigned>(this->selectedMaterial)) {
    return this->materials[this->selectedMaterial].zeny;
  }

  return 0;
}

// OFFSET: 0x007E76F0
// FUNCTION: fn_48893
int UIGradeEnchantWnd::MaterialRowAt(int x, int y) {
  if (x < 158 || x > 393) {
    return -1;
  }

  if (y < 102 || y > 219) {
    return -1;
  }

  const int row = (y - 102) / 40;
  if (y > row * 40 + 139) {
    return -1;
  }

  if (row >= 3) {
    return -1;
  }

  return row;
}

// OFFSET: 0x007E7740
// FUNCTION: fn_09752
int UIGradeEnchantWnd::SuccessRate() {
  if (this->item.itemIndex <= 0) {
    return 0;
  }

  int rate = this->baseSuccessRate;
  if (this->blessingAmount > 0) {
    rate += this->blessingAmount / this->info.blessingStepAmount * this->info.bonusPerStep;
  }

  if (rate > 100) {
    rate = 100;
  }

  return rate;
}

// OFFSET: 0x007E7400
// FUNCTION: fn_46576
inline void UIGradeEnchant_BtnEnhancedDown::InitializeBitmaps() {
  this->SetBitmap("유저인터페이스\\grade_enchant\\btn_chance_down.bmp", BUTTON_STATE_NORMAL, 0);
  this->SetBitmap("유저인터페이스\\grade_enchant\\btn_chance_down_over.bmp", BUTTON_STATE_HOVER, 0);
  this->SetBitmap("유저인터페이스\\grade_enchant\\btn_chance_down_pick.bmp", BUTTON_STATE_PRESSED, 0);
  this->Resize(this->BitmapWidth(), this->BitmapHeight());
}

// OFFSET: 0x007E7450
// FUNCTION: fn_46577
inline void UIGradeEnchant_BtnEnhancedUp::InitializeBitmaps() {
  this->SetBitmap("유저인터페이스\\grade_enchant\\btn_chance_up.bmp", BUTTON_STATE_NORMAL, 0);
  this->SetBitmap("유저인터페이스\\grade_enchant\\btn_chance_up_over.bmp", BUTTON_STATE_HOVER, 0);
  this->SetBitmap("유저인터페이스\\grade_enchant\\btn_chance_up_pick.bmp", BUTTON_STATE_PRESSED, 0);
  this->Resize(this->BitmapWidth(), this->BitmapHeight());
}

// OFFSET: 0x007E74A0
// FUNCTION: fn_46578
inline void UIGradeEnchant_BtnStart::InitializeBitmaps() {
  this->SetBitmap("유저인터페이스\\grade_enchant\\btn_start.bmp", BUTTON_STATE_NORMAL, 0);
  this->SetBitmap("유저인터페이스\\grade_enchant\\btn_start_over.bmp", BUTTON_STATE_HOVER, 0);
  this->SetBitmap("유저인터페이스\\grade_enchant\\btn_start_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->SetBitmap("유저인터페이스\\grade_enchant\\btn_start_disable.bmp", BUTTON_STATE_DISABLED, 0);
  this->Resize(this->BitmapWidth(), this->BitmapHeight());
}

// OFFSET: 0x007E7780
// FUNCTION: fn_09753
void UIGradeEnchantWnd::OnCreate(int, int) {
  if (UIBitmapButton* close = this->AddCloseButton("", 0)) {
    close->Move(384, 20);
  }

  auto* title = new UIBasicButton();
  title->Configure(0x2A, LookupMessage(MSI_BOOK_CLOSE));
  title->Move(345, 299);
  title->SetId(ID_CANCEL);
  this->AddChild(title);

  UIGradeEnchant_BtnStart* start = new UIGradeEnchant_BtnStart();
  this->startButton = start;
  start->InitializeBitmaps();
  this->startButton->Move(35, 291);
  this->startButton->SetId(ID_OK);
  {
    UIGradeEnchant_BtnStart* button = this->startButton;
    button->SetDisabled(0);
    button->Invalidate();
  }
  this->AddChild(this->startButton);

  UIGradeEnchant_BtnEnhancedUp* enhancedUp = new UIGradeEnchant_BtnEnhancedUp();
  this->enhancedUpButton = enhancedUp;
  enhancedUp->InitializeBitmaps();
  this->enhancedUpButton->Move(158, 225);
  this->enhancedUpButton->SetId(ID_UP);
  {
    UIGradeEnchant_BtnEnhancedUp* button = this->enhancedUpButton;
    button->SetDisabled(0);
    button->Invalidate();
  }
  this->AddChild(this->enhancedUpButton);

  UIGradeEnchant_BtnEnhancedDown* enhancedDown = new UIGradeEnchant_BtnEnhancedDown();
  this->enhancedDownButton = enhancedDown;
  enhancedDown->InitializeBitmaps();
  this->enhancedDownButton->Move(158, 240);
  this->enhancedDownButton->SetId(ID_DOWN);
  {
    UIGradeEnchant_BtnEnhancedDown* button = this->enhancedDownButton;
    button->SetDisabled(0);
    button->Invalidate();
  }
  this->AddChild(this->enhancedDownButton);

  auto* help = new UIBitmapButton();
  help->SetBitmap("유저인터페이스\\basic_interface\\btn_help_normal.bmp", BUTTON_STATE_NORMAL, 0);
  help->SetBitmap("유저인터페이스\\basic_interface\\btn_help_over.bmp", BUTTON_STATE_HOVER, 0);
  help->SetBitmap("유저인터페이스\\basic_interface\\btn_help_pressed.bmp", BUTTON_STATE_PRESSED, 0);
  help->SetBitmap("유저인터페이스\\basic_interface\\btn_help_disabled.bmp", BUTTON_STATE_DISABLED, 0);
  help->SetSize(help->BitmapWidth(), help->BitmapHeight());
  help->Move(140, 100);
  help->SetTooltip(LookupMessage(MSI_CHECK_PROBABILITY));
  help->SetId(GRADEENCHANT_BUTTON_PROBABILITY);
  this->AddChild(help);
}

// OFFSET: 0x007E7BA0
// FUNCTION: fn_09754
void UIGradeEnchantWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
  this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\grade_enchant\\bg_grade_enchant.bmp"))), false);

  this->DrawBitmap(
    158, 142, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\btn_material.bmp").c_str()))),
    false
  );
  this->DrawBitmap(
    158, 182, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\btn_material.bmp").c_str()))),
    false
  );
  this->DrawBitmap(
    158, 102, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\btn_material.bmp").c_str()))),
    false
  );

  if (this->state == GRADEENCHANT_STATE_EMPTY) {
    this->DrawBitmap(
      152, 46, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\caution.bmp").c_str()))), true
    );
    this->DrawBitmap(
      152, 62, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\caution.bmp").c_str()))), true
    );
    this->DrawBitmap(
      152, 78, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\caution.bmp").c_str()))), true
    );

    this->DrawAlignedText(166, 46, LookupMessage(MSI_GRADE_ENCHANT_SUCCESS_REFINING_LEVEL_DISAPPEAR), 228, 0, 0x00A0ADC, 0, 0, 11, 1, 0);
    this->DrawAlignedText(166, 62, LookupMessage(MSI_GRADE_ENCHANT_SUCCESS_RANDOM_OPT_ENCHANT_KEEP), 228, 0, 0x5AEB00, 0, 0, 11, 1, 0);
    this->DrawAlignedText(166, 78, LookupMessage(MSI_GRADE_ENCHANT_FAILED_REFINING_RANDOM_OPT_ENCHANT_KEEP), 228, 0, 0x5AEB00, 0, 0, 11, 1, 0);
  }

  if (this->state == GRADEENCHANT_STATE_READY || this->state == GRADEENCHANT_STATE_RESULT) {
    this->DrawBitmap(
      192, 225, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\btn_unbroken.bmp").c_str()))),
      false
    );
    this->DrawBitmap(
      24, 54,
      static_cast<CBitmapRes*>(
        ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\bg_gradeitem%d.bmp", this->itemFrame).c_str()))
      ),
      false
    );

    if (this->hoverMaterial >= 0 && this->hoverMaterial != this->selectedMaterial) {
      this->DrawBitmap(
        158, this->hoverMaterial * 40 + 102,
        static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\btn_material_over.bmp").c_str()))),
        false
      );
    }

    if (this->selectedMaterial >= 0) {
      this->DrawBitmap(
        158, this->selectedMaterial * 40 + 102,
        static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\btn_material_pick.bmp").c_str()))),
        false
      );
    }

    char description[260];
    std::memset(description, 0, sizeof(description));
    int capacity = sizeof(description);

    int row = 0;
    for (auto material = this->materials.begin(); material != this->materials.end(); ++material, ++row) {
      const int y = row * 40 + 118;
      ITEM_INFO itemInfo;
      itemInfo.SetItemId(material->itemId);
      itemInfo.GetIdDisplayName(description, capacity, 0);
      this->DrawItemIcon(170, y - 9, itemInfo, 0);
      std::string text = FormatOwnedString(LookupMessage(MSI_BARTERITEM_NAME_COUNT), description, material->amount);
      this->DrawAlignedText(203, y, text, 180, 0, 0, 0, 0, 11, 0, 0);
    }

    if (this->info.blessingItemId > 0) {
      ITEM_INFO itemInfo;
      itemInfo.SetItemId(this->info.blessingItemId);
      itemInfo.GetIdDisplayName(description, capacity, 0);
      this->DrawItemIcon(195, 228, itemInfo, 0);
      std::string text = FormatOwnedString(LookupMessage(MSI_BARTERITEM_NAME_COUNT), description, this->blessingAmount);
      this->DrawAlignedText(228, 237, text, 160, 0, 0xFFFFFF, 0, 0, 11, 1, 1);
    }

    this->UpdateEnchantMessages();

    const int count = static_cast<int>(this->messageIds.size());
    if (count > 0) {
      for (int i = 0; i < 3; ++i) {
        if (i < count) {
          const int itemY = 46 + i * 16;
          this->DrawBitmap(
            152, itemY,
            static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\caution.bmp").c_str()))), true
          );
          const int msgId = this->messageIds[i];
          if (msgId == MSI_GRADE_ENCHANT_ITEM_PROTECT || msgId == MSI_GRADE_ENCHANT_ITEM_UNBREAKABLE) {
            this->DrawAlignedText(166, itemY, LookupMessage(msgId), 228, 0, 0x5AEB00, 0, 0, 11, 1, 0);
          } else {
            this->DrawAlignedText(166, itemY, LookupMessage(msgId), 228, 0, 0x00A0ADC, 0, 0, 11, 1, 0);
          }
        }
      }
    }

    std::string zeny = FormatOwnedString("%d", this->SelectedMaterialZeny());
    this->DrawAlignedText(307, 303, zeny, 120, 2, 0, 0, 0, 16, 1, 0);
  }

  if (this->state == GRADEENCHANT_STATE_RESULT) {
    this->DrawBitmap(
      56, 268,
      static_cast<CBitmapRes*>(
        ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\gradewheel%d.bmp", this->wheelFrame).c_str()))
      ),
      true
    );
  } else {
    this->DrawBitmap(
      56, 268, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\gradewheel%d.bmp", 1).c_str()))),
      true
    );
  }

  if (this->item.itemIndex > 0) {
    this->DrawItemIcon(64, 125, this->item, 0);
    if (0 < this->item.grade) {
      this->DrawBitmap(
        64, 137,
        static_cast<CBitmapRes*>(
          ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\grade_icon%d.bmp", this->item.grade).c_str()))
        ),
        true
      );
    }
  }

  switch (this->state) {
  case GRADEENCHANT_STATE_READY:
  case GRADEENCHANT_STATE_RESULT: {
    std::string rate = FormatOwnedString("%d%%", this->SuccessRate());
    this->DrawAlignedText(39, 88, rate, 74, 6, 0xFFFFFF, 0, 29, 28, 1, 1);
    break;
  }
  }
}

// OFFSET: 0x007E8960
// FUNCTION: fn_09755
void UIGradeEnchant_BtnEnhancedDown::Paint() {
  UIBitmapButton::Paint();
}

// OFFSET: 0x007E8970
// FUNCTION: fn_09756
void UIGradeEnchant_BtnEnhancedUp::Paint() {
  UIBitmapButton::Paint();
}

// OFFSET: 0x007E8980
// FUNCTION: fn_09757
void UIGradeEnchant_BtnStart::Paint() {
  UIBitmapButton::Paint();
}

// OFFSET: 0x007E8990
// FUNCTION: fn_09758
void UIGradeEnchantWnd::OnLBtnDblClk(int x, int y) {
  if (this->item.itemIndex > 0 && x >= 53 && x <= 99 && y >= 114 && y <= 160) {
    this->ResetItem();
  }
}

// OFFSET: 0x007E89C0
// FUNCTION: fn_09759
void UIGradeEnchantWnd::OnLBtnDown(int x, int y) {
  if (y < 38 && x > 141) {
    UIFrameWnd::OnLBtnDown(x, y);
    return;
  }

  if (this->state == GRADEENCHANT_STATE_READY && this->item.itemIndex > 0 && x >= 64 && x <= 110 && y >= 125 && y <= 171) {
    g_modeMgr.GetGameMode()->BeginDragItem(DRAG_GRADE_ENCHANT, this->item, 1, -1);
  }
}

// OFFSET: 0x007E8A30
// FUNCTION: fn_09760
void UIGradeEnchantWnd::OnLBtnUp(int x, int y) {
  if (y < 80 && x > 141) {
    UIFrameWnd::OnLBtnUp(x, y);
    return;
  }

  const int row = this->MaterialRowAt(x, y);
  if (row < 0 || static_cast<unsigned>(row) >= this->materials.size()) {
    return;
  }

  if (this->selectedMaterial != row) {
    if (this->blessingAmount > 0) {
      g_windowMgr.Confirm(LookupMessage(MSI_GRADE_ENCHANT_ADDITIONAL_SOURCE_RESET), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    }

    this->selectedMaterial = row;
    this->blessingAmount = 0;
    this->protect = 0;
  }

  this->Invalidate();
}

// OFFSET: 0x007E8B30
// FUNCTION: fn_09761
void UIGradeEnchantWnd::OnMouseHover(int x, int y) {
  this->hoverMaterial = this->MaterialRowAt(x, y);
}

// OFFSET: 0x007E8BB0
// FUNCTION: fn_09762
void UIGradeEnchant_BtnEnhancedUp::OnMouseHover(int x, int y) {
  if (this->tooltipValue == 0 || this->tooltipEnabled == 0) {
    return;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode == nullptr) {
    return;
  }

  this->m_tooltip = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_GRADE_ENCHANT_ENHANCED_UP), this->tooltipValue));

  int screenX = 0;
  int screenY = -20;
  this->ToScreen(screenX, screenY);

  mode->ShowTooltip(this->m_tooltip.c_str(), screenX, screenY, -1, false, true);
}

// OFFSET: 0x007E9870
// FUNCTION: fn_46633
inline void UIGradeEnchantWnd::ShowResultMessage() {
  switch (this->result) {
  case ENCHANTGRADE_UPGRADE_SUCCESS:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ITEM_GRADE_ENCHANT_SUCCEESS)), 0xFFFF00, 0, 0, 0);
    break;
  case ENCHANTGRADE_UPGRADE_FAILED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ITEM_GRADE_ENCHANT_FAIL)), 0xFFFF00, 0, 0, 0);
    break;
  case ENCHANTGRADE_UPGRADE_DOWNGRADE:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ITEM_GRADE_ENCHANT_FAIL_DOWNGRADE)), 0xFFFF00, 0, 0, 0);
    break;
  case ENCHANTGRADE_UPGRADE_BREAK:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ITEM_GRADE_ENCHANT_FAIL_BREAK)), 0xFFFF00, 0, 0, 0);
    break;
  case ENCHANTGRADE_UPGRADE_PROTECTED:
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ITEM_GRADE_ENCHANT_FAIL_PROTECT)), 0xFFFF00, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x007E8CC0
// FUNCTION: fn_09763
void UIGradeEnchantWnd::OnProcess() {
  const int frameCounts[3] = {6, 6, 5};
  if (frameCounts[this->state] <= this->itemFrame) {
    return;
  }

  const DWORD now = timeGetTime();
  if (now > this->itemFrameInterval + this->stateTick) {
    if (frameCounts[this->state] <= ++this->itemFrame) {
      this->itemFrame = 1;
    }
    this->stateTick = timeGetTime();
    this->Invalidate();
  }

  if (now > this->wheelFrameInterval + this->wheelTick) {
    if (++this->wheelFrame >= 4) {
      this->wheelFrame = 1;
    }
    this->wheelTick = timeGetTime();
    this->Invalidate();
  }

  if (this->state == GRADEENCHANT_STATE_RESULT && now >= this->resultTick + 3000) {
    this->ShowResultMessage();
    this->ResetItem();
  }

  const bool disabled = this->requestPending == 1 || this->item.itemIndex <= 0 || this->selectedMaterial == -1 ||
                        g_session.LookupClientItem(this->materials[this->selectedMaterial].itemId, 0).quantity <
                          this->materials[this->selectedMaterial].amount ||
                        g_session.m_zeny < this->SelectedMaterialZeny() || this->baseSuccessRate == 0;

  if (disabled) {
    {
      auto* startButton = this->startButton;
      startButton->SetDisabled(1);
      startButton->Invalidate();
    }
    this->startButton->SetState(BUTTON_STATE_DISABLED);
  } else {
    {
      auto* startButton = this->startButton;
      startButton->SetDisabled(0);
      startButton->Invalidate();
    }
    this->startButton->SetState(BUTTON_STATE_NORMAL);
  }
}

// OFFSET: 0x007E8FA0
// FUNCTION: fn_09764
void UIGradeEnchantWnd::OnRBtnDown(int x, int y) {
}

// OFFSET: 0x007E8FB0
// FUNCTION: fn_09765
void UIGradeEnchantWnd::OnRBtnUp(int x, int y) {
  if (y < 80 && x > 141) {
    return;
  }

  if (this->state == GRADEENCHANT_STATE_READY) {
    const int row = this->MaterialRowAt(x, y);
    if (row >= 0 && static_cast<unsigned>(row) < this->materials.size()) {
      UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
      if (window) {
        ITEM_INFO material = g_session.LookupClientItem(this->materials[row].itemId, 0);
        window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&material), 0, 0, 0);
      }
      return;
    }

    if (x >= 195 && x <= 219 && y >= 228 && y <= 252) {
      UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
      if (window) {
        ITEM_INFO blessing = g_session.LookupClientItem(this->info.blessingItemId, 0);
        window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&blessing), 0, 0, 0);
      }
    }
  }

  if (this->item.itemIndex > 0 && x >= 53 && x <= 99 && y >= 114 && y <= 160) {
    UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
    if (window) {
      window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&this->item), 0, 0, 0);
    }
  }
}

// OFFSET: 0x007E91D0
// FUNCTION: fn_09766
int UIGradeEnchantWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_COMMAND:
    switch (argument1) {
    case ID_OK:
      if (this->requestPending != 1 && this->item.itemIndex > 0 && this->selectedMaterial != -1) {
        if (g_session.LookupClientItem(this->materials[this->selectedMaterial].itemId, 0).quantity >= this->materials[this->selectedMaterial].amount) {
          if (g_session.m_zeny >= this->SelectedMaterialZeny()) {
            if (
              this->protect != 0 || this->blessingAmount != 0 ||
              g_windowMgr.Confirm(LookupMessage(MSI_GRADE_ENCHANT_ADDITIONAL_SOURCE_NOT_SELECT), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0) !=
                ID_NO
            ) {
              this->requestPending = 1;

              GradeEnchantRequestPacket packet;
              packet.id = ID_CZ_GRADE_ENCHANT_REQUEST;
              packet.index = static_cast<std::uint16_t>(this->item.itemIndex);
              packet.material = this->selectedMaterial;
              packet.useBlessing = this->blessingAmount > 0;
              packet.blessingCount = this->blessingAmount / this->info.blessingStepAmount;
              packet.protect = this->protect;
              GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
            }
          }
        }
      }
      break;
    case ID_CANCEL:
    case ID_CLOSE: {
      GradeEnchantClosePacket packet;
      packet.id = ID_CZ_GRADE_ENCHANT_CLOSE_UI;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
      g_windowMgr.CloseWindow(WID_GRADEENCHANTWND);
      break;
    }
    case ID_UP:
      if (this->info.blessingItemId > 0 && this->blessingAmount < this->info.maxBlessingSteps * this->info.blessingStepAmount &&
          g_session.LookupClientItem(this->info.blessingItemId, 0).quantity >= this->blessingAmount + this->info.blessingStepAmount) {
        this->blessingAmount += this->info.blessingStepAmount;
      }
      break;
    case ID_DOWN:
      if (this->info.blessingItemId > 0 && this->blessingAmount > 0) {
        this->blessingAmount -= this->info.blessingStepAmount;
      }
      break;
    case GRADEENCHANT_BUTTON_PROBABILITY:
      ShellExecuteA(hWnd, "open", LookupMessage(MSI_GRADE_ENCHANT_PROBABILITY_URL), nullptr, nullptr, SW_SHOWNORMAL);
      break;
    }
    break;
  case UM_REFRESHITEM:
    if (this->state == GRADEENCHANT_STATE_EMPTY || this->state == GRADEENCHANT_STATE_READY) {
      const int identity = argument1;
      const ITEM_INFO dropped = g_session.LookupClientItemByIdentity(identity);
      if (g_session.HasSwapEquipmentItem(dropped.itemIndex) == 1) {
        g_modeMgr.GetGameMode()->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
        return -1;
      }

      if (dropped.itemIndex > 0 && dropped.identified == 1) {
        GradeEnchantSelectPacket packet;
        packet.id = ID_CZ_GRADE_ENCHANT_SELECT_EQUIPMENT;
        packet.index = static_cast<std::uint16_t>(identity);
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
      }
    }
    break;
  }

  return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x007E9650
// FUNCTION: fn_09767
void UIGradeEnchantWnd::SetEnchantInfo(
  short index, int successRate, int materialCount, GradeEnchantInfo info, int enchantOption, int enchantOptionCount, const GradeEnchantMaterial* materials
) {
  switch (this->state) {
  case GRADEENCHANT_STATE_EMPTY:
  case GRADEENCHANT_STATE_READY: {
    if (-1 == index) {
      return;
    }

    const ITEM_INFO owned = g_session.LookupClientItemByIdentity(index);
    if (owned.itemIndex <= 0) {
      return;
    }

    this->item = owned;
    this->info = info;
    this->enchantOption = GradeEnchantOption{enchantOption, enchantOptionCount};
    this->materials.assign(materials, materials + materialCount);
    this->selectedMaterial = -1;
    this->blessingAmount = 0;
    this->baseSuccessRate = successRate;

    this->state = GRADEENCHANT_STATE_READY;
    this->result = -1;
    this->stateTick = timeGetTime();
    this->itemFrame = 1;
    this->enhancedUpButton->tooltipEnabled = 1;
    this->Invalidate();

    this->requestPending = 0;
    this->enhancedUpButton->tooltipValue = this->info.blessingStepAmount;
    break;
  }
  }
}

// OFFSET: 0x007E9910
// FUNCTION: fn_09768
void UIGradeEnchant_BtnEnhancedDown::Enable(unsigned char value) {
  if (value == 0) {
    g_windowMgr.ReleaseCapture();
  }

  this->m_disabled = value ^ 1;
  this->Invalidate();
  this->geometry.visible = value;
}

// OFFSET: 0x007E9950
// FUNCTION: fn_09769
void UIGradeEnchant_BtnEnhancedUp::Enable(unsigned char value) {
  if (value == 0) {
    g_windowMgr.ReleaseCapture();
  }

  this->m_disabled = value ^ 1;
  this->Invalidate();
  this->geometry.visible = value;
}

// OFFSET: 0x007E9990
// FUNCTION: fn_09770
void UIGradeEnchant_BtnStart::Enable(unsigned char value) {
  if (value == 0) {
    g_windowMgr.ReleaseCapture();
  }

  this->m_disabled = value ^ 1;
  this->Invalidate();
  this->geometry.visible = value;
}

// OFFSET: 0x007E99D0
// FUNCTION: fn_09771
void UIGradeEnchantWnd::SetResult(int state, int result) {
  this->state = state;
  this->result = result;
  this->stateTick = timeGetTime();
  this->itemFrame = 1;
  this->enhancedUpButton->tooltipEnabled = state != GRADEENCHANT_STATE_EMPTY;

  switch (state) {
  case GRADEENCHANT_STATE_RESULT:
    this->resultTick = this->stateTick;
    break;
  }

  this->Invalidate();
}

// OFFSET: 0x007E7050
// FUNCTION: fn_09748
void UIGradeEnchantWnd::UpdateEnchantMessages() {
  this->messageIds.clear();
  if (this->state == GRADEENCHANT_STATE_READY) {
    std::string message;
    if (this->baseSuccessRate == 0) {
      this->messageIds.push_back(MSI_GRADE_ENCHANT_REFINING_LEVEL_LACK);
      return;
    }

    if (this->selectedMaterial != -1 && this->materials[this->selectedMaterial].breakOnFailure == 0) {
      this->messageIds.push_back(MSI_GRADE_ENCHANT_ITEM_UNBREAKABLE);
    }

    if (this->selectedMaterial == -1) {
      this->messageIds.push_back(MSI_GRADE_ENCHANT_SOURCE_NOT_SELECT);
    }

    if (this->selectedMaterial != -1 &&
        g_session.LookupClientItem(this->materials[this->selectedMaterial].itemId, 0).quantity <
          this->materials[this->selectedMaterial].amount) {
      this->messageIds.push_back(MSI_GRADE_ENCHANT_SOURCE_ENOUGH);
    }

    if (g_session.m_zeny < this->SelectedMaterialZeny()) {
      this->messageIds.push_back(MSI_GRADE_ENCHANT_MONEY_ENOUGH);
    }

    if (static_cast<float>(g_session.m_weight) > static_cast<float>(g_session.m_maxWeight) * 0.7f ||
        g_session.GetNumInventoryItems() + g_session.CountDistinctEquippedItems() +
            g_session.CountDistinctCostumeItems() >=
          g_session.extraInventorySlots + 100) {
      this->messageIds.push_back(MSI_GRADE_ENCHANT_INVENTORY_ENOUGH);
    }

    if (this->selectedMaterial != -1 && this->materials[this->selectedMaterial].breakOnFailure == 1) {
      if (this->SuccessRate() < 100) {
        this->messageIds.push_back(MSI_GRADE_ENCHANT_ITEM_NOT_PROTECT);
      } else {
        this->messageIds.push_back(MSI_GRADE_ENCHANT_ITEM_UNBREAKABLE);
      }
    }

    if (this->selectedMaterial != -1 && this->materials[this->selectedMaterial].downgradeAmount > 0) {
      this->messageIds.push_back(MSI_GRADE_ENCHANT_ITEM_DOWNGRADE);
    }
  }
}
