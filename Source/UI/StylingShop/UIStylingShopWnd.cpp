#include "Client/Replay/Replay.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/WindowPolicy.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Client/Mode/ModeMgr.h"
#include "UI/StylingShop/UIStylingShopWnd.h"
#include "Client/Mode/ModeEvents.h"
#include "Client/Session/Session.h"
#include "Network/Packets/PacketId.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Tables/MessageTable.h"
#include "File/File.h"
#include "Network/Connection/Connection.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Script/LuaScript.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Window/UIWindowMgr.h"
#include <cstring>
#include <mbstring.h>
#include "Resource/MSGSTRINGID.h"
#include "Client/Mode/CMode.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "UI/Shop/UIMerchantShopTitle.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Text/ColoredText.h"

// OFFSET: 0x008238A0
// FUNCTION: fn_49287
// OFFSET: 0x00823FA0
// FUNCTION: fn_10304
UIAccessoryShowCase::~UIAccessoryShowCase() = default;

// OFFSET: 0x00823900
// FUNCTION: fn_49288
// OFFSET: 0x00824020
// FUNCTION: fn_10305
UIBasicStylingWnd::~UIBasicStylingWnd() = default;

// OFFSET: 0x00823970
// FUNCTION: fn_49289
// OFFSET: 0x00824120
// FUNCTION: fn_10307
UIDisplayCharacter::~UIDisplayCharacter() {
  this->m_jobs.clear();
}

// OFFSET: 0x00823A30
// FUNCTION: fn_49290
// OFFSET: 0x008241F0
// FUNCTION: fn_10308
UIMyStyleWnd::~UIMyStyleWnd() {
  this->SaveLikeList();
}

struct PACKET_CZ_CLOSE_UI_STYLINGSHOP {
  /* 0000 */ std::int16_t packetType;
};

// OFFSET: 0x00823BF0
// FUNCTION: fn_49291
// OFFSET: 0x00824460
// FUNCTION: fn_10313
UIStylingShopWnd::~UIStylingShopWnd() {
  PACKET_CZ_CLOSE_UI_STYLINGSHOP packet;
  packet.packetType = ID_CZ_CLOSE_UI_STYLINGSHOP;
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
}

// OFFSET: 0x00823BA0
// FUNCTION: fn_48541
UIStylingShopButton::~UIStylingShopButton() = default;

// OFFSET: 0x00823C90
// FUNCTION: fn_47478
UIStylingshopTabParentWnd::~UIStylingshopTabParentWnd() = default;

// OFFSET: 0x00829B50
// FUNCTION: fn_10341
void UIStylingshopTabParentWnd::OnCreate(int, int) {
}

// OFFSET: 0x00829B60
// FUNCTION: fn_10342
void UI2ndCostumeWnd::Paint() {
  this->ClearSurface(0xFFFFFFFF);
  for (int y = 230; y < 280; y += 25) {
    CBitmapRes* checkbox = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\styleshop\\checkbox.bmp")));
    if (checkbox) {
      this->DrawBitmap(13, y, checkbox, false);
    }
  }

  CBitmapRes* line = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\styleshop\\line_dotted_2px.bmp")));
  if (line) {
    this->DrawBitmap(249, 0, line, false);
  }
}

// OFFSET: 0x00829BE0
// FUNCTION: fn_10343
void UIAccessoryCusWnd::Paint() {
  this->ClearSurface(0xFFFFFFFF);
  CBitmapRes* line = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\styleshop\\line_dotted_2px.bmp")));
  if (line) {
    this->DrawBitmap(249, 5, line, false);
  }
}

// OFFSET: 0x00829C20
// FUNCTION: fn_10344
void UIAccessoryShowCase::Paint() {
  this->ClearSurface(0xFFFFFFFF);
}

// OFFSET: 0x00829C30
// FUNCTION: fn_10345
void UIBasicStylingWnd::Paint() {
  this->ClearSurface(0xFFFFFFFF);
  CBitmapRes* line = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\styleshop\\line_dotted_2px.bmp")));
  if (line) {
    this->DrawBitmap(249, 5, line, false);
  }

  CBitmapRes* background = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\styleshop\\bg_styling_color.bmp")));
  if (background) {
    this->DrawBitmap(71, 233, background, false);
  }
}

// OFFSET: 0x00829CA0
// FUNCTION: fn_10346
void UICostumeChangeWnd::Paint() {
  this->ClearSurface(0xFFFFFFFF);
  CBitmapRes* line = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\styleshop\\line_dotted_2px.bmp")));
  if (line) {
    this->DrawBitmap(249, 0, line, false);
  }

  this->DrawCenteredText(43, 248, g_session.GetJobName(this->m_display->job, -1), 161, 0, 11, 0, 0);
}

// INLINED
static void ClearChangedStyles(bool (&changed)[6]) {
  changed[STYLE_TABLE_HEAD_PALETTE - 1] = false;
  changed[STYLE_TABLE_HEAD_STYLE - 1] = false;
  changed[STYLE_TABLE_BODY_PALETTE - 1] = false;
  changed[STYLE_TABLE_TOP_ACCESSORY - 1] = false;
  changed[STYLE_TABLE_MID_ACCESSORY - 1] = false;
  changed[STYLE_TABLE_BOTTOM_ACCESSORY - 1] = false;
}

// OFFSET: 0x00827670
// FUNCTION: fn_10328
void UIShowInfoWnd::ResetCheckBoxes() {
  for (int i = 0; i < 8; ++i) {
    this->m_checks[i]->SetChecked(CHECKBOX_UNCHECKED);
    this->m_checks[i]->SetBitmaps("유저인터페이스\\styleshop\\check_able.bmp", "유저인터페이스\\styleshop\\Notcheck.bmp");
  }

  ClearChangedStyles(this->m_changed);
  this->costumeChanged = 0;
  for (unsigned int i = 0; i < this->m_list.size(); ++i) {
    this->m_list.clear();
  }
}

// OFFSET: 0x00829F30
// FUNCTION: fn_10348
void UIMyStyleWnd::Paint() {
  this->ClearSurface(0xFFFFFFFF);
  CBitmapRes* line = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\styleshop\\line_dotted_2px.bmp")));
  if (line) {
    this->DrawBitmap(-line->image.width - static_cast<int>(static_cast<float>(this->geometry.width) * -0.5f), 0, line, false);
  }
}

// OFFSET: 0x0082A020
// FUNCTION: fn_10350
void UISlotOfMyStyleWnd::Paint() {
}

// OFFSET: 0x0082A090
// FUNCTION: fn_10352
void UIStylingshopTabParentWnd::Paint() {
}

// OFFSET: 0x0082A0A0
// FUNCTION: fn_10353
void UISlotForSelectWnd::OnLBtnDblClk(int, int) {
  if (this->parent) {
    this->parent->SendMsg(nullptr, UM_REFRESH_PAGES, 0, 0, 0, 0);
  }
}

// OFFSET: 0x0082A0C0
// FUNCTION: fn_10354
void UI2ndCostumeCheckBox::OnLBtnDown(int x, int y) {
  if (this->m_disabled == 0 && this->geometry.state != CHECKBOX_CHECKED) {
    UICheckBox::OnLBtnDown(x, y);
  }
}

// OFFSET: 0x0082A0E0
// FUNCTION: fn_10355
void UISlotForSelectWnd::OnLBtnDown(int x, int y) {
  if (this->parent) {
    this->parent->SendMsg(nullptr, UM_COMMAND, this->geometry.id, x, y, 0);
  }
}

// OFFSET: 0x0082A110
// FUNCTION: fn_10356
void UIStylingShopButton::OnLBtnUp(int, int) {
  if (this->m_disabled != 0 || g_windowMgr.Capture() != this) {
    return;
  }

  this->geometry.state = BUTTON_STATE_PRESSED;
  if (this->parent) {
    if (g_windowMgr.WindowPolicy(3, this->parent->geometry.id) != 0) {
      int id = this->geometry.id;
      if (id == ID_OK || id == ID_SEARCH) {
        this->parent->RecordEditTexts();
        id = this->geometry.id;
      }

      this->parent->SendMsg(this, UM_COMMAND, id, this->m_argument, 0, 0);
    }
  } else {
    g_modeMgr.currentMode->SendMsg(MM_COMMAND, this->geometry.id, this->m_argument, 0, 0);
  }

  this->Invalidate();
  g_windowMgr.ReleaseCapture();
}

// OFFSET: 0x0082A1C0
// FUNCTION: fn_10357
void UIStylingShopButton::OnMouseHover(int, int) {
  if (!this->m_hoverName.empty()) {
    return;
  }

  int screenX = 0;
  int screenY = -20;
  this->ToScreen(screenX, screenY);
  g_modeMgr.currentMode->ShowTooltip("염색제거", screenX, screenY, -1, false, true);
}

// OFFSET: 0x0082A210
// FUNCTION: fn_10358
void UIStylingShopButton::OnMouseMove(int x, int y) {
  if (this->m_disabled == 0 && g_windowMgr.Capture() == this && x >= 0 && x < this->geometry.width && y >= 0 && y < this->geometry.height &&
      this->geometry.state != BUTTON_STATE_PRESSED) {
    this->geometry.state = BUTTON_STATE_PRESSED;
    this->Invalidate();
  }
}

// OFFSET: 0x0082A270
// FUNCTION: fn_10359
void UIStylingShopWnd::OnProcess() {
  for (std::map<UIWindow*, UIStylingshopTabParentWnd*>::iterator it = this->m_tabs.begin(); it != this->m_tabs.end(); ++it) {
    int id = it->first->geometry.id;
    if (id == ID_BASE) {
      it->second->tabVisible[0] = it->second->geometry.visible == 1;
    } else if (id == STYLINGSHOP_LAYOUT_2ND_COSTUME || id == STYLINGSHOP_TAB_COSTUME_CHANGE) {
      it->second->tabVisible[2] = it->second->geometry.visible == 1;
    }

    if (it->second->geometry.visible != 0) {
      if (it->first->geometry.id == STYLINGSHOP_TAB_FAVORITE) {
        return;
      }

      it->second->m_display->Invalidate();
    }
  }
}

// OFFSET: 0x0082A330
// FUNCTION: fn_10360
void UIAccBitmapButton::OnRBtnUp(int, int) {
  this->parent->SendMsg(this, UM_BMP_RBTN_UP, this->geometry.id, this->m_argument, 0, 0);
}

// OFFSET: 0x0082CCB0
// FUNCTION: fn_10366
int UI2ndCostumeWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message != UM_COMMAND) {
    return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  if (argument1 == ID_CHECK) {
    if (sender == this->m_showCheckBox) {
      if (this->m_display && this->m_hideCheckBox && this->m_showCheckBox->geometry.state != CHECKBOX_UNCHECKED) {
        this->m_display->job = 1;
        this->m_hideCheckBox->SetChecked(CHECKBOX_UNCHECKED);
        this->m_showInfo->Invalidate();
      }
    } else if (sender == this->m_hideCheckBox) {
      if (this->m_display && this->m_showCheckBox && this->m_hideCheckBox->geometry.state != CHECKBOX_UNCHECKED) {
        this->m_display->job = 0;
        this->m_showCheckBox->SetChecked(CHECKBOX_UNCHECKED);
        this->m_showInfo->Invalidate();
      }
    } else {
      this->m_showInfo->Invalidate();
    }
  }

  this->Invalidate();
  return 0;
}

// OFFSET: 0x0082CD70
// FUNCTION: fn_10367
int UIAccessoryCusWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message != UM_COMMAND) {
    return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  this->Invalidate();
  return 0;
}

// OFFSET: 0x0082D100
// FUNCTION: fn_10369
int UIBasicStylingWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message != UM_COMMAND) {
    return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  if (argument1 == STYLINGSHOP_BUTTON_PALETTE) {
    int count = 0;
    g_session.m_hotkeyScript->Call("StylingShop_GetSizeInTable", "s>d", "HeadPalette", &count);

    bool unselected = true;
    for (int i = 0; i < count; ++i) {
      if (sender == this->m_paletteButtons[i]) {
        unselected = false;
        bool coloring = true;
        if (g_session.IsDoramJob(g_session.GetDisplayJob()) == true) {
          g_session.m_hotkeyScript->Call("StylingShop_GetIsColoring_by_goods", "d>b", this->m_display->head, &coloring);
        }

        if (coloring == true) {
          this->m_display->headPalette = i + 1;
          this->m_display->Invalidate();
        } else {
          g_windowMgr.Confirm(LookupMessage(MSI_STYLING_SHOP_IS_NOT_COLORING_HEAD), MESSAGE_BOX_OK, false, false, 0, "메시지", 280, 120, 0);
        }
      } else {
        this->m_paletteButtons[i]->SetState(BUTTON_STATE_NORMAL);
      }
    }

    if (!unselected) {
      this->m_defaultPaletteButton->SetState(BUTTON_STATE_NORMAL);
    } else if (unselected == true && sender == this->m_defaultPaletteButton) {
      this->m_display->headPalette = 0;
      this->m_display->Invalidate();
    }

    this->Invalidate();
    this->m_showInfo->Invalidate();
  }

  this->Invalidate();
  return 0;
}

// OFFSET: 0x0082D3A0
// FUNCTION: fn_10370
int UICostumeChangeWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  UIWindow* preview = g_windowMgr.LookupWindow(WID_STYLINGSHOPWND);
  if (message != UM_COMMAND) {
    return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  switch (argument1) {
  case STYLINGSHOP_BUTTON_JOB_PREV:
    this->m_display->SelectPreviousJob();
    break;
  case STYLINGSHOP_BUTTON_JOB_NEXT:
    this->m_display->SelectNextJob();
    break;
  }

  this->Invalidate();
  if (preview) {
    preview->InvalidateChildren();
  }

  return 0;
}

// OFFSET: 0x0082D980
// FUNCTION: fn_10372
int UIMyStyleWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  if (message != UM_COMMAND) {
    if (message != UM_REFRESH_PAGES) {
      return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
    }

    UIStylingShopWnd* shop = static_cast<UIStylingShopWnd*>(g_windowMgr.LookupWindow(WID_STYLINGSHOPWND));
    if (this->m_slots[this->m_selectedSlot]) {
      UIDisplayCharacter* display = this->m_slots[this->m_selectedSlot]->m_display;
      shop->CopyFavoriteStyles(display);
      shop->Invalidate();
    }
  } else {
    switch (argument1) {
    case ID_CLOSE:
      if (g_windowMgr.Confirm(LookupMessage(MSI_STYLING_SHOP_DELETE_CHAR), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) != ID_NO) {
        for (int i = 0; i < 2; ++i) {
          if (sender == this->deleteStyleButtons[i]) {
            this->RemoveChild(this->m_slots[i], 1);
            this->m_slots[i] = nullptr;
            this->deleteStyleButtons[i]->Enable(0);
            this->rotateLeftButtons[i]->Enable(0);
            this->rotateRightButtons[i]->Enable(0);
          }
        }
        this->Invalidate();
      }
      break;
    case ID_SLOT:
      this->SelectSlotAt(argument2, argument3);

      for (int i = 0; i < 2; ++i) {
        if (this->m_slots[i]) {
          if (i == this->m_selectedSlot) {
            if (UIDisplayCharacter* display = this->m_slots[i]->m_display) {
              display->shadowBitmapName = "유저인터페이스\\styleshop\\shadow_chr_on.bmp";
              display->Invalidate();
            }
          } else if (UIDisplayCharacter* display = this->m_slots[i]->m_display) {
            display->shadowBitmapName = "유저인터페이스\\styleshop\\shadow_chr_off.bmp";
            display->Invalidate();
          }
          this->m_slots[i]->InvalidateChildren();
        }
      }
      this->Invalidate();
      break;
    case ID_RIGHT:
    case ID_LEFT:
      for (int i = 0; i < 2; ++i) {
        if (sender == this->rotateLeftButtons[i] || sender == this->rotateRightButtons[i]) {
          this->m_slots[i]->m_display->SendMsg(nullptr, UM_COMMAND, argument1, 0, 0, 0);
        }
      }
      break;
    }
  }

  this->Invalidate();
  return 0;
}

// OFFSET: 0x0082DC60
// FUNCTION: fn_10373
int UIShowInfoWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  if (message != UM_COMMAND) {
    return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  if (argument1 == ID_BUTTON1) {
    this->Invalidate();
  }

  return 0;
}

// OFFSET: 0x0082DC90
// FUNCTION: fn_10374
int UISlotOfMyStyleWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message != UM_COMMAND) {
    return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  this->Invalidate();
  return 0;
}

// OFFSET: 0x0082E010
// FUNCTION: fn_10376
int UIStylingshopTabParentWnd::SendMsg(UIWindow*, int, std::intptr_t, std::intptr_t, std::intptr_t, std::intptr_t) {
  return 0;
}

// OFFSET: 0x00827610
// FUNCTION: fn_10327
void UIDisplayCharacter::LoadSessionStyle() {
  this->robe = g_session.m_robe;
  this->head = g_session.m_head;
  this->job = g_session.m_bodyCostume;
  this->headPalette = g_session.m_headPalette;
  this->bodyStyle = g_session.m_bodyStyle;
  this->topAccessory = g_session.m_accessory2;
  this->middleAccessory = g_session.m_accessory3;
  this->bottomAccessory = g_session.m_accessory;
}

// OFFSET: 0x00822C60
// FUNCTION: fn_10286
UI2ndCostumeWnd::UI2ndCostumeWnd() : UIStylingshopTabParentWnd(), m_hideCheckBox(nullptr), m_showCheckBox(nullptr) {
}

// OFFSET: 0x00822E00
// FUNCTION: fn_10287
UIBasicStylingWnd::UIBasicStylingWnd() : UIStylingshopTabParentWnd() {
}

// OFFSET: 0x00822EA0
// FUNCTION: fn_10288
UICostumeChangeWnd::UICostumeChangeWnd() : UIStylingshopTabParentWnd() {
}

// OFFSET: 0x00822F20
// FUNCTION: fn_10289
UIDisplayCharacter::UIDisplayCharacter()
    : UIWindow(0), slotNumber(0), direction(0), robe(0), head(0), job(0), headPalette(0), bodyStyle(0), topAccessory(0), middleAccessory(0),
      bottomAccessory(0), hideFavoriteButton(false), topAccessoryItemId(0), middleAccessoryItemId(0), bottomAccessoryItemId(0) {
  std::memset(&this->shadow, 0, sizeof(this->shadow));
  this->shadowBitmapName = "유저인터페이스\\styleshop\\shadow_chr_off.bmp";
}

// OFFSET: 0x00823050
// FUNCTION: fn_48558
UIDisplayCharacter::UIDisplayCharacter(bool hideFavoriteButton)
    : UIWindow(0), slotNumber(0), direction(0), robe(0), head(0), job(0), headPalette(0), bodyStyle(0), topAccessory(0), middleAccessory(0),
      bottomAccessory(0), hideFavoriteButton(hideFavoriteButton), topAccessoryItemId(0), middleAccessoryItemId(0), bottomAccessoryItemId(0) {
  std::memset(&this->shadow, 0, sizeof(this->shadow));
  this->shadowBitmapName = "유저인터페이스\\styleshop\\shadow_chr_off.bmp";
}

// OFFSET: 0x00823CE0
// FUNCTION: fn_10298
void UIDisplayCharacter::CopyStyle(const UIDisplayCharacter* other) {
  this->slotNumber = other->slotNumber;
  this->direction = other->direction;
  this->robe = other->robe;
  this->head = other->head;
  this->job = other->job;
  this->headPalette = other->headPalette;
  this->bodyStyle = other->bodyStyle;
  this->topAccessory = other->topAccessory;
  this->middleAccessory = other->middleAccessory;
  this->bottomAccessory = other->bottomAccessory;
  this->topAccessoryItemId = other->topAccessoryItemId;
  this->middleAccessoryItemId = other->middleAccessoryItemId;
  this->bottomAccessoryItemId = other->bottomAccessoryItemId;
  this->Invalidate();
}

// OFFSET: 0x00825B80
// FUNCTION: fn_51526
bool UISlotOfMyStyleWnd::IsSameStyle(const UIDisplayCharacter* display) const {
  return this->m_display->head == display->head && this->m_display->headPalette == display->headPalette && this->m_display->bodyStyle == display->bodyStyle &&
         this->m_display->topAccessory == display->topAccessory && this->m_display->middleAccessory == display->middleAccessory &&
         this->m_display->bottomAccessory == display->bottomAccessory && this->m_display->job == display->job;
}

// OFFSET: 0x00825C00
// FUNCTION: fn_51528
bool UIMyStyleWnd::IsSavedStyle(const UIDisplayCharacter* display) const {
  for (int i = 0; i < 2; ++i) {
    if (this->m_slots[i] && this->m_slots[i]->IsSameStyle(display)) {
      return true;
    }
  }
  return false;
}

// OFFSET: 0x00824760
// FUNCTION: fn_10315
void UIStylingShopWnd::RefreshFavoriteButton() {
  UIStylingshopTabParentWnd* visibleTab = nullptr;
  for (std::map<UIWindow*, UIStylingshopTabParentWnd*>::iterator it = this->m_tabs.begin(); it != this->m_tabs.end(); ++it) {
    if (it->second->geometry.visible == 1) {
      if (it->first->geometry.id == STYLINGSHOP_TAB_FAVORITE) {
        return;
      }

      visibleTab = it->second;
    }
  }

  for (std::map<UIWindow*, UIStylingshopTabParentWnd*>::iterator it = this->m_tabs.begin(); it != this->m_tabs.end(); ++it) {
    if (it->first->geometry.id == STYLINGSHOP_TAB_FAVORITE) {
      UIMyStyleWnd* myStyle = static_cast<UIMyStyleWnd*>(it->second);
      UIDisplayCharacter* display = visibleTab->m_display;
      const bool favorite = myStyle->IsSavedStyle(display);
      void (UIStylingshopTabParentWnd::*updateFn)(const bool&) = &UIStylingshopTabParentWnd::UpdateFavoriteButton;
      (visibleTab->*updateFn)(favorite);
    }
  }
}

// OFFSET: 0x00824590
// FUNCTION: fn_52020
void UIDisplayCharacter::SetHighlighted(bool highlighted) {
  const char* name = "유저인터페이스\\styleshop\\shadow_chr_off.bmp";
  if (highlighted == true) {
    name = "유저인터페이스\\styleshop\\shadow_chr_on.bmp";
  }

  this->shadowBitmapName = name;
  this->Invalidate();
}

// OFFSET: 0x008245C0
// FUNCTION: fn_52024
void UIStylingshopTabParentWnd::SetHighlighted(bool highlighted) {
  if (this->m_display) {
    this->m_display->SetHighlighted(highlighted);
  }
}

// OFFSET: 0x008245F0
// FUNCTION: fn_49016
void UIDisplayCharacter::UpdateFavoriteButton(const bool& favorite) {
  UIStylingShopWnd* shop = static_cast<UIStylingShopWnd*>(g_windowMgr.LookupWindow(WID_STYLINGSHOPWND));
  if (!shop) {
    return;
  }

  bool full = false;
  std::map<UIWindow*, UIStylingshopTabParentWnd*>::iterator it = shop->m_tabs.begin();
  while (it != shop->m_tabs.end()) {
    if (it->first->geometry.id == STYLINGSHOP_TAB_FAVORITE) {
      UIMyStyleWnd* myStyle = static_cast<UIMyStyleWnd*>(it->second);
      full = myStyle->IsFull();
      break;
    }
    ++it;
  }

  if (!full) {
    this->m_favoriteButton->SetTooltip("");
  }

  this->m_favoriteButton->m_argument = 0;
  this->m_favoriteButton->SetBitmap("유저인터페이스\\styleshop\\btn_favorite_off.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_favoriteButton->SetBitmap("유저인터페이스\\styleshop\\btn_favorite_off.bmp", BUTTON_STATE_HOVER, 0);
  this->m_favoriteButton->SetBitmap("유저인터페이스\\styleshop\\btn_favorite_off.bmp", BUTTON_STATE_PRESSED, 0);
  if (favorite == true) {
    this->m_favoriteButton->m_argument = 1;
    this->m_favoriteButton->SetBitmap("유저인터페이스\\styleshop\\btn_favorite_on.bmp", BUTTON_STATE_NORMAL, 0);
    this->m_favoriteButton->SetBitmap("유저인터페이스\\styleshop\\btn_favorite_on.bmp", BUTTON_STATE_HOVER, 0);
    this->m_favoriteButton->SetBitmap("유저인터페이스\\styleshop\\btn_favorite_on.bmp", BUTTON_STATE_PRESSED, 0);
  }

  this->m_favoriteButton->Invalidate();
}

// OFFSET: 0x00824900
// FUNCTION: fn_10316
void UIStylingshopTabParentWnd::UpdateFavoriteButton(const bool& favorite) {
  UIDisplayCharacter* display = this->m_display;
  if (!display) {
    return;
  }

  display->UpdateFavoriteButton(favorite);
}

// OFFSET: 0x00824A80
// FUNCTION: fn_48907
bool UIMyStyleWnd::AddStyle(UIDisplayCharacter* display) {
  int index = 0;
  for (; index < 2; ++index) {
    if (this->m_slots[index] == nullptr) {
      break;
    }
  }
  if (index >= 2) {
    return false;
  }

  UISlotOfMyStyleWnd* slot = new UISlotOfMyStyleWnd();
  slot->SetSize(static_cast<int>(this->geometry.width * 0.5 - 3.0), this->geometry.height + 25);
  slot->Move(static_cast<int>(this->geometry.width * 0.5 * index), 0);
  display->slotNumber = index;
  slot->m_display->CopyStyle(display);
  this->AddChildFront(slot);
  this->m_slots[index] = slot;
  this->deleteStyleButtons[index]->Enable(1);
  this->rotateLeftButtons[index]->Enable(1);
  this->rotateRightButtons[index]->Enable(1);
  return true;
}

// OFFSET: 0x00824BF0
// FUNCTION: fn_10317
bool UIStylingShopWnd::AddToMyStyle() {
  UIDisplayCharacter* display = nullptr;
  for (std::map<UIWindow*, UIStylingshopTabParentWnd*>::iterator it = this->m_tabs.begin(); it != this->m_tabs.end(); ++it) {
    if (it->second->geometry.visible == 1) {
      display = it->second->m_display;
    }
  }

  for (std::map<UIWindow*, UIStylingshopTabParentWnd*>::iterator it = this->m_tabs.begin(); it != this->m_tabs.end(); ++it) {
    if (it->first->geometry.id == STYLINGSHOP_TAB_FAVORITE) {
      UIMyStyleWnd* myStyle = static_cast<UIMyStyleWnd*>(it->second);
      return myStyle->AddStyle(display);
    }
  }

  return false;
}

// OFFSET: 0x00824E30
// FUNCTION: fn_50873
void UIStylingShopWnd::CopyFavoriteStyles(const UIDisplayCharacter* display) {
  for (std::map<UIWindow*, UIStylingshopTabParentWnd*>::iterator it = this->m_tabs.begin(); it != this->m_tabs.end(); ++it) {
    if (it->first->geometry.id == STYLINGSHOP_TAB_FAVORITE && it->second->geometry.visible == 1) {
      this->m_preview->CopyStyle(display);
      this->SendMsg(nullptr, UM_COMMAND, ID_BASE, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00825790
// FUNCTION: fn_10319
bool UIStylingshopTabParentWnd::IsBuyable() const {
  return this->m_showInfo->m_buyable;
}

// OFFSET: 0x008257A0
// FUNCTION: fn_48912
bool UIMyStyleWnd::IsBuyable() const {
  if (this->m_selectedSlot < 2) {
    UISlotOfMyStyleWnd* slot = this->m_slots[this->m_selectedSlot];
    if (slot) {
      return slot->IsBuyable();
    }
    return false;
  }
  return false;
}

// OFFSET: 0x008257D0
// FUNCTION: fn_48913
bool UIStylingShopWnd::RefreshBuyButton() {
  for (auto it = this->m_tabs.begin(); it != this->m_tabs.end(); ++it) {
    if (it->first->geometry.id == STYLINGSHOP_TAB_FAVORITE) {
      UIMyStyleWnd* myStyle = static_cast<UIMyStyleWnd*>(it->second);
      this->SetBuyEnabled(myStyle->IsBuyable());
    }
  }
  return false;
}

// OFFSET: 0x008267C0
// FUNCTION: fn_48914
bool UIStylingshopTabParentWnd::IsTabVisible(unsigned int index) const {
  if (index <= 4) {
    return this->tabVisible[index];
  }
  return false;
}

// OFFSET: 0x00827750
// FUNCTION: fn_10329
void UIStylingShopWnd::SetBuyEnabled(bool enabled) {
  if (!enabled) {
    this->m_buyButton->m_argument = 1;
    this->m_buyButton->SetBitmap("유저인터페이스\\styleshop\\btn_buy_disable.bmp", BUTTON_STATE_NORMAL, 0);
    this->m_buyButton->SetBitmap("유저인터페이스\\styleshop\\btn_buy_disable.bmp", BUTTON_STATE_HOVER, 0);
    this->m_buyButton->SetBitmap("유저인터페이스\\styleshop\\btn_buy_disable.bmp", BUTTON_STATE_PRESSED, 0);
  } else {
    this->m_buyButton->m_argument = 0;
    this->m_buyButton->SetBitmap("유저인터페이스\\styleshop\\btn_buy_out.bmp", BUTTON_STATE_NORMAL, 0);
    this->m_buyButton->SetBitmap("유저인터페이스\\styleshop\\btn_buy_over.bmp", BUTTON_STATE_HOVER, 0);
    this->m_buyButton->SetBitmap("유저인터페이스\\styleshop\\btn_buy_down.bmp", BUTTON_STATE_PRESSED, 0);
  }

  this->m_buyButton->Invalidate();
}

// OFFSET: 0x0082A030
// FUNCTION: fn_10351
void UIStylingShopWnd::Paint() {
  this->RefreshFavoriteButton();
  this->ClearSurface(0xFFFFFFFF);
  this->DrawTitleBar(true, LookupMessage(MSI_STYLING_SHOP), 0);
  CBitmapRes* background = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\styleshop\\bg_styling.bmp")));
  if (background) {
    this->DrawBitmap(0, 0, background, false);
  }
}

// OFFSET: 0x00825910
// FUNCTION: fn_10320
void UIShowInfoWnd::CheckColoringGoods(bool* coloring) {
  if (g_session.IsDoramJob(g_session.GetDisplayJob()) == true) {
    g_session.m_hotkeyScript->Call("StylingShop_GetIsColoring_by_goods", "d>b", this->m_display->head, coloring);
  }

  if (*coloring &&
      !((this->m_changed[0] == true && this->m_display->headPalette == g_session.m_headPalette) ||
        (this->m_changed[1] == true && this->m_display->head == g_session.m_head) ||
        (this->costumeChanged == 1 && this->m_display->job == g_session.m_bodyCostume) ||
        (this->m_changed[2] == true && this->m_display->bodyStyle == g_session.m_bodyStyle) ||
        (this->m_changed[3] == true && (this->m_display->topAccessory == g_session.m_accessory2 ||
                                        this->m_display->topAccessory == 0)) ||
        (this->m_changed[4] == true && (this->m_display->middleAccessory == g_session.m_accessory3 ||
                                        this->m_display->middleAccessory == 0)) ||
        (this->m_changed[5] == true && (this->m_display->bottomAccessory == g_session.m_accessory ||
                                        this->m_display->middleAccessory == 0)))) {
    return;
  }

  for (unsigned int i = 0; i < this->m_list.size(); ++i) {
    this->m_checks[i]->SetTooltip("");
    this->m_checks[i]->SetChecked(CHECKBOX_UNCHECKED);
  }
  this->m_list.clear();
  ClearChangedStyles(this->m_changed);
  this->costumeChanged = 0;
}

// OFFSET: 0x00826E50
// FUNCTION: fn_10325
void UIDisplayCharacter::LoadCostumes() {
  int costume = g_session.m_bodyCostume;
  const int job = g_session.m_job;
  if (costume == 0 || costume == 1) {
    costume = job;
    g_session.m_bodyCostume = costume;
  }

  this->job = costume;
  int count = 0;
  if (g_session.m_hotkeyScript->Call("StylingShop_GetCostumeSize", "d>d", job, &count) == true) {
    int value = 0;
    int key = 0;
    for (int i = 0; i < count; ++i) {
      if (g_session.m_hotkeyScript->Call("StylingShop_GetChangeCostume", "dd>dd", job, value, &key, &value) == true) {
        this->m_jobs.try_emplace(key, value);
      }
    }
  }
}

#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemDescriptionCopy.h"

// OFFSET: 0x0082E0B0
// FUNCTION: fn_10377
void UIShowInfoWnd::ArrangeCheckBoxes(const int& layout) {
  switch (layout) {
  case STYLINGSHOP_TAB_FAVORITE:
    this->m_checkTop = 1;
    this->paymentFontSize = 11;
    this->m_paymentLayout.textX = 24;
    this->m_paymentLayout.textYOffset = 0;
    this->m_offBitmap = "유저인터페이스\\styleshop\\checkbox_mini_off.bmp";
    for (int row = static_cast<int>(this->m_list.size()); row < 4; ++row) {
      for (int column = static_cast<int>(this->m_list.size()); column < 2; ++column) {
        this->m_checks[row * 2 + column]->SetBitmaps("유저인터페이스\\styleshop\\checkbox_mini_on.bmp", "유저인터페이스\\styleshop\\checkbox_mini_non.bmp");
        this->m_checks[row * 2 + column]->Move(column * 105 + 7, row > 0 ? this->geometry.height / 8 * row + this->m_checkTop : this->m_checkTop);
      }
    }
    break;
  case ID_BASE:
    this->m_checkTop = 6;
    this->paymentFontSize = 12;
    this->showPaymentItems = 1;
    this->showDottedLines = 1;
    this->showPayments = 1;
    this->m_paymentLayout.iconX = 41;
    this->m_paymentLayout.iconYOffset = -2;
    this->m_paymentLayout.textX = 68;
    this->m_paymentLayout.textYOffset = 6;
    this->m_offBitmap = "유저인터페이스\\styleshop\\checkbox_off.bmp";
    for (int i = static_cast<int>(this->m_list.size()); i < 8; ++i) {
      this->m_checks[i]->SetBitmaps("유저인터페이스\\styleshop\\check_able.bmp", "유저인터페이스\\styleshop\\Notcheck.bmp");
      this->m_checks[i]->Move(20, this->geometry.height / 8 * i + this->m_checkTop);
    }
    break;
  case STYLINGSHOP_TAB_ACCESSORY:
    this->m_checkTop = 1;
    this->paymentFontSize = 11;
    this->m_paymentLayout.textX = 24;
    this->m_paymentLayout.textYOffset = 0;
    this->m_offBitmap = "유저인터페이스\\styleshop\\checkbox_mini_off.bmp";
    for (int row = static_cast<int>(this->m_list.size()); row < 4; ++row) {
      for (int column = static_cast<int>(this->m_list.size()); column < 2; ++column) {
        this->m_checks[row * 2 + column]->SetBitmaps("유저인터페이스\\styleshop\\checkbox_mini_on.bmp", "유저인터페이스\\styleshop\\checkbox_mini_non.bmp");
        this->m_checks[row * 2 + column]->Move(column * 105 + 7, row > 0 ? this->geometry.height / 8 * row + this->m_checkTop : this->m_checkTop);
      }
    }
    break;
  case STYLINGSHOP_LAYOUT_2ND_COSTUME:
  case STYLINGSHOP_TAB_COSTUME_CHANGE:
    this->m_checkTop = 6;
    this->paymentFontSize = 12;
    this->showPaymentItems = 1;
    this->showDottedLines = 1;
    this->showPayments = 1;
    this->m_paymentLayout.iconX = 41;
    this->m_paymentLayout.iconYOffset = -2;
    this->m_paymentLayout.textX = 68;
    this->m_paymentLayout.textYOffset = 6;
    this->m_offBitmap = "유저인터페이스\\styleshop\\checkbox_off.bmp";
    for (int i = static_cast<int>(this->m_list.size()); i < 8; ++i) {
      this->m_checks[i]->SetBitmaps("유저인터페이스\\styleshop\\check_able.bmp", "유저인터페이스\\styleshop\\Notcheck.bmp");
      this->m_checks[i]->Move(20, this->geometry.height / 8 * i + this->m_checkTop);
    }
    break;
  }
}

// OFFSET: 0x0082E500
// FUNCTION: fn_10378
void UIAccessoryShowCase::ToggleStylingAccessory(int itemId, int slot) {
  UIStylingShopWnd* shop = static_cast<UIStylingShopWnd*>(g_windowMgr.LookupWindow(WID_STYLINGSHOPWND));
  UIStylingshopTabParentWnd* tab = shop->GetAccessoryTab();

  ITEM_DESC desc = FindItemDescription(itemId);
  switch (slot) {
  case STYLING_ACCESSORY_TOP:
    tab->m_display->ToggleTopAccessory(desc.viewId, itemId);
    break;
  case STYLING_ACCESSORY_MID:
    tab->m_display->ToggleMiddleAccessory(desc.viewId, itemId);
    break;
  case STYLING_ACCESSORY_LOW:
    tab->m_display->ToggleBottomAccessory(desc.viewId, itemId);
    break;
  }

  tab->InvalidateChildren();
}

// OFFSET: 0x0082E830
// FUNCTION: fn_10379
void UIDisplayCharacter::SelectNextStyle(const char* table, int* goods) {
  int size = 0;
  g_session.m_hotkeyScript->Call("StylingShop_GetSizeInTable", "s>d", table, &size);
  if (size == 0) {
    return;
  }

  if (!g_session.IsThirdJobOrHigher(g_session.GetDisplayJob()) && (std::string(table) == "BodyPalette" || std::string(table) == "DoramBodyPalette")) {
    size = 3;
  }

  if (g_session.GetDisplayJob() > JT_2004_JOB_BEGIN && g_session.GetDisplayJob() <= JT_THIEF_H && *goods == 1 && g_session.m_bodyStyle == 1 &&
    std::strcmp(table, "BodyPalette") == 0) {
    *goods = 0;
  }

  int sequence = 0;
  g_session.m_hotkeyScript->Call("StylingShop_GetSeqnumber_by_goods", "sd>d", table, *goods, &sequence);
  ++sequence;
  if (size < sequence) {
    sequence = 1;
  }
  g_session.m_hotkeyScript->Call("StylingShop_GetSeqnumber_by_goods", "sd>d", table, sequence, goods);

  if (g_session.GetDisplayJob() > JT_2004_JOB_BEGIN && g_session.GetDisplayJob() <= JT_THIEF_H && *goods == 0 && g_session.m_bodyStyle == 1) {
    *goods = 1;
  }
}

// OFFSET: 0x0082ED80
// FUNCTION: fn_10380
void UIDisplayCharacter::SelectPreviousStyle(const char* table, int* goods) {
  int size = 0;
  g_session.m_hotkeyScript->Call("StylingShop_GetSizeInTable", "s>d", table, &size);
  if (size == 0) {
    return;
  }

  if (!g_session.IsThirdJobOrHigher(g_session.GetDisplayJob()) && (std::string(table) == "BodyPalette" || std::string(table) == "DoramBodyPalette")) {
    size = 3;
  }

  if (g_session.GetDisplayJob() > JT_2004_JOB_BEGIN && g_session.GetDisplayJob() <= JT_THIEF_H && *goods == 1 && g_session.m_bodyStyle == 1) {
    *goods = 0;
  }

  int sequence = 0;
  g_session.m_hotkeyScript->Call("StylingShop_GetSeqnumber_by_goods", "sd>d", table, *goods, &sequence);
  --sequence;
  if (sequence < 1) {
    sequence = size;
  }
  if (sequence <= 0) {
    sequence = 1;
  }
  g_session.m_hotkeyScript->Call("StylingShop_GetGoods", "sd>d", table, sequence, goods);

  if (g_session.GetDisplayJob() > JT_2004_JOB_BEGIN && g_session.GetDisplayJob() <= JT_THIEF_H && *goods == 0 && g_session.m_bodyStyle == 1) {
    *goods = 1;
  }
}

// OFFSET: 0x008264A0
// FUNCTION: fn_10323
std::string UIDisplayCharacter::GetStyleTable(const int& type) {
  std::string table;
  switch (type) {
  case STYLE_TABLE_HEAD_PALETTE:
    table = "HeadPalette";
    break;
  case STYLE_TABLE_HEAD_STYLE:
    table = "HeadStyle";
    break;
  case STYLE_TABLE_BODY_PALETTE:
    table = "BodyPalette";
    break;
  case STYLE_TABLE_BODY_STYLE:
    table = "BodyStyle";
    break;
  case STYLE_TABLE_TOP_ACCESSORY:
    table = "TopAccessory";
    break;
  case STYLE_TABLE_MID_ACCESSORY:
    table = "MidAccessory";
    break;
  case STYLE_TABLE_BOTTOM_ACCESSORY:
    table = "BottomAccessory";
    break;
  }

  switch (type) {
  case STYLE_TABLE_HEAD_PALETTE:
  case STYLE_TABLE_TOP_ACCESSORY:
  case STYLE_TABLE_MID_ACCESSORY:
  case STYLE_TABLE_BOTTOM_ACCESSORY:
    return table;
  default:
    if (!g_session.IsDoramJob(g_session.GetDisplayJob())) {
      return table;
    }
    table = "Doram" + table;
    return table;
  }
}

// OFFSET: 0x008277E0
// FUNCTION: fn_48915
int UIStylingShopWnd::IsFavoriteVisible() {
  for (auto it = this->m_tabs.begin(); it != this->m_tabs.end(); ++it) {
    if (it->first->geometry.id == STYLINGSHOP_TAB_FAVORITE) {
      return it->second->geometry.visible;
    }
  }
  return 0;
}

// OFFSET: 0x00825890
// FUNCTION: fn_48917
bool UIShowInfoWnd::CheckZeny(int zeny, int index) {
  if (g_session.m_zeny >= zeny) {
    this->m_checks[index]->SetTooltip("");
    return true;
  }

  if (g_session.m_zeny + g_session.m_bankBalance >= zeny) {
    this->m_checks[index]->SetTooltip(LookupMessage(MSI_STYLING_SHOP_SUGGEST_TO_GO_TO_BANK));
    return false;
  }

  this->m_checks[index]->SetTooltip(LookupMessage(MSI_BANK_0_MINI));
  return false;
}

// OFFSET: 0x00827900
// FUNCTION: fn_10330
bool UIShowInfoWnd::CheckPayment(const int& index, const int& zeny, const int& itemId, const int& costumeItemId) {
  if (zeny) {
    return this->CheckZeny(zeny, index);
  }

  if (itemId) {
    if (std::atoi(g_session.LookupClientItem(itemId, 0).itemId.c_str()) == itemId) {
      return true;
    }
  } else if (costumeItemId) {
    if (std::atoi(g_session.LookupClientItem(costumeItemId, 0).itemId.c_str()) == costumeItemId) {
      this->m_checks[index]->SetBitmaps("유저인터페이스\\styleshop\\check_disable.bmp", "유저인터페이스\\styleshop\\Notcheck.bmp");
      return true;
    }
  } else {
    return true;
  }

  return false;
}

// OFFSET: 0x0082B680
// FUNCTION: fn_10363
void UIShowInfoWnd::GetPayment(const int& type, int* zeny, int* itemId, int* costumeItemId) {
  switch (type) {
  case STYLE_TABLE_HEAD_PALETTE:
    g_session.m_hotkeyScript->Call(
      "StylingShop_GetPayment_by_goods", "sd>ddd", this->m_display->GetStyleTable(type).c_str(), this->m_display->headPalette, zeny, itemId, costumeItemId
    );
    break;
  case STYLE_TABLE_HEAD_STYLE:
    g_session.m_hotkeyScript->Call(
      "StylingShop_GetPayment_by_goods", "sd>ddd", this->m_display->GetStyleTable(type).c_str(), this->m_display->head, zeny, itemId, costumeItemId
    );
    break;
  case STYLE_TABLE_BODY_PALETTE:
    g_session.m_hotkeyScript->Call(
      "StylingShop_GetPayment_by_goods", "sd>ddd", this->m_display->GetStyleTable(type).c_str(), this->m_display->bodyStyle, zeny, itemId, costumeItemId
    );
    break;
  case STYLE_TABLE_TOP_ACCESSORY:
    g_session.m_hotkeyScript->Call(
      "StylingShop_GetPayment_by_goods", "sd>ddd", this->m_display->GetStyleTable(type).c_str(), this->m_display->topAccessoryItemId, zeny, itemId,
      costumeItemId
    );
    break;
  case STYLE_TABLE_MID_ACCESSORY:
    g_session.m_hotkeyScript->Call(
      "StylingShop_GetPayment_by_goods", "sd>ddd", this->m_display->GetStyleTable(type).c_str(), this->m_display->middleAccessoryItemId, zeny, itemId,
      costumeItemId
    );
    break;
  case STYLE_TABLE_BOTTOM_ACCESSORY:
    g_session.m_hotkeyScript->Call(
      "StylingShop_GetPayment_by_goods", "sd>ddd", this->m_display->GetStyleTable(type).c_str(), this->m_display->bottomAccessoryItemId, zeny, itemId,
      costumeItemId
    );
    break;
  case STYLE_TABLE_BODY_STYLE:
    g_session.m_hotkeyScript->Call("StylingShop_GetPaymentChangeCostume", "dd>ddd", g_session.m_job, this->m_display->job, zeny, itemId, costumeItemId);
    break;
  }
}

// OFFSET: 0x0082C890
// FUNCTION: fn_10365
void UIShowInfoWnd::UpdateChangedStyles() {
  bool coloring = true;
  this->CheckColoringGoods(&coloring);
  if (!this->m_changed[0] && this->m_display->headPalette != g_session.m_headPalette && coloring == true) {
    this->m_checks[this->m_list.size()]->SetChecked(CHECKBOX_CHECKED);
    this->m_list.push_back(1);
    this->m_changed[0] = 1;
  }

  if (!this->m_changed[1] && this->m_display->head != g_session.m_head) {
    this->m_checks[this->m_list.size()]->SetChecked(CHECKBOX_CHECKED);
    this->m_list.push_back(2);
    this->m_changed[1] = 1;
  }

  if (!this->m_changed[2] && this->m_display->bodyStyle != g_session.m_bodyStyle) {
    this->m_checks[this->m_list.size()]->SetChecked(CHECKBOX_CHECKED);
    this->m_list.push_back(3);
    this->m_changed[2] = 1;
  }

  int sequence = 0;
  g_session.m_hotkeyScript->Call("StylingShop_GetSeqnumber_by_goods", "sd>d", "TopAccessory", this->m_display->topAccessoryItemId, &sequence);
  if (!this->m_changed[3] && this->m_display->topAccessory != g_session.m_accessory2 && this->m_display->topAccessory != 0 &&
      sequence != 0) {
    this->m_checks[this->m_list.size()]->SetChecked(CHECKBOX_CHECKED);
    this->m_list.push_back(4);
    this->m_changed[3] = 1;
  }

  g_session.m_hotkeyScript->Call("StylingShop_GetSeqnumber_by_goods", "sd>d", "MidAccessory", this->m_display->middleAccessoryItemId, &sequence);
  if (!this->m_changed[4] && this->m_display->middleAccessory != g_session.m_accessory3 && this->m_display->middleAccessory != 0 &&
      sequence != 0) {
    this->m_checks[this->m_list.size()]->SetChecked(CHECKBOX_CHECKED);
    this->m_list.push_back(5);
    this->m_changed[4] = 1;
  }

  g_session.m_hotkeyScript->Call("StylingShop_GetSeqnumber_by_goods", "sd>d", "BottomAccessory", this->m_display->bottomAccessoryItemId, &sequence);
  if (!this->m_changed[5] && this->m_display->bottomAccessory != g_session.m_accessory && this->m_display->bottomAccessory != 0 &&
      sequence != 0) {
    this->m_checks[this->m_list.size()]->SetChecked(CHECKBOX_CHECKED);
    this->m_list.push_back(6);
    this->m_changed[5] = 1;
  }

  if (!this->costumeChanged && this->m_display->job != g_session.m_bodyCostume) {
    this->m_checks[this->m_list.size()]->SetChecked(CHECKBOX_CHECKED);
    this->m_list.push_back(7);
    this->costumeChanged = 1;
  }
}

// OFFSET: 0x0082D550
// FUNCTION: fn_10371
int UIDisplayCharacter::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  UIStylingShopWnd* shop = static_cast<UIStylingShopWnd*>(g_windowMgr.LookupWindow(WID_STYLINGSHOPWND));
  if (message != UM_COMMAND) {
    return UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  switch (argument1) {
  case ID_LEFT:
    this->direction = this->direction >= 7 ? 0 : this->direction + 1;
    break;
  case ID_RIGHT:
    if (this->direction <= 0) {
      this->direction = 7;
    } else {
      --this->direction;
    }
    break;
  case STYLINGSHOP_BUTTON_HEAD_PREV:
    this->SelectPreviousStyle(this->GetStyleTable(STYLE_TABLE_HEAD_STYLE).c_str(), &this->head);
    break;
  case STYLINGSHOP_BUTTON_HEAD_NEXT:
    this->SelectNextStyle(this->GetStyleTable(STYLE_TABLE_HEAD_STYLE).c_str(), &this->head);
    break;
  case ID_PREVIEW:
    this->SelectPreviousStyle(this->GetStyleTable(STYLE_TABLE_BODY_PALETTE).c_str(), &this->bodyStyle);
    break;
  case ID_CANCEL:
    this->LoadSessionStyle();
    break;
  case ID_NEXTVIEW:
    this->SelectNextStyle(this->GetStyleTable(STYLE_TABLE_BODY_PALETTE).c_str(), &this->bodyStyle);
    break;
  case STYLINGSHOP_BUTTON_PALETTE:
    shop->SendMsg(nullptr, UM_STYLINGSHOP_PALETTE, 0, 0, 0, 0);
    break;
  case ID_BOOKMARK:
    if (this->m_favoriteButton->m_argument == 0) {
      if (shop->AddToMyStyle() == true) {
        g_windowMgr.Confirm(LookupMessage(MSI_STYLING_SHOP_REGISTER_BOOKMARK), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      } else {
        this->m_favoriteButton->SetTooltip(LookupMessage(MSI_STYLING_SHOP_FAIL_TO_ADD_CHAR_TO_LIKE));
      }
    }
    break;
  }

  this->Invalidate();
  shop->InvalidateChildren();
  return 0;
}

struct LikeStyle {
  /* 0000 */ int slotNum = 0;
  /* 0004 */ int padding_0004 = 0;
  /* 0008 */ int robe = 0;
  /* 000C */ int headStyle = 0;
  /* 0010 */ int bodyStyle = 0;
  /* 0014 */ int headPaletteNum = 0;
  /* 0018 */ int bodyPaletteNum = 0;
  /* 001C */ int topAccNum = 0;
  /* 0020 */ int midAccNum = 0;
  /* 0024 */ int bottomAccNum = 0;
};

// OFFSET: 0x0082A350
// FUNCTION: fn_10361
void UIMyStyleWnd::SaveLikeList() {
  char slotText[512];
  char text[512];
  std::string likeList = "";
  CFile file;
  if (file.Open("savedata\\LikeListInfoFile.lua", 0, false, false)) {
    int size = static_cast<int>(file.GetSize());
    char* data = new char[size + 1];
    file.Read(data, size);
    data[size] = '\0';
    file.Close();

    LikeStyle style;
    char characterName[24] = {};
    char* line = data;
    for (int i = 0; i < size; ++i) {
      switch (data[i]) {
      case '*':
        if (
          _mbsstr(reinterpret_cast<const unsigned char*>(characterName), reinterpret_cast<const unsigned char*>(g_session.DecodePlayerName())) != nullptr ||
          style.slotNum > 2
        ) {
          break;
        }
        {
          memset(text, 0, sizeof(text));
          sprintf_s(
            text,
            "characterName:%s\nslotNum:%d\nheadPaletteNum:%d\nheadStyle:%d\nbodyStyle:%d\nbodyPaletteNum:%d\ntopAccNum:%d\nmidAccNum:%d\nbottomAccNum:%d\nRobe:%d\n*\n",
            characterName, style.slotNum, style.headPaletteNum, style.headStyle, style.bodyStyle, style.bodyPaletteNum, style.topAccNum, style.midAccNum,
            style.bottomAccNum, style.robe
          );
          likeList += text;
          SecureZeroMemory(&style, sizeof(style));
          style.slotNum = 3;
        }
      case '\n':
      case '\r':
        line = &data[i + 1];
        break;
      case ':': {
        data[i] = '\0';
        const unsigned char* const fieldName = reinterpret_cast<const unsigned char*>(line);
        if (_mbsstr(reinterpret_cast<const unsigned char*>("characterName"), fieldName) != nullptr) {
          ++i;
          char value[24] = {};
          for (int length = 0; data[i] != '\n' && data[i] != '\r'; ++i, ++length) {
            value[length] += data[i];
          }
          strcpy_s(characterName, sizeof(characterName), value);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("slotNum"), fieldName) != nullptr) {
          style.slotNum = atoi(&data[++i]);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("headPaletteNum"), fieldName) != nullptr) {
          style.headPaletteNum = atoi(&data[++i]);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("headStyle"), fieldName) != nullptr) {
          style.headStyle = atoi(&data[++i]);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("bodyPaletteNum"), fieldName) != nullptr) {
          style.bodyPaletteNum = atoi(&data[++i]);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("topAccNum"), fieldName) != nullptr) {
          style.topAccNum = atoi(&data[++i]);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("midAccNum"), fieldName) != nullptr) {
          style.midAccNum = atoi(&data[++i]);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("bottomAccNum"), fieldName) != nullptr) {
          style.bottomAccNum = atoi(&data[++i]);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("Robe"), fieldName) != nullptr) {
          style.robe = atoi(&data[++i]);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("bodyStyle"), fieldName) != nullptr) {
          style.bodyStyle = atoi(&data[++i]);
        }
        break;
      }
      }
    }
    if (data != nullptr) {
      delete[] data;
    }
  }

  for (int i = 0; i < 2; ++i) {
    UISlotOfMyStyleWnd* slot = this->m_slots[i];
    if (slot != nullptr) {
      memset(slotText, 0, sizeof(slotText));
      slot->GetStyleText(slotText);
      likeList += slotText;
    }
  }

  FILE* fp = fopen("savedata\\LikeListInfoFile.lua", "w");
  if (fp != nullptr) {
    fprintf(fp, likeList.c_str());
    fclose(fp);
  }
}

// OFFSET: 0x00825EF0
// FUNCTION: fn_51036
void UISlotOfMyStyleWnd::GetStyleText(char* text) {
  char formatted[512];
  memset(formatted, 0, sizeof(formatted));
  UIDisplayCharacter* display = this->m_display;
  sprintf_s(
    formatted,
    "characterName:%s\nslotNum:%d\nheadPaletteNum:%d\nheadStyle:%d\nbodyStyle:%d\nbodyPaletteNum:%d\ntopAccNum:%d\nmidAccNum:%d\nbottomAccNum:%d\nRobe:%d\n*\n",
    g_session.DecodePlayerName(), display->slotNumber, display->headPalette, display->head, display->job, display->bodyStyle, display->topAccessory,
    display->middleAccessory, display->bottomAccessory, display->robe
  );
  strcpy_s(text, 512, formatted);
}

// OFFSET: 0x008261E0
// FUNCTION: fn_10322
void UIShowInfoWnd::DrawPaymentItem(const int& type, const int& zeny, const int& itemId, bool enabled, const int& row) {
  if (!this->showPaymentItems) {
    return;
  }

  CBitmapRes* bitmap = nullptr;
  int id = itemId;
  if (zeny != 0) {
    char path[128];
    memset(path, 0, sizeof(path));
    bool accessory = true;
    if (type == STYLE_TABLE_TOP_ACCESSORY) {
      id = this->m_display->topAccessoryItemId;
    } else if (type == STYLE_TABLE_MID_ACCESSORY) {
      id = this->m_display->middleAccessoryItemId;
    } else if (type == STYLE_TABLE_BOTTOM_ACCESSORY) {
      id = this->m_display->bottomAccessoryItemId;
    } else {
      accessory = false;
    }

    if (accessory) {
      char number[32] = {};
      std::sprintf(number, "%d", id);
      g_session.IconPath(number, path, 1);
    } else {
      strcpy_s(path, sizeof(path), "유저인터페이스\\styleshop\\icon_zeny.bmp");
    }

    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path)));
  } else if (id != 0) {
    if (type == STYLE_TABLE_TOP_ACCESSORY) {
      id = this->m_display->topAccessoryItemId;
    } else if (type == STYLE_TABLE_MID_ACCESSORY) {
      id = this->m_display->middleAccessoryItemId;
    } else if (type == STYLE_TABLE_BOTTOM_ACCESSORY) {
      id = this->m_display->bottomAccessoryItemId;
    }

    char path[128];
    memset(path, 0, sizeof(path));
    char number[32] = {};
    std::sprintf(number, "%d", id);
    g_session.IconPath(number, path, 1);
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path)));
  }

  if (!enabled) {
    this->DrawAuxiliary(1, this->m_paymentLayout.iconX, this->geometry.height / 8 * row + this->m_paymentLayout.iconYOffset, bitmap, true, false);
    return;
  }

  if (bitmap) {
    this->DrawBitmap(this->m_paymentLayout.iconX, this->geometry.height / 8 * row + this->m_paymentLayout.iconYOffset, bitmap, false);
  }
}

// OFFSET: 0x008237F0
// FUNCTION: fn_48540
UIAccBitmapButton::~UIAccBitmapButton() = default;

// OFFSET: 0x00823AA0
// FUNCTION: fn_10297
UIShowInfoWnd::~UIShowInfoWnd() {
}

// OFFSET: 0x00823180
// FUNCTION: fn_10290
UIMyStyleWnd::UIMyStyleWnd() : UIStylingshopTabParentWnd(), m_selectedSlot(0), m_slots{} {
}

// OFFSET: 0x00825720
// FUNCTION: fn_45610
void UIMyStyleWnd::RemoveSelectedStyle() {
  bool sent = false;
  UISlotOfMyStyleWnd* slot = this->m_slots[this->m_selectedSlot];
  if (slot) {
    sent = slot->SendStyleChange();
  }
  if (sent == true) {
    this->RemoveChild(this->m_slots[this->m_selectedSlot], 1);
    this->m_slots[this->m_selectedSlot] = nullptr;
    this->deleteStyleButtons[this->m_selectedSlot]->Enable(0);
  }
}

// OFFSET: 0x00823210
// FUNCTION: fn_10291
UIShowInfoWnd::UIShowInfoWnd()
    : UIWindow(0), m_display(nullptr), showPayments(0), showPaymentItems(0), showDottedLines(0), m_checkTop(5), paymentFontSize(12),
      m_changed{false, false, false, false, false, false},
      costumeChanged(0), m_offBitmap(nullptr) {
  this->m_paymentLayout = PaymentLayout{};
}

// OFFSET: 0x008232F0
// FUNCTION: fn_10292
UISlotOfMyStyleWnd::UISlotOfMyStyleWnd() : UIStylingshopTabParentWnd() {
}

// OFFSET: 0x00823370
// FUNCTION: fn_10293
UIStylingShopWnd::UIStylingShopWnd()
    : UIFrameWnd(0) {
}

#include "Contents/Items/ItemInfo.h"
#include "UI/Buttons/UIStaticBitmap.h"

// OFFSET: 0x0082CDA0
// FUNCTION: fn_10368
int UIAccessoryShowCase::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  char table[64];
  UIWindow* shop = g_windowMgr.LookupWindow(WID_STYLINGSHOPWND);
  switch (message) {
  case UM_COMMAND:
    if (argument1 == ID_BUTTON1 && sender) {
      UIAccBitmapButton* button = static_cast<UIAccBitmapButton*>(sender);
      for (unsigned int i = 0; i < this->m_itemFrames.size(); ++i) {
        if (i == button->Argument() - 1) {
          this->m_itemFrames[i]->SetBitmap("유저인터페이스\\styleshop\\shadow_item_on.bmp");
        } else {
          this->m_itemFrames[i]->SetBitmap("유저인터페이스\\styleshop\\shadow_item_off.bmp");
        }
      }

      memset(table, 0, sizeof(table));
      if (button->m_slot == STYLING_ACCESSORY_TOP) {
        strcpy_s(table, sizeof(table), "TopAccessory");
      } else if (button->m_slot == STYLING_ACCESSORY_MID) {
        strcpy_s(table, sizeof(table), "MidAccessory");
      } else if (button->m_slot == STYLING_ACCESSORY_LOW) {
        strcpy_s(table, sizeof(table), "BottomAccessory");
      }

      bool apply = true;
      if (g_session.IsDoramJob(g_session.GetDisplayJob()) == true) {
        g_session.m_hotkeyScript->Call("StylingShop_GetIsDoram_by_goods", "sd>b", table, button->m_itemId, &apply);
      }

      if (apply == true) {
        ToggleStylingAccessory(button->m_itemId, button->m_slot);
      }
    }
    break;

  case UM_BMP_RBTN_UP:
    if (sender) {
      UIAccBitmapButton* button = static_cast<UIAccBitmapButton*>(sender);
      memset(table, 0, sizeof(table));
      if (button->m_slot == STYLING_ACCESSORY_TOP) {
        strcpy_s(table, sizeof(table), "TopAccessory");
      } else if (button->m_slot == STYLING_ACCESSORY_MID) {
        strcpy_s(table, sizeof(table), "MidAccessory");
      } else if (button->m_slot == STYLING_ACCESSORY_LOW) {
        strcpy_s(table, sizeof(table), "BottomAccessory");
      }

      ITEM_DESC desc = FindItemDescription(button->m_itemId);
      ITEM_INFO item;
      item.SetItemId(button->m_itemId);
      item.SetName(desc.identifiedName);
      item.identified = 1;
      UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
      if (window) {
        window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
      }
    }
    break;

  default:
    shop->Invalidate();
    shop->InvalidateChildren();
    return UIScrollWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

// OFFSET: 0x0082DCC0
// FUNCTION: fn_10375
int UIStylingShopWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message != UM_COMMAND) {
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  switch (argument1) {
  case ID_BASE:
  case STYLINGSHOP_TAB_FAVORITE:
  case STYLINGSHOP_TAB_ACCESSORY:
  case STYLINGSHOP_LAYOUT_2ND_COSTUME:
  case STYLINGSHOP_TAB_COSTUME_CHANGE:
    if (
      g_session.IsTreeGroupThree(g_session.GetDisplayJob()) || g_session.IsTreeGroupTwo(g_session.GetDisplayJob()) ||
      argument1 != STYLINGSHOP_TAB_COSTUME_CHANGE
    ) {
      std::map<UIWindow*, UIStylingshopTabParentWnd*>::iterator it;
      for (it = this->m_tabs.begin(); it != this->m_tabs.end(); ++it) {
        if (it->second->geometry.visible == 1) {
          if (it->first->geometry.id != STYLINGSHOP_TAB_FAVORITE) {
            UIStylingShopWnd* window = static_cast<UIStylingShopWnd*>(g_windowMgr.LookupWindow(WID_STYLINGSHOPWND));
            window->m_preview->CopyStyle(it->second->m_display);
          }
          break;
        }
      }

      for (it = this->m_tabs.begin(); it != this->m_tabs.end(); ++it) {
        if (it->first->geometry.id == argument1) {
          if (it->first->geometry.id != STYLINGSHOP_TAB_FAVORITE) {
            it->second->m_display->CopyStyle(this->m_preview);
          }
          if (it->first->geometry.id == STYLINGSHOP_LAYOUT_2ND_COSTUME) {
            UI2ndCostumeWnd* costume = static_cast<UI2ndCostumeWnd*>(it->second);
            costume->UpdateCheckBoxes();
          }
          it->second->Show(WINDOW_VISIBLE);
          it->second->InvalidateChildren();
        } else {
          static_cast<UIButton*>(it->first)->SetState(BUTTON_STATE_NORMAL);
          it->second->Show(WINDOW_HIDDEN);
        }
      }
      this->Invalidate();
    }
    break;
  case ID_CLOSE:
    g_windowMgr.CloseWindow(WID_STYLINGSHOPWND);
    break;
  case ID_BUY:
    if (this->m_buyButton->m_argument == 0 &&
        g_windowMgr.Confirm(LookupMessage(MSI_STYLING_SHOP_ADJUST_NEW_CHAR_STYLE), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) != ID_NO) {
      for (std::map<UIWindow*, UIStylingshopTabParentWnd*>::iterator it = this->m_tabs.begin(); it != this->m_tabs.end(); ++it) {
        UIStylingshopTabParentWnd* tab = it->second;
        if (tab->geometry.visible == 0) {
          continue;
        }
        if (it->first->geometry.id == STYLINGSHOP_TAB_FAVORITE) {
          UIMyStyleWnd* myStyle = static_cast<UIMyStyleWnd*>(tab);
          myStyle->RemoveSelectedStyle();
        } else if (tab->m_showInfo) {
          tab->m_showInfo->SendStyleChange();
        }
      }
      this->Invalidate();
      return 0;
    }
    break;
  }

  this->Invalidate();
  return 0;
}

enum StyleChangeKind : int {
  STYLE_CHANGE_HAIR_PALETTE = 0,
  STYLE_CHANGE_HAIR = 1,
  STYLE_CHANGE_BODY_PALETTE = 2,
  STYLE_CHANGE_TOP_ACCESSORY = 3,
  STYLE_CHANGE_MID_ACCESSORY = 4,
  STYLE_CHANGE_BOTTOM_ACCESSORY = 5,
  STYLE_CHANGE_DORAM_HAIR = 6,
  STYLE_CHANGE_DORAM_BODY_PALETTE = 8,
  STYLE_CHANGE_BODY_STYLE = 9,
};

#pragma pack(push, 1)
struct StyleChangeHeader {
  /* 0000 */ unsigned short packetType;
  /* 0002 */ short packetLength;
  /* 0004 */ unsigned short count;
};

struct StyleChangeItem {
  /* 0000 */ int kind;
  /* 0004 */ int value;
};

#pragma pack(pop)

#include "Client/Mode/CGameMode.h"
#include "Contents/Actors/Pc.h"
#include "Contents/World/World.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Login/FuncDrawWNDChar.h"
#include "Utility/Text/GroupedInteger.h"
#include <new>
#include <string>
#include <timeapi.h>

// OFFSET: 0x00827AE0
// FUNCTION: fn_10331
void UIStylingShopWnd::AddTab(const char* normal, const char* hover, const char* pressed, const int& id, UIStylingshopTabParentWnd* tab, const char* tooltip) {
  UIStylingShopButton* button = new (std::nothrow) UIStylingShopButton();
  button->SetBitmap(normal, BUTTON_STATE_NORMAL, 0);
  button->SetBitmap(hover, BUTTON_STATE_HOVER, 0);
  button->SetBitmap(pressed, BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(3, static_cast<int>(this->m_tabs.size()) * button->BitmapHeight() + 21);
  button->SetId(id);
  button->SetTooltip(tooltip);
  this->AddChild(button);

  int right = button->geometry.x + button->BitmapWidth();
  tab->SetSize(this->geometry.width - right, this->geometry.height - 47);
  tab->Move(static_cast<int>(this->geometry.width * 0.1), 17);
  tab->Show(WINDOW_HIDDEN);
  this->AddChild(tab);
  this->m_tabs.insert(std::make_pair(static_cast<UIWindow*>(button), tab));
}

// OFFSET: 0x00829220
// FUNCTION: fn_10339
void UISlotOfMyStyleWnd::OnCreate(int, int) {
  this->m_display = new (std::nothrow) UIDisplayCharacter(true);

  CBitmapRes* line = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\styleshop\\line_dotted_2px.bmp")));
  this->m_display->SetSize(this->geometry.width - line->image.width, static_cast<int>(std::round(static_cast<float>(this->geometry.height) * 0.73f)));
  this->m_display->Move(0, 0);
  this->m_display->LoadCostumes();
  this->AddChild(this->m_display);

  this->m_showInfo = new (std::nothrow) UIShowInfoWnd();
  this->m_showInfo->SetSize(this->geometry.width, static_cast<int>(std::round(static_cast<float>(this->geometry.height) * 0.36f)));
  const int layout = STYLINGSHOP_TAB_FAVORITE;
  this->m_showInfo->ArrangeCheckBoxes(layout);
  this->m_showInfo->Move(0, static_cast<int>(std::round(static_cast<float>(this->geometry.height) * 0.8f)) - 10);
  this->m_showInfo->m_display = this->m_display;
  this->AddChild(this->m_showInfo);
}

// OFFSET: 0x008294D0
// FUNCTION: fn_10340
void UIStylingShopWnd::OnCreate(int, int) {
  this->AddCloseButton("", 0);

  UIBasicStylingWnd* basic = new (std::nothrow) UIBasicStylingWnd();
  this->AddTab("유저인터페이스\\styleshop\\tab_hair_off.bmp", "유저인터페이스\\styleshop\\tab_hair_off.bmp", "유저인터페이스\\styleshop\\tab_hair_on.bmp", ID_BASE, basic,
               LookupMessage(MSI_STYLING_SHOP_BASICSTYLE));
  basic->Show(WINDOW_VISIBLE);
  static_cast<UIButton*>(this->m_tabs.begin()->first)->SetState(BUTTON_STATE_PRESSED);

  UIAccessoryCusWnd* accessory = new (std::nothrow) UIAccessoryCusWnd();
  this->AddTab("유저인터페이스\\styleshop\\tab_accessories_off.bmp", "유저인터페이스\\styleshop\\tab_accessories_off_over.bmp",
               "유저인터페이스\\styleshop\\tab_accessories_on.bmp", STYLINGSHOP_TAB_ACCESSORY, accessory, LookupMessage(MSI_STYLING_SHOP_ACCESSORYWND));

  if (g_session.IsTreeGroupThree(g_session.GetDisplayJob()) == true || g_session.IsTreeGroupTwo(g_session.GetDisplayJob()) == 1) {
    UICostumeChangeWnd* costume = new UICostumeChangeWnd();
    this->AddTab(
      "유저인터페이스\\styleshop\\tab_2ndcostume_off.bmp", "유저인터페이스\\styleshop\\tab_2ndcostume_on_over.bmp",
      "유저인터페이스\\styleshop\\tab_2ndcostume_on.bmp", STYLINGSHOP_TAB_COSTUME_CHANGE, costume, LookupMessage(MSI_STYLING_SHOP_2NDCOSTUMEWND)
    );
  } else {
    UICostumeChangeWnd* costume = new UICostumeChangeWnd();
    this->AddTab(
      "유저인터페이스\\styleshop\\tab_2ndcostume_off.bmp", "유저인터페이스\\styleshop\\tab_2ndcostume_off.bmp",
      "유저인터페이스\\styleshop\\tab_2ndcostume_off.bmp", STYLINGSHOP_TAB_COSTUME_CHANGE, costume, LookupMessage(MSI_STYLING_SHOP_2NDCOSTUMEWND)
    );
  }

  UIMyStyleWnd* myStyle = new (std::nothrow) UIMyStyleWnd();
  this->AddTab(
    "유저인터페이스\\styleshop\\tab_favorite_off.bmp", "유저인터페이스\\styleshop\\tab_favorite_off_over.bmp", "유저인터페이스\\styleshop\\tab_favorite_on.bmp",
    STYLINGSHOP_TAB_FAVORITE, myStyle, LookupMessage(MSI_STYLING_SHOP_LIKELISTWND)
  );

  this->m_preview = new UIDisplayCharacter();
  this->m_preview->SetSize(120, 120);
  this->m_preview->Show(WINDOW_HIDDEN);
  this->AddChild(this->m_preview);

  this->m_buyButton = new (std::nothrow) UIBitmapButton();
  this->m_buyButton->SetBitmap("유저인터페이스\\styleshop\\btn_buy_out.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_buyButton->SetBitmap("유저인터페이스\\styleshop\\btn_buy_over.bmp", BUTTON_STATE_HOVER, 0);
  this->m_buyButton->SetBitmap("유저인터페이스\\styleshop\\btn_buy_down.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_buyButton->SetSize(this->m_buyButton->BitmapWidth(), this->m_buyButton->BitmapHeight());
  this->m_buyButton->Move(396, 306);
  this->m_buyButton->SetId(ID_BUY);
  this->AddChild(this->m_buyButton);

  char zeny[256] = {};
  std::string text(LookupMessage(MSI_BANK_3));
  text += " ";
  text += FormatGroupedInteger(g_session.m_zeny, zeny, 256);
  text += "\tz";

  UIStaticText* label = new (std::nothrow) UIStaticText();
  label->SetSize(200, 12);
  label->Move(9, 310);
  label->SetFont(0, 11, 0, 0);
  label->SetColor(132, 90, 90);
  label->SetText(text.c_str(), 0);
  this->AddChild(label);
}

// OFFSET: 0x00826000
// FUNCTION: fn_48908
void UIDisplayCharacter::DrawCharacter() {
  CPlayer* player = g_modeMgr.GetGameMode()->scene->player;
  if (!player) {
    return;
  }

  const int previewBodyStyle = g_session.GetBodyStyle(player->GetEffectiveJob(-1), this->bodyStyle, this->job);
  FuncDrawWNDChar(
    this, this->geometry.width / 2, this->geometry.height - 33, static_cast<unsigned char>(player->sex), static_cast<short>(player->GetEffectiveJob(-1)),
    player->appearanceJob, static_cast<short>(this->job), static_cast<short>(this->head), static_cast<short>(this->bottomAccessory),
    static_cast<short>(this->topAccessory), static_cast<short>(this->middleAccessory), this->robe, player->isRiding, player->GetMadogearType(),
    previewBodyStyle, this->headPalette, this->direction, 0, this->animationStartTick
  ).Draw(false);
}

// OFFSET: 0x00829D10
// FUNCTION: fn_10347
void UIDisplayCharacter::Paint() {
  this->ClearSurface(0xFFFFFFFF);
  CBitmapRes* shadow = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->shadowBitmapName)));
  if (shadow) {
    this->DrawBitmap(this->shadow.x, this->shadow.y, shadow, false);
  }

  this->DrawCharacter();
}

#include "Render/Text/TextContext.h"
#include "UI/Text/PixelTextWrapping.h"
#include "Utility/Text/FormatString.h"
#include <cstdio>
#include <vector>

// OFFSET: 0x0082E6D0
// FUNCTION: fn_48916
void UIShowInfoWnd::UpdatePayable(const bool& payable, const int& row, std::uint32_t* color, const int& zeny, int* totalZeny) {
  if (payable == true) {
    *color = 0x5A5A84;
    if (this->m_checks[row]->geometry.state != CHECKBOX_UNCHECKED) {
      *totalZeny += zeny;
    }
    this->m_checks[row]->SetChecked(CHECKBOX_CHECKED);
  } else {
    this->m_buyable = false;
    this->m_checks[row]->SetChecked(CHECKBOX_UNCHECKED);
  }
}

// OFFSET: 0x0082BB70
// FUNCTION: fn_10364
void UIShowInfoWnd::DrawPayments() {
  int positions[8][2];
  if (dynamic_cast<UIStylingshopTabParentWnd*>(this->parent)->IsTabVisible(0) == true ||
      dynamic_cast<UIStylingshopTabParentWnd*>(this->parent)->IsTabVisible(2) == true) {
    for (int i = 0; i < 8; ++i) {
      positions[i][0] = this->m_paymentLayout.textX + 3;
      positions[i][1] = this->m_paymentLayout.textYOffset + this->geometry.height / 8 * i;
    }
  } else {
    int index = 0;
    for (int i = 0; i < 4; ++i) {
      for (int j = 0; j < 2; ++j) {
        positions[index][0] = this->m_paymentLayout.textX - 4 + 105 * j;
        if (i != 0) {
          positions[index][1] = this->geometry.height / 8 * i + this->m_paymentLayout.textYOffset;
        } else {
          positions[index][1] = this->m_paymentLayout.textYOffset;
        }
        ++index;
      }
    }
  }

  this->m_buyable = true;
  int totalZeny = 0;
  int row = 0;
  for (std::list<int>::iterator it = this->m_list.begin(); it != this->m_list.end(); ++it, ++row) {
    const int x = positions[row][0];
    const int y = positions[row][1];
    CBitmapRes* off = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->m_offBitmap)));
    if (off) {
      this->DrawBitmap(this->m_checks[row]->geometry.x, this->m_checks[row]->geometry.y, off, false);
    }

    std::uint32_t color = 0xBFBFBF;
    int zeny = 0;
    int itemId = 0;
    int costumeItemId = 0;
    this->GetPayment(*it, &zeny, &itemId, &costumeItemId);

    bool payable;
    if (zeny) {
      payable = this->CheckPayment(row, zeny + totalZeny, itemId, 0);
    } else {
      payable = this->CheckPayment(row, zeny, itemId, 0);
    }

    this->UpdatePayable(payable, row, &color, zeny, &totalZeny);

    if (zeny) {
      this->DrawPaymentItem(*it, zeny, itemId, payable, row);
      char text[16] = {};
      std::sprintf(text, "%d\tZeny", zeny);
      if (!payable) {
        const int width = this->TextWidth(text, this->paymentFontSize, 0, 12, 0, 0);
        this->FillRegion(x - 2, y + 5, width + 2, 1, color);
      }
      this->DrawTextAt(x, y, text, 0, 0, this->paymentFontSize, color, 0, 0);
    } else if (itemId) {
      this->DrawPaymentItem(*it, zeny, itemId, payable, row);
      if (!payable) {
        this->m_checks[row]->SetTooltip(LookupMessage(MSI_STYLING_SHOP_NEED_COUPON));
        if (costumeItemId) {
          const bool costumePayable = this->CheckPayment(row, 0, 0, costumeItemId);
          if (costumePayable == true) {
            this->DrawPaymentItem(*it, zeny, itemId, true, row);
            this->m_checks[row]->SetTooltip(LookupMessage(MSI_STYLING_SHOP_OPEN_COUPON));
            ITEM_DESC description = FindItemDescription(costumeItemId);
            this->DrawTextAt(x, y, description.identifiedName, 0, 0, this->paymentFontSize, color, 0, 0);
          } else {
            ITEM_DESC description = FindItemDescription(itemId);
            if (!costumePayable) {
              const int width =
                  this->TextWidth(description.identifiedName, this->paymentFontSize, 0, 12, 0, 0);
              this->FillRegion(x - 2, y + 5, width + 2, 1, color);
            }
            this->DrawTextAt(x, y, description.identifiedName, 0, 0, this->paymentFontSize, color, 0, 0);
          }
        }
      } else {
        ITEM_DESC description(ITEM_DESC::InlineCopy, FindItemDescription(itemId));
        this->DrawTextAt(x, y, description.identifiedName, 0, 0, this->paymentFontSize, color, 0, 0);
      }
    } else {
      char text[260];
      CBitmapRes* icon = nullptr;
      std::memset(text, 0, sizeof(text));
      if (*it == 1) {
        icon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\styleshop\\icon_color_off.bmp")));
        StringFormat(text, sizeof(text), static_cast<std::size_t>(-1), LookupMessage(MSI_STYLINGSHOP_COLOR_RESET));
      } else if (*it == 7) {
        icon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\styleshop\\icon_zeny.bmp")));
        StringFormat(text, sizeof(text), static_cast<std::size_t>(-1), "%d\tZeny", zeny);
      }

      if (this->showPaymentItems == 1) {
        this->DrawBitmap(this->m_paymentLayout.iconX, this->geometry.height / 8 * row + this->m_paymentLayout.iconYOffset, icon, false);
      }
      this->DrawTextAt(x, y, text, 0, 0, this->paymentFontSize, 0x5A5A84, 0, 0);
    }
  }

  if (this->m_list.size() < 8) {
    for (int i = static_cast<int>(this->m_list.size()); i < 8; ++i) {
      this->m_checks[i]->SetChecked(CHECKBOX_UNCHECKED);
    }
  }

  if (this->m_list.size() == 0) {
    for (int i = 0; i < 8; ++i) {
      positions[i][0] = this->m_paymentLayout.textX;
      positions[i][1] = this->m_paymentLayout.textYOffset + this->geometry.height / 8 * i;
    }
    this->m_buyable = false;

    if (this->showPayments == 1) {
      std::vector<std::string> lines;
      this->WrapPixelText(LookupMessage(MSI_STYLING_SHOP_OPENING_COMMENT), lines, this->geometry.width - 20);
      for (unsigned int i = 0; i < lines.size(); ++i) {
        this->DrawTextAt(20, positions[i][1], lines[i].c_str(), 0, 0, 11, 0, 0, 0);
      }
    }
  }

  UIStylingShopWnd* shop = static_cast<UIStylingShopWnd*>(g_windowMgr.LookupWindow(WID_STYLINGSHOPWND));
  if (!shop) {
    return;
  }

  if (shop->IsFavoriteVisible()) {
    shop->RefreshBuyButton();
  } else {
    shop->SetBuyEnabled(this->m_buyable);
  }
  shop->Invalidate();
}

// OFFSET: 0x00829F90
// FUNCTION: fn_10349
void UIShowInfoWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
  if (!this->m_display) {
    return;
  }

  if (this->showDottedLines == 1) {
    for (int i = 0; i < 8; ++i) {
      CBitmapRes* line = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\styleshop\\line_dotted_1px_light.bmp")));
      if (line) {
        UICheckBox* check = this->m_checks[i];
        this->DrawBitmap(check->geometry.x, check->geometry.y + check->geometry.width, line, false);
      }
    }
  }

  this->UpdateChangedStyles();
  this->DrawPayments();
}
// OFFSET: 0x00824EE0
// FUNCTION: fn_10318
bool UIShowInfoWnd::SendStyleChange() {
  StyleChangeHeader header = {ID_CZ_REQ_STYLE_CHANGE_V3, 0, 0};
  SecureZeroMemory(&header, sizeof(header));
  header.packetType = ID_CZ_REQ_STYLE_CHANGE_V3;
  header.count = static_cast<unsigned short>(this->m_list.size());
  header.packetLength = header.count * 8 + sizeof(header);

  char packet[2048] = {};
  memcpy_s(packet, sizeof(packet), &header, sizeof(header));

  bool changed = false;
  int index = 0;
  for (std::list<int>::iterator it = this->m_list.begin(); it != this->m_list.end(); ++it, ++index) {
    int kind = STYLE_CHANGE_HAIR_PALETTE;
    int value = 0;
    const int type = *it;
    if (type == STYLE_TABLE_HEAD_PALETTE) {
      if (this->m_checks[index]->geometry.state != CHECKBOX_UNCHECKED) {
        changed = true;
        int seq = 0;
        g_session.m_hotkeyScript->Call(
          "StylingShop_GetSeqnumber_by_goods", "sd>d", this->m_display->GetStyleTable(STYLE_TABLE_HEAD_PALETTE).c_str(), this->m_display->headPalette, &seq
        );
        value = seq;
      }
    } else if (type == STYLE_TABLE_HEAD_STYLE) {
      if (this->m_checks[index]->geometry.state != CHECKBOX_UNCHECKED) {
        changed = true;
        int seq = 0;
        g_session.m_hotkeyScript->Call(
          "StylingShop_GetSeqnumber_by_goods", "sd>d", this->m_display->GetStyleTable(STYLE_TABLE_HEAD_STYLE).c_str(), this->m_display->head, &seq
        );
        kind = g_session.IsDoramJob(g_session.GetDisplayJob()) == true ? STYLE_CHANGE_DORAM_HAIR : STYLE_CHANGE_HAIR;
        value = seq;
      }
    } else if (type == STYLE_TABLE_BODY_PALETTE) {
      if (this->m_checks[index]->geometry.state != CHECKBOX_UNCHECKED) {
        changed = true;
        int seq = 0;
        g_session.m_hotkeyScript->Call(
          "StylingShop_GetSeqnumber_by_goods", "sd>d", this->m_display->GetStyleTable(STYLE_TABLE_BODY_PALETTE).c_str(), this->m_display->bodyStyle, &seq
        );
        kind = g_session.IsDoramJob(g_session.GetDisplayJob()) == true ? STYLE_CHANGE_DORAM_BODY_PALETTE : STYLE_CHANGE_BODY_PALETTE;
        value = seq;
      }
    } else if (type == STYLE_TABLE_TOP_ACCESSORY) {
      if (this->m_checks[index]->geometry.state != CHECKBOX_UNCHECKED) {
        changed = true;
        int seq = 0;
        g_session.m_hotkeyScript->Call(
          "StylingShop_GetSeqnumber_by_goods", "sd>d", this->m_display->GetStyleTable(STYLE_TABLE_TOP_ACCESSORY).c_str(), this->m_display->topAccessoryItemId,
          &seq
        );
        kind = STYLE_CHANGE_TOP_ACCESSORY;
        value = seq;
      }
    } else if (type == STYLE_TABLE_MID_ACCESSORY) {
      if (this->m_checks[index]->geometry.state != CHECKBOX_UNCHECKED) {
        changed = true;
        int seq = 0;
        g_session.m_hotkeyScript->Call(
          "StylingShop_GetSeqnumber_by_goods", "sd>d", this->m_display->GetStyleTable(STYLE_TABLE_MID_ACCESSORY).c_str(),
          this->m_display->middleAccessoryItemId, &seq
        );
        kind = STYLE_CHANGE_MID_ACCESSORY;
        value = seq;
      }
    } else if (type == STYLE_TABLE_BOTTOM_ACCESSORY) {
      if (this->m_checks[index]->geometry.state != CHECKBOX_UNCHECKED) {
        changed = true;
        int seq = 0;
        g_session.m_hotkeyScript->Call(
          "StylingShop_GetSeqnumber_by_goods", "sd>d", this->m_display->GetStyleTable(STYLE_TABLE_BOTTOM_ACCESSORY).c_str(),
          this->m_display->bottomAccessoryItemId, &seq
        );
        kind = STYLE_CHANGE_BOTTOM_ACCESSORY;
        value = seq;
      }
    } else if (type == STYLE_TABLE_BODY_STYLE) {
      if (this->m_checks[index]->geometry.state != CHECKBOX_UNCHECKED) {
        changed = true;
        std::map<int, int>::iterator job = this->m_display->m_jobs.find(this->m_display->job);
        if (this->m_display->m_jobs.end() != job) {
          value = job->second;
          kind = STYLE_CHANGE_BODY_STYLE;
        }
      }
    }

    const int offset = index * 8 + 6;
    StyleChangeItem item = {kind, value};
    memcpy_s(&packet[offset], header.packetLength - offset, &item, sizeof(item));
  }

  if (changed == true) {
    GetRagConnection().Send(header.packetLength, packet);
    return true;
  }

  return false;
}

// OFFSET: 0x00825CA0
// FUNCTION: fn_10321
void UIAccessoryShowCase::LoadAccessories(int, int) {
  int count = 0;
  int loaded = 0;
  int skipped = 0;

  g_session.m_hotkeyScript->Call("StylingShop_GetSizeInTable", "s>d", "TopAccessory", &count);
  this->AddAccessories(loaded, skipped, "TopAccessory", count, STYLING_ACCESSORY_TOP);

  g_session.m_hotkeyScript->Call("StylingShop_GetSizeInTable", "s>d", "MidAccessory", &count);
  this->AddAccessories(loaded, skipped, "MidAccessory", count, STYLING_ACCESSORY_MID);

  g_session.m_hotkeyScript->Call("StylingShop_GetSizeInTable", "s>d", "BottomAccessory", &count);
  this->AddAccessories(loaded, skipped, "BottomAccessory", count, STYLING_ACCESSORY_LOW);
}

// OFFSET: 0x008267E0
// FUNCTION: fn_10324
void UIAccessoryShowCase::AddAccessories(int& loaded, int& skipped, const char* table, const int& count, const int& slot) {
  const int first = loaded;
  int order = 1;
  for (unsigned int index = first + 1; index < static_cast<unsigned int>(count + first + 1); ++index, ++order) {
    int itemId = 0;
    g_session.m_hotkeyScript->Call("StylingShop_GetGoods", "sd>d", table, order, &itemId);
    if (g_session.IsDoramJob(g_session.GetDisplayJob()) == true) {
      bool available = false;
      g_session.m_hotkeyScript->Call("StylingShop_GetIsDoram_by_goods", "sd>b", table, itemId, &available);
      if (!available) {
        ++skipped;
        continue;
      }
    }

    char path[128] = {};
    char id[32] = {};
    std::sprintf(id, "%d", itemId);
    g_session.IconPath(id, path, 1);

    UIAccBitmapButton* button = new (std::nothrow) UIAccBitmapButton();
    button->SetBitmap(path, BUTTON_STATE_NORMAL, 0);
    button->SetBitmap(path, BUTTON_STATE_HOVER, 0);
    button->SetBitmap(path, BUTTON_STATE_PRESSED, 0);
    const int columns = this->geometry.width / (button->BitmapWidth() + 7) - 1;

    UIStaticBitmap* frame = new UIStaticBitmap();
    frame->SetBitmap("유저인터페이스\\styleshop\\shadow_item_off.bmp");
    frame->SetSize(frame->geometry.width, frame->geometry.height);
    frame->Move(static_cast<int>((button->BitmapWidth() + 7) * ((index - skipped - 1) % columns) + this->geometry.width * 0.03),
                static_cast<int>((button->BitmapHeight() + 7) * ((index - skipped - 1) / columns) + this->geometry.height * 0.03 + 10.0));
    this->AddScrollChild(frame);
    this->m_itemFrames.push_back(frame);

    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(static_cast<int>((button->BitmapWidth() + 7) * ((index - skipped - 1) % columns) + this->geometry.width * 0.03 + 2.5),
                 static_cast<int>((button->BitmapHeight() + 7) * ((index - skipped - 1) / columns) + this->geometry.height * 0.03));
    button->SetId(ID_BUTTON1);
    button->SetArgument(index);

    ITEM_DESC description(ITEM_DESC::InlineCopy, FindItemDescription(itemId));
    button->SetTooltip(description.identifiedName);
    button->m_itemId = itemId;
    button->m_slot = slot;
    this->AddScrollChild(button);
    ++loaded;
  }
}

// OFFSET: 0x0082AAC0
// FUNCTION: fn_10362
void UIMyStyleWnd::LoadLikeList() {
  CFile file;
  if (file.Open("savedata\\LikeListInfoFile.lua", 0, false, false)) {
    int size = static_cast<int>(file.GetSize());
    char* data = new char[size + 1];
    file.Read(data, size);
    data[size] = '\0';
    file.Close();

    LikeStyle style;
    char characterName[24] = {};
    char* line = data;
    for (int i = 0; i < size; ++i) {
      switch (data[i]) {
      case '*': {
        if (
          _mbsstr(reinterpret_cast<const unsigned char*>(characterName), reinterpret_cast<const unsigned char*>(g_session.DecodePlayerName())) == nullptr ||
          style.slotNum > 2
        ) {
          break;
        }

        UIDisplayCharacter* display = new UIDisplayCharacter();
        display->slotNumber = style.slotNum;
        display->robe = style.robe;
        display->head = style.headStyle;
        display->job = style.bodyStyle;
        display->headPalette = style.headPaletteNum;
        display->bodyStyle = style.bodyPaletteNum;
        display->topAccessory = style.topAccNum;
        display->middleAccessory = style.midAccNum;
        display->bottomAccessory = style.bottomAccNum;

        int count = 0;
        int goods = 0;
        if (style.topAccNum != 0) {
          g_session.m_hotkeyScript->Call("StylingShop_GetSizeInTable", "s>d", "TopAccessory", &count);
          for (int index = 1; index < count + 1; ++index) {
            g_session.m_hotkeyScript->Call("StylingShop_GetGoods", "sd>d", "TopAccessory", index, &goods);
            ITEM_DESC description = FindItemDescription(goods);
            if (style.topAccNum == description.viewId) {
              display->topAccessoryItemId = goods;
              break;
            }
          }
        }
        if (style.midAccNum != 0) {
          g_session.m_hotkeyScript->Call("StylingShop_GetSizeInTable", "s>d", "MidAccessory", &count);
          for (int index = 1; index < count + 1; ++index) {
            g_session.m_hotkeyScript->Call("StylingShop_GetGoods", "sd>d", "MidAccessory", index, &goods);
            ITEM_DESC description = FindItemDescription(goods);
            if (style.midAccNum == description.viewId) {
              display->middleAccessoryItemId = goods;
              break;
            }
          }
        }
        if (style.bottomAccNum != 0) {
          g_session.m_hotkeyScript->Call("StylingShop_GetSizeInTable", "s>d", "BottomAccessory", &count);
          for (int index = 1; index < count + 1; ++index) {
            g_session.m_hotkeyScript->Call("StylingShop_GetGoods", "sd>d", "BottomAccessory", index, &goods);
            ITEM_DESC description(ITEM_DESC::InlineCopy, FindItemDescription(goods));
            if (style.bottomAccNum == description.viewId) {
              display->bottomAccessoryItemId = goods;
              break;
            }
          }
        }

        UISlotOfMyStyleWnd* slot = new UISlotOfMyStyleWnd();
        int width = static_cast<int>(std::round(static_cast<float>(this->geometry.width) * 0.5f));
        slot->SetSize(width, this->geometry.height + 25);
        slot->Move(width * style.slotNum, 0);
        slot->m_display->CopyStyle(display);
        this->AddChild(slot);
        this->m_slots[style.slotNum] = slot;
        delete display;

        SecureZeroMemory(&style, sizeof(style));
        style.slotNum = 3;
      }
      case '\n':
      case '\r':
        line = &data[i + 1];
        break;
      case ':': {
        data[i] = '\0';
        const unsigned char* const fieldName = reinterpret_cast<const unsigned char*>(line);
        if (_mbsstr(reinterpret_cast<const unsigned char*>("characterName"), fieldName) != nullptr) {
          ++i;
          char value[24] = {};
          for (int length = 0; data[i] != '\n' && data[i] != '\r'; ++i, ++length) {
            value[length] += data[i];
          }
          strcpy_s(characterName, sizeof(characterName), value);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("slotNum"), fieldName) != nullptr) {
          style.slotNum = atoi(&data[++i]);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("headPaletteNum"), fieldName) != nullptr) {
          style.headPaletteNum = atoi(&data[++i]);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("headStyle"), fieldName) != nullptr) {
          style.headStyle = atoi(&data[++i]);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("bodyPaletteNum"), fieldName) != nullptr) {
          style.bodyPaletteNum = atoi(&data[++i]);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("topAccNum"), fieldName) != nullptr) {
          style.topAccNum = atoi(&data[++i]);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("midAccNum"), fieldName) != nullptr) {
          style.midAccNum = atoi(&data[++i]);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("bottomAccNum"), fieldName) != nullptr) {
          style.bottomAccNum = atoi(&data[++i]);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("Robe"), fieldName) != nullptr) {
          style.robe = atoi(&data[++i]);
        } else if (_mbsstr(reinterpret_cast<const unsigned char*>("bodyStyle"), fieldName) != nullptr) {
          style.bodyStyle = atoi(&data[++i]);
        }
        break;
      }
      }
    }
    if (data != nullptr) {
      delete[] data;
    }
  }
}

// OFFSET: 0x00828CA0
// FUNCTION: fn_10337
void UIMyStyleWnd::OnCreate(int, int) {
  this->LoadLikeList();

  UISlotForSelectWnd* select = new UISlotForSelectWnd();
  select->SetSize(this->geometry.width, this->geometry.height);
  select->Move(0, 0);
  select->SetId(ID_SLOT);
  this->AddChild(select);

  for (int i = 0; i < 2; ++i) {
    this->deleteStyleButtons[i] = new (std::nothrow) UIBitmapButton();
    this->deleteStyleButtons[i]->SetBitmap("유저인터페이스\\styleshop\\btn_delete_out.bmp", BUTTON_STATE_NORMAL, 0);
    this->deleteStyleButtons[i]->SetBitmap("유저인터페이스\\styleshop\\btn_delete_over.bmp", BUTTON_STATE_HOVER, 0);
    this->deleteStyleButtons[i]->SetBitmap("유저인터페이스\\styleshop\\btn_delete_press.bmp", BUTTON_STATE_PRESSED, 0);
    this->deleteStyleButtons[i]->SetSize(this->deleteStyleButtons[i]->BitmapWidth(), this->deleteStyleButtons[i]->BitmapHeight());
    this->deleteStyleButtons[i]->Move(static_cast<int>(std::round(static_cast<float>(this->geometry.width) * 0.5f)) * i + 7, 4);
    this->deleteStyleButtons[i]->SetId(ID_CLOSE);
    if (this->m_slots[i] == nullptr) {
      this->deleteStyleButtons[i]->Enable(0);
    }
    this->AddChild(this->deleteStyleButtons[i]);
  }

  for (int i = 0; i < 2; ++i) {
    this->rotateLeftButtons[i] = new (std::nothrow) UIBitmapButton();
    this->rotateLeftButtons[i]->SetBitmap("유저인터페이스\\styleshop\\btn_rotatearrow_l_out.bmp", BUTTON_STATE_NORMAL, 0);
    this->rotateLeftButtons[i]->SetBitmap("유저인터페이스\\styleshop\\btn_rotatearrow_l_over.bmp", BUTTON_STATE_HOVER, 0);
    this->rotateLeftButtons[i]->SetBitmap("유저인터페이스\\styleshop\\btn_rotatearrow_l_press.bmp", BUTTON_STATE_PRESSED, 0);
    this->rotateLeftButtons[i]->SetSize(this->rotateLeftButtons[i]->BitmapWidth(), this->rotateLeftButtons[i]->BitmapHeight());
    this->rotateLeftButtons[i]->Move(
      static_cast<int>(std::round(static_cast<float>(this->geometry.width) * (static_cast<float>(i) * 0.5f + 0.25f))) -
        this->rotateLeftButtons[i]->BitmapWidth(),
      213
    );
    this->rotateLeftButtons[i]->SetId(ID_LEFT);
    if (this->m_slots[i] == nullptr) {
      this->rotateLeftButtons[i]->Enable(0);
    }
    this->AddChild(this->rotateLeftButtons[i]);

    this->rotateRightButtons[i] = new (std::nothrow) UIBitmapButton();
    this->rotateRightButtons[i]->SetBitmap("유저인터페이스\\styleshop\\btn_rotatearrow_r_out.bmp", BUTTON_STATE_NORMAL, 0);
    this->rotateRightButtons[i]->SetBitmap("유저인터페이스\\styleshop\\btn_rotatearrow_r_over.bmp", BUTTON_STATE_HOVER, 0);
    this->rotateRightButtons[i]->SetBitmap("유저인터페이스\\styleshop\\btn_rotatearrow_r_press.bmp", BUTTON_STATE_PRESSED, 0);
    this->rotateRightButtons[i]->SetSize(this->rotateRightButtons[i]->BitmapWidth(), this->rotateRightButtons[i]->BitmapHeight());
    this->rotateRightButtons[i]->Move(static_cast<int>(std::round(static_cast<float>(this->geometry.width) * (static_cast<float>(i) * 0.5f + 0.25f))), 213);
    this->rotateRightButtons[i]->SetId(ID_RIGHT);
    if (this->m_slots[i] == nullptr) {
      this->rotateRightButtons[i]->Enable(0);
    }
    this->AddChild(this->rotateRightButtons[i]);
  }
}
// OFFSET: 0x008280F0
// FUNCTION: fn_10333
void UIAccessoryCusWnd::OnCreate(int, int) {
  this->m_display = new (std::nothrow) UIDisplayCharacter();
  this->m_display->SetSize(static_cast<int>(std::round(static_cast<float>(this->geometry.width) * 0.552f)),
                           static_cast<int>(std::round(static_cast<float>(this->geometry.height) * 0.8f)));
  this->m_display->LoadCostumes();
  this->m_display->Move(0, 0);
  this->AddChild(this->m_display);

  this->m_showInfo = new (std::nothrow) UIShowInfoWnd();
  this->m_showInfo->SetSize(this->m_display->geometry.width, static_cast<int>(std::round(static_cast<float>(this->geometry.height) * 0.4f)));
  const int layout = STYLINGSHOP_TAB_ACCESSORY;
  this->m_showInfo->ArrangeCheckBoxes(layout);
  this->m_showInfo->Move(0, this->m_display->geometry.height);
  this->m_showInfo->m_display = this->m_display;
  this->AddChild(this->m_showInfo);

  UIAccessoryShowCase* showCase =
    new UIAccessoryShowCase(static_cast<int>(std::round(static_cast<float>(this->geometry.width) * 0.46f)), this->geometry.height);
  showCase->Move(static_cast<int>(std::round(static_cast<float>(this->geometry.width) * 0.6f)), 13);
  this->AddChild(showCase);
}

// OFFSET: 0x008270A0
// FUNCTION: fn_10326
void UIDisplayCharacter::CreateButtons() {
  UIBitmapButton* upperLeft = new (std::nothrow) UIBitmapButton();
  upperLeft->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_l_upper_out.bmp", BUTTON_STATE_NORMAL, 0);
  upperLeft->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_l_upper_over.bmp", BUTTON_STATE_HOVER, 0);
  upperLeft->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_l_upper_over.bmp", BUTTON_STATE_PRESSED, 0);
  upperLeft->SetSize(upperLeft->BitmapWidth(), upperLeft->BitmapHeight());
  upperLeft->Move(11, 90);
  upperLeft->SetId(STYLINGSHOP_BUTTON_HEAD_PREV);
  this->AddChild(upperLeft);

  UIBitmapButton* upperRight = new (std::nothrow) UIBitmapButton();
  upperRight->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_r_upper_out.bmp", BUTTON_STATE_NORMAL, 0);
  upperRight->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_r_upper_over.bmp", BUTTON_STATE_HOVER, 0);
  upperRight->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_r_upper_over.bmp", BUTTON_STATE_PRESSED, 0);
  upperRight->SetSize(upperRight->BitmapWidth(), upperRight->BitmapHeight());
  upperRight->Move(231, 90);
  upperRight->SetId(STYLINGSHOP_BUTTON_HEAD_NEXT);
  this->AddChild(upperRight);

  UIBitmapButton* lowerLeft = new (std::nothrow) UIBitmapButton();
  lowerLeft->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_l_upper_out.bmp", BUTTON_STATE_NORMAL, 0);
  lowerLeft->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_l_upper_over.bmp", BUTTON_STATE_HOVER, 0);
  lowerLeft->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_l_upper_over.bmp", BUTTON_STATE_PRESSED, 0);
  lowerLeft->SetSize(lowerLeft->BitmapWidth(), lowerLeft->BitmapHeight());
  lowerLeft->Move(11, 117);
  lowerLeft->SetId(ID_PREVIEW);
  this->AddChild(lowerLeft);

  UIBitmapButton* lowerRight = new (std::nothrow) UIBitmapButton();
  lowerRight->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_r_upper_out.bmp", BUTTON_STATE_NORMAL, 0);
  lowerRight->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_r_upper_over.bmp", BUTTON_STATE_HOVER, 0);
  lowerRight->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_r_upper_over.bmp", BUTTON_STATE_PRESSED, 0);
  lowerRight->SetSize(lowerRight->BitmapWidth(), lowerRight->BitmapHeight());
  lowerRight->Move(231, 117);
  lowerRight->SetId(ID_NEXTVIEW);
  this->AddChild(lowerRight);

  this->m_favoriteButton = new (std::nothrow) UIBitmapButton();
  this->m_favoriteButton->SetBitmap("유저인터페이스\\styleshop\\btn_favorite_off.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_favoriteButton->SetBitmap("유저인터페이스\\styleshop\\btn_favorite_off_over.bmp", BUTTON_STATE_HOVER, 0);
  this->m_favoriteButton->SetBitmap("유저인터페이스\\styleshop\\btn_favorite_on.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_favoriteButton->SetSize(this->m_favoriteButton->BitmapWidth(), this->m_favoriteButton->BitmapHeight());
  this->m_favoriteButton->Move(7, 174);
  this->m_favoriteButton->SetId(ID_BOOKMARK);
  this->AddChild(this->m_favoriteButton);

  UIBitmapButton* refresh = new (std::nothrow) UIBitmapButton();
  refresh->SetBitmap("유저인터페이스\\styleshop\\btn_refresh_out.bmp", BUTTON_STATE_NORMAL, 0);
  refresh->SetBitmap("유저인터페이스\\styleshop\\btn_refresh_over.bmp", BUTTON_STATE_HOVER, 0);
  refresh->SetBitmap("유저인터페이스\\styleshop\\btn_refresh_press.bmp", BUTTON_STATE_PRESSED, 0);
  refresh->SetSize(refresh->BitmapWidth(), refresh->BitmapHeight());
  refresh->Move(7, 193);
  refresh->SetId(ID_CANCEL);
  this->AddChild(refresh);

  UIBitmapButton* rotateLeft = new (std::nothrow) UIBitmapButton();
  rotateLeft->SetBitmap("유저인터페이스\\styleshop\\btn_rotatearrow_l_out.bmp", BUTTON_STATE_NORMAL, 0);
  rotateLeft->SetBitmap("유저인터페이스\\styleshop\\btn_rotatearrow_l_over.bmp", BUTTON_STATE_HOVER, 0);
  rotateLeft->SetBitmap("유저인터페이스\\styleshop\\btn_rotatearrow_l_press.bmp", BUTTON_STATE_PRESSED, 0);
  rotateLeft->SetSize(rotateLeft->BitmapWidth(), rotateLeft->BitmapHeight());
  rotateLeft->Move(-rotateLeft->BitmapWidth() - static_cast<int>(this->geometry.width * -0.5), 212);
  rotateLeft->SetId(ID_LEFT);
  this->AddChild(rotateLeft);

  UIBitmapButton* rotateRight = new (std::nothrow) UIBitmapButton();
  rotateRight->SetBitmap("유저인터페이스\\styleshop\\btn_rotatearrow_r_out.bmp", BUTTON_STATE_NORMAL, 0);
  rotateRight->SetBitmap("유저인터페이스\\styleshop\\btn_rotatearrow_r_over.bmp", BUTTON_STATE_HOVER, 0);
  rotateRight->SetBitmap("유저인터페이스\\styleshop\\btn_rotatearrow_r_press.bmp", BUTTON_STATE_PRESSED, 0);
  rotateRight->SetSize(rotateRight->BitmapWidth(), rotateRight->BitmapHeight());
  rotateRight->Move(static_cast<int>(this->geometry.width * 0.5), 212);
  rotateRight->SetId(ID_RIGHT);
  this->AddChild(rotateRight);
}

// OFFSET: 0x00828B90
// FUNCTION: fn_10336
void UIDisplayCharacter::OnCreate(int width, int height) {
  this->Resize(width, height);
  this->animationStartTick = timeGetTime();
  if (!this->hideFavoriteButton) {
    this->CreateButtons();
  }

  this->LoadSessionStyle();
  this->shadow.x = static_cast<int>(std::round(static_cast<float>(this->geometry.width) * 0.55f) - 40.0f);
  this->shadow.y = static_cast<int>(std::round(static_cast<float>(this->geometry.height) * 0.877f) - 17.0f);
}

// OFFSET: 0x00829080
// FUNCTION: fn_10338
void UIShowInfoWnd::OnCreate(int, int) {
  for (int i = 0; i < 8; ++i) {
    this->m_checks[i] = new (std::nothrow) UICheckBox();
    this->m_checks[i]->SetSize(17, 13);
    this->m_checks[i]->SetBitmaps("유저인터페이스\\styleshop\\check_able.bmp", "유저인터페이스\\styleshop\\Notcheck.bmp");
    this->m_checks[i]->SetChecked(CHECKBOX_UNCHECKED);
    this->m_checks[i]->Move(static_cast<int>(this->geometry.width * 0.1), this->geometry.height / 8 * i + this->m_checkTop);
    this->m_checks[i]->SetId(ID_BUTTON1);
    this->AddChild(this->m_checks[i]);
  }

  this->ResetCheckBoxes();
}

// OFFSET: 0x00827710
// FUNCTION: fn_52367
void UI2ndCostumeWnd::UpdateCheckBoxes() {
  this->m_hideCheckBox->SetChecked(this->m_display->job == JT_NOVICE);
  this->m_showCheckBox->SetChecked(this->m_hideCheckBox->geometry.state == CHECKBOX_UNCHECKED);
}

// OFFSET: 0x00827D00
// FUNCTION: fn_10332
void UI2ndCostumeWnd::OnCreate(int, int) {
  this->m_display = new (std::nothrow) UIDisplayCharacter();
  this->m_display->SetSize(static_cast<int>(std::round(static_cast<float>(this->geometry.width) * 0.552f)),
                           static_cast<int>(std::round(static_cast<float>(this->geometry.height) * 0.8f)));
  this->m_display->Move(0, 0);
  this->AddChild(this->m_display);

  this->m_hideCheckBox = new (std::nothrow) UI2ndCostumeCheckBox();
  this->m_hideCheckBox->SetSize(17, 13);
  this->m_hideCheckBox->SetBitmaps("유저인터페이스\\styleshop\\check_able.bmp", "유저인터페이스\\styleshop\\Notcheck.bmp");
  this->m_hideCheckBox->SetChecked(CHECKBOX_UNCHECKED);
  this->m_hideCheckBox->Move(13, 230);
  this->AddChild(this->m_hideCheckBox);

  UIStaticText* hideText = new (std::nothrow) UIStaticText();
  hideText->SetSize(100, 12);
  hideText->Move(this->m_hideCheckBox->geometry.x + this->m_hideCheckBox->geometry.width + 5, 235);
  hideText->SetText(LookupMessage(MSI_STYLING_SHOP_BASICSTYLE), 0);
  hideText->SetFont(0, 11, 0, 0);
  this->AddChild(hideText);

  this->m_showCheckBox = new (std::nothrow) UI2ndCostumeCheckBox();
  this->m_showCheckBox->SetSize(17, 13);
  this->m_showCheckBox->SetBitmaps("유저인터페이스\\styleshop\\check_able.bmp", "유저인터페이스\\styleshop\\Notcheck.bmp");
  this->m_showCheckBox->SetChecked(CHECKBOX_UNCHECKED);
  this->m_showCheckBox->Move(13, 255);
  this->AddChild(this->m_showCheckBox);

  UIStaticText* showText = new (std::nothrow) UIStaticText();
  showText->SetSize(100, 12);
  showText->Move(this->m_showCheckBox->geometry.x + this->m_showCheckBox->geometry.width + 5, 260);
  showText->SetText(LookupMessage(MSI_STYLING_SHOP_2NDCOSTUMEWND), 0);
  showText->SetFont(0, 11, 0, 0);
  this->AddChild(showText);

  this->m_showInfo = new (std::nothrow) UIShowInfoWnd();
  this->m_showInfo->SetSize(this->geometry.width - this->m_display->geometry.width, this->geometry.height);
  const int layout = STYLINGSHOP_LAYOUT_2ND_COSTUME;
  this->m_showInfo->ArrangeCheckBoxes(layout);
  this->m_showInfo->Move(this->m_display->geometry.width, 13);
  this->m_showInfo->m_display = this->m_display;
  this->AddChild(this->m_showInfo);

  this->UpdateCheckBoxes();
}

// OFFSET: 0x00828380
// FUNCTION: fn_10334
void UIBasicStylingWnd::OnCreate(int, int) {
  this->m_display = new (std::nothrow) UIDisplayCharacter();
  this->m_display->SetSize(static_cast<int>(std::round(static_cast<float>(this->geometry.width) * 0.552f)),
                           static_cast<int>(std::round(static_cast<float>(this->geometry.height) * 0.8f)));
  this->m_display->LoadCostumes();
  this->m_display->Move(0, 0);
  this->AddChild(this->m_display);

  int count = 0;
  const int type = STYLE_TABLE_HEAD_PALETTE;
  g_session.m_hotkeyScript->Call("StylingShop_GetSizeInTable", "s>d", this->m_display->GetStyleTable(type).c_str(), &count);
  for (int i = 0; i < count; ++i) {
    char normal[64];
    char hover[64];
    char pressed[64];
    std::memset(normal, 0, sizeof(normal));
    std::memset(hover, 0, sizeof(hover));
    std::memset(pressed, 0, sizeof(pressed));
    sprintf_s(normal, sizeof(normal), "유저인터페이스\\styleshop\\color%02d_off.bmp", i + 1);
    sprintf_s(hover, sizeof(hover), "유저인터페이스\\styleshop\\color%02d_off_over.bmp", i + 1);
    sprintf_s(pressed, sizeof(pressed), "유저인터페이스\\styleshop\\color%02d_on.bmp", i + 1);

    UIStylingShopButton* button = new (std::nothrow) UIStylingShopButton();
    UIButton* paletteButton = button;
    button->SetBitmap(normal, BUTTON_STATE_NORMAL, 0);
    button->SetBitmap(hover, BUTTON_STATE_HOVER, 0);
    button->SetBitmap(pressed, BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move((button->BitmapWidth() + 4) * (i % 4) + 108, (button->BitmapHeight() + 4) * (i / 4) + 237);
    button->SetId(STYLINGSHOP_BUTTON_PALETTE);
    this->AddChild(button);
    this->m_paletteButtons.push_back(paletteButton);
  }

  UIStylingShopButton* defaultButton = new (std::nothrow) UIStylingShopButton();
  defaultButton->SetBitmap("유저인터페이스\\styleshop\\color00_off.bmp", BUTTON_STATE_NORMAL, 0);
  defaultButton->SetBitmap("유저인터페이스\\styleshop\\color00_on.bmp", BUTTON_STATE_PRESSED, 0);
  defaultButton->SetSize(defaultButton->BitmapWidth(), defaultButton->BitmapHeight());
  defaultButton->Move(77, 256);
  defaultButton->SetId(STYLINGSHOP_BUTTON_PALETTE);
  this->AddChild(defaultButton);
  this->m_defaultPaletteButton = defaultButton;
  g_windowMgr.LookupWindow(WID_STYLINGSHOPWND);

  this->m_showInfo = new (std::nothrow) UIShowInfoWnd();
  this->m_showInfo->SetSize(this->geometry.width - this->m_display->geometry.width, this->geometry.height);
  const int layout = ID_BASE;
  this->m_showInfo->ArrangeCheckBoxes(layout);
  this->m_showInfo->Move(this->m_display->geometry.width, 13);
  this->m_showInfo->m_display = this->m_display;
  this->AddChild(this->m_showInfo);
}

// OFFSET: 0x008288C0
// FUNCTION: fn_10335
void UICostumeChangeWnd::OnCreate(int, int) {
  this->m_display = new UIDisplayCharacter();
  this->m_display->SetSize(static_cast<int>(std::round(static_cast<float>(this->geometry.width) * 0.552f)),
                           static_cast<int>(std::round(static_cast<float>(this->geometry.height) * 0.8f)));
  this->m_display->LoadCostumes();
  this->m_display->Move(0, 0);
  this->AddChild(this->m_display);

  this->m_showInfo = new UIShowInfoWnd();
  this->m_showInfo->SetSize(this->geometry.width - this->m_display->geometry.width, this->geometry.height);
  const int layout = STYLINGSHOP_TAB_COSTUME_CHANGE;
  this->m_showInfo->ArrangeCheckBoxes(layout);
  this->m_showInfo->Move(this->m_display->geometry.width, 13);
  this->m_showInfo->m_display = this->m_display;
  this->AddChild(this->m_showInfo);

  UIBitmapButton* previous = new UIBitmapButton();
  previous->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_l_upper_out.bmp", BUTTON_STATE_NORMAL, 0);
  previous->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_l_upper_over.bmp", BUTTON_STATE_HOVER, 0);
  previous->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_l_upper_over.bmp", BUTTON_STATE_PRESSED, 0);
  previous->SetSize(previous->BitmapWidth(), previous->BitmapHeight());
  previous->Move(19, 248);
  previous->SetId(STYLINGSHOP_BUTTON_JOB_PREV);
  previous->Enable(1);
  this->AddChild(previous);

  UIBitmapButton* next = new UIBitmapButton();
  next->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_r_upper_out.bmp", BUTTON_STATE_NORMAL, 0);
  next->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_r_upper_over.bmp", BUTTON_STATE_HOVER, 0);
  next->SetBitmap("유저인터페이스\\styleshop\\arrow_chr_r_upper_over.bmp", BUTTON_STATE_PRESSED, 0);
  next->SetSize(next->BitmapWidth(), next->BitmapHeight());
  next->Move(220, 248);
  next->SetId(STYLINGSHOP_BUTTON_JOB_NEXT);
  next->Enable(1);
  this->AddChild(next);
}

// OFFSET: 0x00823840
// FUNCTION: fn_51306
UIAccessoryCusWnd::~UIAccessoryCusWnd() = default;

// OFFSET: 0x00823B40
// FUNCTION: fn_51308
UISlotOfMyStyleWnd::~UISlotOfMyStyleWnd() = default;

// OFFSET: 0x00825700
// FUNCTION: fn_51538
bool UIStylingshopTabParentWnd::SendStyleChange() {
  if (this->m_showInfo) {
    return this->m_showInfo->SendStyleChange();
  }
  return false;
}

// OFFSET: 0x00826400
// FUNCTION: fn_51540
UIStylingshopTabParentWnd* UIStylingShopWnd::GetAccessoryTab() {
  for (auto it = this->m_tabs.begin(); it != this->m_tabs.end(); ++it) {
    if (it->first->geometry.id == STYLINGSHOP_TAB_ACCESSORY) {
      return it->second;
    }
  }
  return nullptr;
}

// OFFSET: 0x00826470
// FUNCTION: fn_51542
void UIMyStyleWnd::SelectSlotAt(const int& x, const int&) {
  if (this->geometry.visible) {
    this->m_selectedSlot = x / (this->geometry.width / 2);
  }
}

// OFFSET: 0x00827850
// FUNCTION: fn_51544
bool UIMyStyleWnd::IsFull() const {
  for (int i = 0; i < 2; ++i) {
    if (!this->m_slots[i]) {
      return false;
    }
  }
  return true;
}

// OFFSET: 0x00827870
// FUNCTION: fn_51548
bool UIStylingShopWnd::IsMyStyleFull() {
  for (auto it = this->m_tabs.begin(); it != this->m_tabs.end(); ++it) {
    if (it->first->geometry.id == STYLINGSHOP_TAB_FAVORITE) {
      return static_cast<UIMyStyleWnd*>(it->second)->IsFull();
    }
  }
  return false;
}

// OFFSET: 0x0082E020
// FUNCTION: fn_51556
void UIDisplayCharacter::ToggleBottomAccessory(const int& accessory, const int& itemId) {
  if (accessory != this->bottomAccessory) {
    this->bottomAccessoryItemId = itemId;
    this->bottomAccessory = accessory;
  } else {
    this->bottomAccessoryItemId = 0;
    this->bottomAccessory = 0;
  }
}

// OFFSET: 0x0082E060
// FUNCTION: fn_51564
void UIStylingShopWnd::SetPreviewStyle(const UIDisplayCharacter* other) {
  this->m_preview->CopyStyle(other);
}

// OFFSET: 0x0082E070
// FUNCTION: fn_51577
void UIDisplayCharacter::ToggleMiddleAccessory(const int& accessory, const int& itemId) {
  if (accessory != this->middleAccessory) {
    this->middleAccessoryItemId = itemId;
    this->middleAccessory = accessory;
  } else {
    this->middleAccessoryItemId = 0;
    this->middleAccessory = 0;
  }
}

// OFFSET: 0x0082E4A0
// FUNCTION: fn_51585
void UIDisplayCharacter::ToggleTopAccessory(const int& accessory, const int& itemId) {
  if (accessory != this->topAccessory) {
    this->topAccessoryItemId = itemId;
    this->topAccessory = accessory;
  } else {
    this->topAccessoryItemId = 0;
    this->topAccessory = 0;
  }
}

// OFFSET: 0x0082E4E0
// FUNCTION: fn_51591
void UIStylingshopTabParentWnd::SetTabVisible(unsigned int index, bool visible) {
  if (index <= 4) {
    this->tabVisible[index] = visible;
  }
}

// OFFSET: 0x0082E740
// FUNCTION: fn_51592
void UIDisplayCharacter::SetStyle(int head, int job, int bodyStyle, int headPalette, int topAccessory, int middleAccessory, int bottomAccessory, int robe) {
  this->robe = robe;
  this->head = head;
  this->job = job;
  this->headPalette = headPalette;
  this->bodyStyle = bodyStyle;
  this->topAccessory = topAccessory;
  this->middleAccessory = middleAccessory;
  this->bottomAccessory = bottomAccessory;
}

// OFFSET: 0x0082E790
// FUNCTION: fn_51593
void UIDisplayCharacter::SelectNextJob() {
  if (this->m_jobs.size() < 2) {
    return;
  }

  std::map<int, int>::iterator it = this->m_jobs.find(this->job);
  if (it != this->m_jobs.end()) {
    ++it;
  }
  if (it == this->m_jobs.end()) {
    it = this->m_jobs.begin();
  }
  this->job = it->first;
}

// OFFSET: 0x0082ECF0
// FUNCTION: fn_51594
void UIDisplayCharacter::SelectPreviousJob() {
  if (this->m_jobs.size() < 2) {
    return;
  }

  std::map<int, int>::iterator it = this->m_jobs.find(this->job);
  if (it == this->m_jobs.end()) {
    it = --this->m_jobs.end();
  }
  if (it == this->m_jobs.begin()) {
    it = --this->m_jobs.end();
  } else {
    --it;
  }
  this->job = it->first;
}

// INLINED
static void SetLabelFont(UIStaticText* label, int family, int height) {
  label->fontFamily = family;
  label->fontHeight = height;
  label->bold = 0;
  label->italic = 0;
}

// OFFSET: 0x00864DB0
// FUNCTION: fn_10918
int UIMerchantShopTitle::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    break;

  case UM_SETINFO: {
    char* text = reinterpret_cast<char*>(a);
    if (g_forbiddenWords.Contains(text) == true) {
      std::string masked = "";
      g_forbiddenWords.Mask(text, &masked);
    }

    std::string title(text);
    const std::size_t end = title.find('\r');
    if (end != std::string::npos) {
      title = title.substr(0, end);
    }

    const char* fitted = title.c_str();
    this->fontStyle = static_cast<std::int16_t>(b);
    switch (this->fontStyle) {
    case TEXT_FONT_STYLE_RIX_LOVEANGEL:
      SetLabelFont(this->label, 21, 12);
      break;
    case TEXT_FONT_STYLE_RIX_SQUIRREL:
      SetLabelFont(this->label, 20, 12);
      break;
    case TEXT_FONT_STYLE_RIX_NHCGOGO:
      SetLabelFont(this->label, 22, 12);
      break;
    case TEXT_FONT_STYLE_RIX_DIARY:
      SetLabelFont(this->label, 23, 12);
      break;
    case TEXT_FONT_STYLE_RIX_MINI_HEART:
      SetLabelFont(this->label, 24, 12);
      break;
    case TEXT_FONT_STYLE_RIX_FRESHMAN:
      SetLabelFont(this->label, 25, 12);
      break;
    case TEXT_FONT_STYLE_RIX_KID:
      SetLabelFont(this->label, 26, 12);
      break;
    case TEXT_FONT_STYLE_RIX_MAGIC:
      SetLabelFont(this->label, 27, 12);
      break;
    case TEXT_FONT_STYLE_RIX_JJANGU:
      SetLabelFont(this->label, 28, 12);
      break;
    default:
      SetLabelFont(this->label, 0, 12);
      break;
    }
    this->label->SetTextFitted(fitted);
    this->Invalidate();
    break;
  }

  case UM_SETNAID:
    this->ownerAid = a;
    break;

  default:
    return UIWindow::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

#include "UI/Guild/UIGuildHelperWnd.h"
#include "Contents/Skin/SkinMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Window/InputFocus.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowManagerWindows.h"
#include "UI/Text/UIStaticText.h"
#include "Contents/Guild/GuildTip.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "UI/Text/UITextViewer.h"
#include "Resource/MSGSTRINGID.h"
#include <mbstring.h>
#include <string>
#include <windows.h>
#include <timeapi.h>

// OFFSET: 0x0095DB20
// FUNCTION: fn_13071
void UIGuildHelperWnd::Paint() {
  this->DrawTitleBar(true, LookupMessage(MSI_GUILD_HELPER), 0);
  this->DrawPanelBackground(17, 0, "");
  this->DrawButtonBar(2, 0, 1);
  this->DrawTextAt(15, 32, LookupMessage(MSI_NO_GUILD_CURRENTLY_PARTICIPATED_IN), 0, 0, 12, 0, 0, 0);
}

// OFFSET: 0x0095D5C0
// FUNCTION: fn_13069
void UICreateGuildWnd::Paint() {
  this->DrawPanelBackground(17, 0, "");
  this->DrawButtonBar(2, 0, 1);
  const auto drawPrompt = [this](int titleId, int promptId) {
    const char* title = LookupMessage(titleId);
    this->DrawTitleBar(true, title, 0);
    const char* prompt = LookupMessage(promptId);
    this->DrawTextAt(16, 23, prompt, 0, 0, 12, 0, 0, 0);
  };
  if (this->m_mode == 0) {
    drawPrompt(MSI_CREATE_GUILD, MIS_PUT_GUILD_NAME_IN);
  } else {
    drawPrompt(MSI_GUILD_DISBAND, MSI_PUT_DISBAND_GUILDNAME);
  }
}

// OFFSET: 0x0095F420
// FUNCTION: fn_13078
void UIGuildTipWnd::Paint() {
  this->DrawTitleBar(true, LookupMessage(MIS_GUILD_TIP), 0);
  this->DrawPanelBackground(17, 0, "");
  this->DrawButtonBar(2, 0, 1);
}

// OFFSET: 0x0095E310
// FUNCTION: fn_13073
void UIGuildLeaveReasonDescWnd::Paint() {
  this->DrawBorder(0, 0, 0, 0);
}

// OFFSET: 0x00958070
// FUNCTION: fn_13055
void UICreateGuildWnd::OnCreate(int, int) {
  this->m_nameEdit = new UIEditCtrl();
  this->m_nameEdit->SetSize(124, 20);
  this->m_nameEdit->Move(13, 42);
  this->m_nameEdit->maximum = 23;
  this->m_nameEdit->Background(230, 230, 230);
  this->AddChild(this->m_nameEdit);

  {
    const std::string prefix("유저인터페이스\\");
    int positions[2][2] = {{this->geometry.width - 92, this->geometry.height - 24}, {this->geometry.width - 46, this->geometry.height - 24}};
    const char* names[2][3] = {{"btn_ok", "btn_ok_a", "btn_ok_b"}, {"btn_cancel", "btn_cancel_a", "btn_cancel_b"}};
    int ids[2] = {ID_OK, ID_CANCEL};
    for (unsigned int i = 0; i < 2; ++i) {
      UIBitmapButton* button = new UIBitmapButton();
      button->SetBitmap((prefix + names[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
      button->SetBitmap((prefix + names[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
      button->SetBitmap((prefix + names[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
      button->SetSize(button->BitmapWidth(), button->BitmapHeight());
      button->Move(positions[i][0], positions[i][1]);
      button->SetId(ids[i]);
      this->AddChild(button);
    }
  }

  g_windowMgr.SetFocus(this->m_nameEdit);
  this->m_message0 = ID_OK;
}

// OFFSET: 0x00958990
// FUNCTION: fn_13058
void UIGuildHelperWnd::OnCreate(int width, int height) {
  const std::string prefix("유저인터페이스\\guild_helper\\");
  const char* names[3][3] = {
    {"btn_help", "btn_help_a", "btn_help_b"}, {"create_guild", "create_guild_a", "create_guild_b"}, {"btn_ok", "btn_ok_a", "btn_ok_b"}
  };
  const int ids[3] = {ID_HELP, ID_CREATE_GUILD, ID_OK};

  for (unsigned int i = 0; i < 3; ++i) {
    this->m_button = new UIBitmapButton();
    this->m_button->SetBitmap((prefix + names[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_button->SetBitmap((prefix + names[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_button->SetBitmap((prefix + names[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_button->SetSize(this->m_button->BitmapWidth(), this->m_button->BitmapHeight());
    if (static_cast<int>(i) < 2) {
      this->m_button->Move(i * 62 + 8, height - 24);
    } else {
      this->m_button->Move(width - 52, height - 24);
    }
    this->m_button->SetId(ids[i]);
    this->AddChild(this->m_button);
  }
}

// OFFSET: 0x009597E0
// FUNCTION: fn_13060
void UIGuildLeaveReasonDescWnd::OnCreate(int, int) {
  this->m_reasonEdit = new UIEditCtrl();
  this->m_reasonEdit->SetSize(this->geometry.width - 32, 16);
  this->m_reasonEdit->Move(15, 22);
  this->m_reasonEdit->maximum = 39;
  this->m_reasonEdit->Background(232, 232, 232);
  this->m_reasonEdit->SetText("");
  this->AddChild(this->m_reasonEdit);

  g_windowMgr.SetFocus(this->m_reasonEdit);

  this->m_reasonText = new UIStaticText();
  this->m_reasonText->SetSize(this->geometry.width - 30, 15);
  this->m_reasonText->Move(15, 6);
  this->m_reasonText->SetText(LookupMessage(MSI_PLEASE_INPUT_WHY_LEAVING), 0);
  this->AddChild(this->m_reasonText);

  {
    const std::string prefix("유저인터페이스\\");
    int positions[2][2] = {{this->geometry.width - 101, this->geometry.height - 32}, {this->geometry.width - 55, this->geometry.height - 32}};
    const char* names[2][3] = {{"btn_ok", "btn_ok_a", "btn_ok_b"}, {"btn_cancel", "btn_cancel_a", "btn_cancel_b"}};
    int ids[2] = {ID_OK, ID_CANCEL};

    for (int i = 0; i < 2; ++i) {
      UIBitmapButton* button = new UIBitmapButton();
      button->SetBitmap((prefix + names[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
      button->SetBitmap((prefix + names[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
      button->SetBitmap((prefix + names[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
      button->SetSize(button->BitmapWidth(), button->BitmapHeight());
      button->Move(positions[i][0], positions[i][1]);
      button->SetId(ids[i]);
      this->AddChild(button);
    }
  }

  this->m_message0 = ID_OK;
}

// OFFSET: 0x0095CCD0
// FUNCTION: fn_13065
void UIGuildTipWnd::OnCreate(int width, int height) {
  this->m_textViewer = new UITextViewer();
  this->m_textViewer->Configure(10, 22, width - 15, height - 55, 0);

  unsigned int red;
  unsigned int green;
  unsigned int blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  UITextViewer* viewer = this->m_textViewer;
  const COLORREF color = RGB(red, green, blue);
  viewer->SetBackgroundColor(color | 0xFF000000);
  this->AddChild(this->m_textViewer);

  bool needsLoad = !g_guildTip.m_bTryLoading;
  if (needsLoad) {
    g_guildTip.Load();
  }

  if (g_guildTip.m_tipList.size() != 0) {
    std::vector<StringList> tipList = g_guildTip.GetTipList();
    for (auto tipIt = tipList.begin(); tipIt != tipList.end(); ++tipIt) {
      const auto& tip = *tipIt;
      for (unsigned int i = 0; i < tip.size(); ++i) {
        this->m_textViewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(tip[i].c_str()), 50, 0, 0);
      }
    }
  }

  const std::string prefix("유저인터페이스\\");
  this->m_closeButton = new UIBitmapButton();
  this->m_closeButton->SetBitmap((prefix + "btn_close" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
  this->m_closeButton->SetBitmap((prefix + "btn_close_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
  this->m_closeButton->SetBitmap((prefix + "btn_close_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
  this->m_closeButton->SetSize(this->m_closeButton->BitmapWidth(), this->m_closeButton->BitmapHeight());
  this->m_closeButton->Move(width - 50, height - 24);
  this->m_closeButton->SetId(ID_CLOSE);
  this->AddChild(this->m_closeButton);
}

