#include "Render/Text/FontCache.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Render/Text/TextContext.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "UI/Lists/ScrollBarState.h"
#include "UI/Lists/UIScrollBar.h"
#include "Client/Mode/CMode.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeDragState.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "File/ShortcutFilename.h"
#include "UI/Buttons/UIBmpTextButton.h"
#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Text/UIStaticText.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Items/ItemDescription.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Edit/UIEditCtrl_Currency.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Client/Input/InputCharset.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Shop/ItemDrawing.h"
#include "UI/Window/WindowBorder.h"
#include "Utility/Text/GroupedInteger.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Window/InputFocus.h"
#include "Contents/Skin/SkinMgr.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Resource/Bitmap/SkinPalette.h"

#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include "UI/Login/UIPasswordWnd.h"
#include "UI/Edit/ItemDropCountMode.h"
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fmt/core.h>
#include <format>

namespace {
#pragma pack(push, 1)
struct RodexCheckRecipientPacket {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ char name[24];
  /* 001A */ std::uint8_t known;
};
#pragma pack(pop)

struct RodexSendMailRequest {
  // OFFSET: 0x007FF080
  // FUNCTION: fn_45809
  ~RodexSendMailRequest() = default;

  /* 0000 */ int recipientId;
  /* 0004 */ std::string recipient;
  /* 001C */ std::string title;
  /* 0034 */ std::string body;
  /* 004C */ int zeny;
};
}

// OFFSET: 0x007FEF20
// FUNCTION: fn_09993
UIRodexEditCtrl3::UIRodexEditCtrl3() : UIEditCtrl3() {
}

// OFFSET: 0x007FEF80
// FUNCTION: fn_09994
UIRodexScrollBar::UIRodexScrollBar() : UIScrollBar() {
  this->arrowLength = 5;
}

// OFFSET: 0x007FF520
// FUNCTION: fn_10002
ITEM_INFO UIRodexComposeWnd::GetItemAtPoint(int x, int y) {
  if (x < 30 || x > 190 || y < 309 || y > 333) {
    return ITEM_INFO(0);
  }

  this->m_itemIndex = 0;
  for (auto item = this->m_items.begin(); item != this->m_items.end(); ++item) {
    const int left = this->m_itemIndex * 34 + 30;
    if (x > left && x < left + 24) {
      return *item;
    }
    ++this->m_itemIndex;
  }
  return ITEM_INFO(0);
}

// OFFSET: 0x007FF5F0
// FUNCTION: fn_52212
bool UIRodexComposeWnd::IsNumericText(const char* value) {
  std::string text(value);
  for (auto it = text.begin(); it != text.end(); ++it) {
    if ((*it < '0' || *it > '9') && *it != ' ') {
      return false;
    }
  }

  return true;
}

// OFFSET: 0x007FF710
// FUNCTION: fn_10003
void UIRodexComposeWnd::InsertItemTag(const ITEM_INFO& item) {
  if (!this->m_tagCtrl) {
    this->m_tagCtrl = new UIItemTagOnMail();
  }

  if (!this->m_tagCtrl) {
    return;
  }

  if (!this->m_tagCtrl->CanInsertTag(item.DisplayName(0), this->m_contents->geometry.width)) {
    return;
  }

  {
    UIItemTagOnMail* tagCtrl = this->m_tagCtrl;
    std::string text = this->m_contents->Text();
    tagCtrl->taggedText = text;
  }
  this->m_contents->SetText(this->m_tagCtrl->AppendTag(item.DisplayName(0)).c_str());
  this->m_contents->MoveCursorToEnd();
  this->m_tagCtrl->AddItemTag(item, 0xd630a9);
}

// OFFSET: 0x007FF940
// FUNCTION: fn_10004
void UIRodexComposeWnd::InsertSkillTag(int tagId) {
  if (!this->m_tagCtrl) {
    this->m_tagCtrl = new UIItemTagOnMail();
    if (!this->m_tagCtrl) {
      return;
    }
  }

  if (this->m_tagCtrl->tags.size() >= 3) {
    return;
  }

  if (this->m_contents->Length() + this->m_contents->tagTextLength > this->m_contents->maximum) {
    return;
  }

  std::string tagText = this->m_tagCtrl->AddSkillTag(tagId, 0xd630a9);
  {
    UIItemTagOnMail* tagCtrl = this->m_tagCtrl;
    std::string text = this->m_contents->Text();
    tagCtrl->taggedText = text;
  }

  this->m_contents->SetText((this->m_contents->Text() + tagText).c_str());
  this->m_contents->MoveCursorToEnd();
}

// OFFSET: 0x00800480
// FUNCTION: fn_10006
void UIRodexEditCtrl3::OnCreate(int width, int height) {
  auto* scrollBar = new UIRodexScrollBar();
  this->scrollBar = scrollBar;
  scrollBar->Configure(width - 5, 0, SCROLLBAR_VERTICAL, height);
  this->AddChild(this->scrollBar);
}

// OFFSET: 0x00800DD0
// FUNCTION: fn_10008
void UIRodexScrollBar::Paint() {
  this->ClearSurface(0xFFFF00FF);

  if (this->maximum == 0) {
    return;
  }

  switch (this->vertical) {
  case SCROLLBAR_VERTICAL: {
    this->FillRegion(0, 0, 5, this->geometry.height, 0xFFFFFF);
    if (this->state == SCROLLBAR_STATE_UP_HOVER) {
      this->DrawBitmap(
        0, 0,
        static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\scrollbar_arrow_upper.bmp"))),
        false
      );
    } else if (this->state == SCROLLBAR_STATE_UP_PRESSED) {
      this->DrawBitmap(
        0, 0,
        static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\scrollbar_arrow_upper.bmp"))),
        false
      );
    } else {
      this->DrawBitmap(
        0, 0,
        static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\scrollbar_arrow_upper.bmp"))),
        false
      );
    }

    int offset = this->ThumbOffset() + this->arrowLength;
    if (offset < 5) {
      offset = 5;
    }

    int length = this->ThumbLength();
    if (this->geometry.height - 10 < length) {
      length = 1;
    }

    this->FillRegion(0, offset, 5, length, 0xE9E9E9);
    if (this->state == SCROLLBAR_STATE_DOWN_HOVER) {
      this->DrawBitmap(
        0, this->geometry.height - this->arrowLength,
        static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\scrollbar_arrow_down.bmp"))),
        false
      );
    } else if (this->state == SCROLLBAR_STATE_DOWN_PRESSED) {
      this->DrawBitmap(
        0, this->geometry.height - this->arrowLength,
        static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\scrollbar_arrow_down.bmp"))),
        false
      );
    } else {
      this->DrawBitmap(
        0, this->geometry.height - this->arrowLength,
        static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\scrollbar_arrow_down.bmp"))),
        false
      );
    }
    break;
  }
  }

  this->minimumThumb = 0;
}

// OFFSET: 0x00800ED0
// FUNCTION: fn_10009
void UIRodexComposeWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    UIFrameWnd::OnLBtnDown(x, y);
  }

  ITEM_INFO item = this->GetItemAtPoint(x, y);
  if (item.itemIndex > 0) {
    g_modeMgr.GetGameMode()->BeginDragItem(DRAG_RODEX_COMPOSE, item, item.quantity, -1);
  }
}

// OFFSET: 0x00800FA0
// FUNCTION: fn_10010
void UIRodexComposeWnd::OnMouseHover(int x, int y) {
  ITEM_INFO item = this->GetItemAtPoint(x, y);
  if (std::atoi(item.itemId.c_str()) != 0) {
    int tooltipX = this->m_itemIndex * 34 + 30;
    int tooltipY = 290;
    this->ToScreen(tooltipX, tooltipY);
    if (item.identified == 1 && item.optionCount != 0) {
      CMode* tooltip = g_modeMgr.currentMode;
      std::uint32_t color = g_session.GetItemNameColor(item);
      tooltip->ShowTooltip(
        FormatOwnedString(LookupMessage(MSI_EA6), item.DisplayName(0).c_str(), item.optionCount).c_str(), tooltipX, tooltipY, color, 0, 1
      );
    } else {
      CMode* tooltip = g_modeMgr.currentMode;
      std::uint32_t color = g_session.GetItemNameColor(item);
      tooltip->ShowTooltip(item.DisplayName(0).c_str(), tooltipX, tooltipY, color, 0, 1);
    }
  }
}

// OFFSET: 0x008011B0
// FUNCTION: fn_10011
void UIRodexComposeWnd::OnProcess() {
  if (g_windowMgr.GetHoverWindow() == this->m_zeny) {
    this->m_zeny->OnProcess();
  }
}

// OFFSET: 0x008011D0
// FUNCTION: fn_10012
void UIRodexComposeWnd::OnRBtnDown(int x, int y) {
  ITEM_INFO item = this->GetItemAtPoint(x, y);
  if (std::atoi(item.itemId.c_str()) != 0) {
    g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND)->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
  }
}

// OFFSET: 0x007FEDD0
// FUNCTION: fn_09992
UIRodexComposeWnd::UIRodexComposeWnd()
    : UIFrameWnd(0), m_recipientEdit(nullptr), m_confirmedRecipientEdit(nullptr), m_confirmRecipientButton(nullptr), m_recipientLevelText(nullptr),
      m_recipientJobText(nullptr), m_recipientIdText(nullptr), m_recipientId(0), m_titleEdit(nullptr), m_contents(nullptr), m_sendButton(nullptr),
      m_zeny(nullptr), m_reservedStateA(0), m_reservedStateB(0) {
  this->m_tagCtrl = nullptr;
  this->m_tax = 0;
  this->m_itemIndex = 0;
  this->m_items.clear();
}

// OFFSET: 0x007FEFE0
// FUNCTION: fn_45808
UIRodexComposeWnd::~UIRodexComposeWnd() {
  if (this->m_tagCtrl) {
    this->m_tagCtrl->ClearTags();
    delete this->m_tagCtrl;
  }
}

// OFFSET: 0x007FF260
// FUNCTION: fn_09998
int UIRodexComposeWnd::MeasureText(const std::string& text, const unsigned& bytes) {
  return this->TextWidth(text.c_str(), bytes, 0, 12, 0, 0);
}

// FOLDED: fn_10014
void UIRodexComposeWnd::SetRecipientName(const char* name) {
  this->m_recipientEdit->SetText(name);
}

// OFFSET: 0x007FF290
// FUNCTION: fn_09999
void UIRodexComposeWnd::SetRecipient(int id, unsigned short job, unsigned short level, const char* name) {
  this->m_recipientLevelText->SetTextWithinWidth(FormatOwnedString("Lv%d", level).c_str(), 0);
  this->m_recipientLevelText->Show(WINDOW_VISIBLE);
  this->m_recipientJobText->SetTextWithinWidth(g_session.GetJobName(job, 99), 0);
  this->m_recipientJobText->Show(WINDOW_VISIBLE);
  this->m_recipientId = id;
  this->m_recipientIdText->SetTextWithinWidth(g_session.ShortcutFilename(id).c_str(), 0);
  this->m_recipientIdText->Show(WINDOW_VISIBLE);
  this->m_recipientEdit->Show(WINDOW_HIDDEN);
  this->m_confirmRecipientButton->Enable(0);
  this->m_confirmedRecipientEdit->Show(WINDOW_VISIBLE);
  this->m_confirmedRecipientEdit->SetText(name);
}

// OFFSET: 0x007FF400
// FUNCTION: fn_10000
void UIRodexComposeWnd::DragAndDrop(int x, int y, std::intptr_t value) {
  if (!g_windowMgr.rodexComposeWnd) {
    UIWindow::DragAndDrop(x, y, value);
    return;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  const ModeDragState* drag = reinterpret_cast<const ModeDragState*>(value);
  if (drag->source == DRAG_ITEM_INVENTORY) {
    if (drag->quantity == 1) {
      this->SendMsg(nullptr, UM_DROP, 0, 0, 0, 0);
    } else {
      g_windowMgr.ShowWindowById(WID_ITEMDROPCNTWND, 1);
      g_windowMgr.itemDropCntWnd->SendMsg(nullptr, UM_SETSTATE, ITEM_DROP_COUNT_RODEX_COMPOSE, 0, 0, 0);
    }
  } else {
    mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
  }
}

// OFFSET: 0x007FF4A0
// FUNCTION: fn_10001
std::int64_t UIRodexComposeWnd::GetZeny() {
  char text[260];
  std::memset(text, 0, sizeof(text));
  strcpy_s(text, sizeof(text), this->m_zeny->Text());
  g_session.IsNumberWithCommas(text);
  return _atoi64(text);
}

// OFFSET: 0x008012A0
// FUNCTION: fn_10013
int UIRodexComposeWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_COMMAND:
    switch (argument1) {
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_RODEXCOMPOSEWND);
      break;
    case ID_CHECK:
      if (this->m_recipientEdit->Length() != 0 && this->m_recipientEdit->Length() < 24) {
        if (GetNavigationLinkParser()->HasLink(this->m_recipientEdit->Text())) {
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOT_USING_TAG_TO_NAME)), 0x64FFFF, 0, 0, 0);
          break;
        }

        RodexCheckRecipientPacket packet;
        packet.packetType = ID_CZ_CHECK_RODEX_RECEIVE;
        std::memset(packet.name, 0, sizeof(packet.name));
        strcpy_s(packet.name, sizeof(packet.name), this->m_recipientEdit->Text());
        if (g_session.HasCharacterName(packet.name)) {
          packet.known = 1;
        } else {
          packet.known = g_session.IsKnownName(packet.name);
        }
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
        break;
      }

      if (this->m_recipientEdit->Length() >= 24) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAIELD_SEND_MAIL_TO)), 0x64FFFF, 0, 0, 0);
      }
      if (GetNavigationLinkParser()->HasLink(this->m_recipientEdit->Text())) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOT_USING_TAG_TO_NAME)), 0x64FFFF, 0, 0, 0);
        break;
      }
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVALID_MAIL_RECIEVER_INFO)), 0x64FFFF, 0, 0, 0);
      break;
    case ID_SEND: {
      if (this->m_recipientEdit->Length() == 0 && this->m_confirmedRecipientEdit->Length() == 0) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVALID_MAIL_RECIEVER_INFO)), 0x64FFFF, 0, 0, 0);
        break;
      }
      if (this->m_titleEdit->Length() < 4 || this->m_titleEdit->Length() >= 51) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVALID_MAIL_TITLE_INFO)), 0x64FFFF, 0, 0, 0);
        break;
      }
      if (this->m_contents->Length() >= 1001) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVALID_MAIL_CONTENTS_INFO)), 0x64FFFF, 0, 0, 0);
        break;
      }

      const std::int64_t zeny = this->GetZeny();
      if (zeny > 0) {
        if (zeny > g_session.m_zeny) {
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_SEND_MAIL_ZENY)), 0x64FFFF, 0, 0, 0);
          break;
        }
        if (zeny + this->m_tax > g_session.m_zeny) {
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_SEND_MAIL_ITEMS)), 0x64FFFF, 0, 0, 0);
          break;
        }
      }
      if (this->m_tax > 0 && this->m_tax > g_session.m_zeny) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_SEND_MAIL_ITEMS)), 0x64FFFF, 0, 0, 0);
        break;
      }

      if (this->m_recipientIdText->GetText().length() > 0) {
        std::string body(this->m_contents->Text());
        if (GetNavigationLinkParser()->HasLink(this->m_contents->Text())) {
          this->m_contents->SetText("");
          body.clear();
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MSG_IS_ILLEGAL_MSG)), 0xFF, 0, 0, 0);
          break;
        }

        if (this->m_contents->links.size() != 0) {
          body.clear();
          body = this->m_contents->TakePendingText();
        }

        auto* tagCtrl = this->m_tagCtrl;
        if (tagCtrl && tagCtrl->linkedText.size() != 0) {
          body = tagCtrl->linkedText.c_str();
        }

        RodexSendMailRequest mail;
        mail.recipientId = this->m_recipientId;
        mail.recipient = this->m_confirmedRecipientEdit->Text();
        mail.title = this->m_titleEdit->Text();
        mail.body = body;
        mail.zeny = static_cast<int>(zeny);
        g_modeMgr.GetGameMode()->SendMsg(MM_SEND_MAIL, reinterpret_cast<int>(&mail), 0, 0, 0);
        break;
      }

      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_INVALID_CCODE_INFO)), 0x64FFFF, 0, 0, 0);
      break;
    }
    }
    break;
  case UM_DROP: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    g_modeMgr.GetGameMode()->SendMsg(MM_ADD_MAIL_ITEM, mode->drag.id, mode->drag.quantity, 0, 0);
    g_modeMgr.GetGameMode()->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
    break;
  }
  case UM_DECITEM: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    g_modeMgr.GetGameMode()->SendMsg(MM_REMOVE_RODEX_ITEM, mode->drag.id, mode->drag.quantity, 0, 0);
    g_modeMgr.GetGameMode()->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
    break;
  }
  case UM_REFRESHITEM:
    this->m_items.clear();
    for (int i = 0; i < 5; ++i) {
      ITEM_INFO item = g_session.GetSelectionItemAt(i);
      if (item.quantity > 0) {
        this->m_items.push_back(item);
      }
    }
    this->Invalidate();
    break;
  case UM_TEXT_LBTN_UP:
    if (argument3 > 0) {
      UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND);
      if (window) {
        window->SendMsg(nullptr, UM_ITEMEXPLANATION, argument3, 0, 0, 0);
      }
    }
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
  return 0;
}

// OFFSET: 0x00800530
// FUNCTION: fn_10007
void UIRodexComposeWnd::Paint() {
  this->ClearSurface(0x00FF00FF);

  this->DrawBitmap(
    0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\bg_rodex_read.bmp"))), false
  );

  if (this->m_confirmedRecipientEdit->geometry.visible == 1) {
    this->DrawBitmap(
      161, 21, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\bg_id_balloon.bmp"))), true
    );
  }

  this->DrawTextAt(261, 276, fmt::format("/ {}", 1000).c_str(), 0, 0, 10, 0xD66E44, 0, 0);
  this->DrawRightAlignedText(258, 276, FormatOwnedString("%d", this->m_contents->Length() + this->m_contents->tagTextLength).c_str(), 0, 0, 10, 0xD66E44, 0);

  this->DrawBitmap(
    199, 305, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\bg_weight.bmp"))), true
  );

  this->DrawTextAt(245, 316, LookupMessage(MSI_MAX_WEIGHT_IN_RODEX_CLIENT), 0, 0, 11, 0x737373, 0, 0);
  this->DrawRightAlignedText(244, 316, FormatOwnedString("%d", g_session.rodexAttachedWeight).c_str(), 0, 0, 11, 0x737373, 0);

  this->FillRegion(35, 347, 95, 16, 0xFFFFFF);
  this->DrawRectOutline(35, 347, 95, 16, 0xA6A6A6);

  this->DrawBitmap(
    19, 342, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\icon_zeny.bmp"))), true
  );

  this->DrawTextAt(135, 350, "/", 0, 0, 11, 0x737373, 0, 0);

  char zenyBuf[260] = {};
  FormatGroupedInteger(static_cast<std::int64_t>(g_session.m_zeny), zenyBuf, sizeof(zenyBuf));
  this->DrawTextAt(144, 350, FormatOwnedString("%s Zeny", zenyBuf).c_str(), 0, 0, 11, 0x737373, 1, 0);

  this->DrawBitmap(9, 377, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\bg_tax.bmp"))), true);

  char taxBuf[260] = {};
  std::int64_t tax = g_session.CountSelectionItems() * 2500;
  std::int64_t inputZeny = this->GetZeny();
  if (this->m_zeny->Text() != nullptr) {
    this->m_tax = tax + (inputZeny * 2) / 100;
    FormatGroupedInteger(this->m_tax, taxBuf, sizeof(taxBuf));
  } else {
    FormatGroupedInteger(tax, taxBuf, sizeof(taxBuf));
  }
  std::uint32_t taxColor = (inputZeny + this->m_tax > g_session.m_zeny) ? 0x4E71CF : 0;
  this->DrawRightAlignedText(104, 382, taxBuf, 0, 0, 11, taxColor, 0);

  if (this->m_zeny->Length() != 0) {
    if (inputZeny > g_session.m_zeny) {
      this->m_zeny->TextColor(0xFF, 0, 0, 0xFFFFFFFF);
    } else if (inputZeny + this->m_tax > g_session.m_zeny) {
      this->m_zeny->TextColor(0xFF, 0, 0, 0xFFFFFFFF);
    } else {
      this->m_zeny->TextColor(0, 0, 0, 0xFFFFFFFF);
    }
  }

  for (int x = 26; x < 196; x += 34) {
    this->DrawBitmap(
      x, 319, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\shadow_item_off.bmp"))),
      true
    );
  }

  int index = 0;
  for (auto item = this->m_items.begin(); item != this->m_items.end(); ++item) {
    int itemX = index * 34 + 30;
    this->DrawBitmap(
      itemX - 4, 319,
      static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\shadow_item_on.bmp"))), true
    );
    if (this->m_tax > g_session.m_zeny) {
      this->DrawItemAndQuantityAuxiliary(2, itemX, 309, *item, item->identified, 0);
    } else {
      this->DrawItemAndQuantity(itemX, 309, *item, 0, 0);
    }
    if (0 < item->grade) {
      this->DrawBitmap(
        itemX, 321,
        static_cast<CBitmapRes*>(
          ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\grade_icon%d.bmp", static_cast<int>(item->grade)).c_str()))
        ),
        true
      );
    }
    ++index;
  }

  if (this->m_tagCtrl) {
    this->m_tagCtrl->SetLines(this->m_contents->wrappedLines);
    this->m_tagCtrl->SetTaggedText(this->m_contents->Text(), this->m_contents->geometry.width);
    this->m_tagCtrl->UpdateItemTags();
    int diff = this->m_tagCtrl->linkedText.size() - this->m_tagCtrl->taggedText.size();
    this->m_contents->tagTextLength = std::max(0, diff);
    if (this->m_tagCtrl->previousTagCount == 0) {
      delete this->m_tagCtrl;
      this->m_tagCtrl = nullptr;
    }
  }
}

namespace {
// INLINED
inline void SetButtonText(UIBmpTextButton* button, std::string value) {
  button->text = value;
  button->Invalidate();
}
}

// OFFSET: 0x007FFB90
// FUNCTION: fn_10005
void UIRodexComposeWnd::OnCreate(int, int) {
  this->AddBaseButton();
  this->AddCloseButton("", 0);

  this->m_recipientEdit = new UIEditCtrl_Custom();
  this->m_recipientEdit->SetSize(150, 18);
  this->m_recipientEdit->Move(8, 26);
  this->m_recipientEdit->maximum = 50;
  this->m_recipientEdit->Background(0xFF, 0xFF, 0xFF);
  this->m_recipientEdit->flat = 0;
  this->m_recipientEdit->Border(0xA6, 0xA6, 0xA6);
  this->m_recipientEdit->TextColor(0x31, 0x31, 0x31, 0xFFFFFFFF);
  this->m_recipientEdit->labelOffsetX = 1;
  this->m_recipientEdit->labelOffsetY = 1;
  this->AddChild(this->m_recipientEdit);

  this->m_confirmedRecipientEdit = new UIEditCtrl_Custom();
  this->m_confirmedRecipientEdit->SetSize(150, 18);
  this->m_confirmedRecipientEdit->Move(8, 26);
  this->m_confirmedRecipientEdit->maximum = 50;
  this->m_confirmedRecipientEdit->Background(0x110, 0x110, 0x110);
  this->m_confirmedRecipientEdit->flat = 0;
  this->m_confirmedRecipientEdit->Border(0xA6, 0xA6, 0xA6);
  this->m_confirmedRecipientEdit->TextColor(0x0F, 0x33, 0x95, 0xFFFFFFFF);
  this->m_confirmedRecipientEdit->labelBold = 1;
  this->m_confirmedRecipientEdit->labelOffsetX = 1;
  this->m_confirmedRecipientEdit->labelOffsetY = 1;
  UIEditCtrl_Custom* recipientEdit = this->m_confirmedRecipientEdit;
  recipientEdit->disabled = 1;
  recipientEdit->Invalidate();
  this->m_confirmedRecipientEdit->Show(WINDOW_HIDDEN);
  this->AddChild(this->m_confirmedRecipientEdit);

  this->m_confirmRecipientButton = new UIBmpTextButton();
  this->m_confirmRecipientButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_confirm_id_empty_out.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_confirmRecipientButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_confirm_id_empty_over.bmp", BUTTON_STATE_HOVER, 0);
  this->m_confirmRecipientButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_confirm_id_empty_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_confirmRecipientButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_confirm_id_empty_press.bmp", BUTTON_STATE_DISABLED, 0);
  this->m_confirmRecipientButton->SetSize(this->m_confirmRecipientButton->BitmapWidth(), this->m_confirmRecipientButton->BitmapHeight());
  {
    const int textWidth = this->TextWidth(LookupMessage(MSI_RODEX_BUTTON_CONFIRM_ID), 0, 0, 12, 0, 0);
    const int textX = static_cast<int>(
      static_cast<float>(this->m_confirmRecipientButton->geometry.width - textWidth) *
      g_depthAverageHalf
    );
    const int textY = static_cast<int>(
      static_cast<float>(
        this->m_confirmRecipientButton->geometry.height - this->TextHeight(LookupMessage(MSI_RODEX_BUTTON_CONFIRM_ID), 0, 0, 12, 0, 0)
      ) *
      g_depthAverageHalf
    );
    this->m_confirmRecipientButton->AddTextStyle(BUTTON_STATE_NORMAL, 12, 0x313131, 0, 0, textX, textY);
    this->m_confirmRecipientButton->AddTextStyle(BUTTON_STATE_HOVER, 12, 0x313131, 0, 0, textX, textY);
    this->m_confirmRecipientButton->AddTextStyle(BUTTON_STATE_PRESSED, 12, 0x313131, 0, 1, textX, textY);
    this->m_confirmRecipientButton->AddTextStyle(BUTTON_STATE_DISABLED, 12, 0xC2C2C2, 0, 0, textX, textY);
  }
  SetButtonText(this->m_confirmRecipientButton, LookupMessage(MSI_RODEX_BUTTON_CONFIRM_ID));
  this->m_confirmRecipientButton->Move(162, 26);
  this->m_confirmRecipientButton->SetId(ID_CHECK);
  this->AddChild(this->m_confirmRecipientButton);

  this->m_recipientLevelText = new UIStaticText();
  this->m_recipientLevelText->SetSize(256, 16);
  this->m_recipientLevelText->Move(172, 25);
  this->m_recipientLevelText->SetColor(0xC6, 0x28, 0x28);
  this->m_recipientLevelText->SetFont(0, 11, 0, 0);
  this->m_recipientLevelText->Show(WINDOW_HIDDEN);
  this->AddChild(this->m_recipientLevelText);

  this->m_recipientJobText = new UIStaticText();
  this->m_recipientJobText->SetSize(256, 16);
  this->m_recipientJobText->Move(172, 37);
  this->m_recipientJobText->SetColor(0xC6, 0x28, 0x28);
  this->m_recipientJobText->SetFont(0, 11, 0, 0);
  this->m_recipientJobText->Show(WINDOW_HIDDEN);
  this->AddChild(this->m_recipientJobText);

  this->m_recipientIdText = new UIStaticText();
  this->m_recipientIdText->SetSize(253, 16);
  this->m_recipientIdText->Move(172, 49);
  this->m_recipientIdText->SetColor(0xC6, 0x28, 0x28);
  this->m_recipientIdText->SetFont(0, 11, 0, 0);
  this->m_recipientIdText->Show(WINDOW_HIDDEN);
  this->AddChild(this->m_recipientIdText);

  this->m_titleEdit = new UIEditCtrl_Custom();
  this->m_titleEdit->SetSize(155, 14);
  this->m_titleEdit->Move(6, 50);
  this->m_titleEdit->maximum = 50;
  this->m_titleEdit->SetText("TITLE");
  this->AddChild(this->m_titleEdit);

  this->m_contents = new UIRodexEditCtrl3();
  this->m_contents->SetSize(267, 192);
  this->m_contents->invalidatesParent = 1;
  this->m_contents->Move(15, 81);
  this->m_contents->maximum = 1000;
  const bool selected = g_skinInfo.Selected();
  const SkinPaletteCell cell = {1, 2};
  const std::uint32_t color = g_skinInfo.PaletteColor(cell, selected);
  this->m_contents->Background(GetRValue(color), GetGValue(color), GetBValue(color));
  this->m_contents->TextColor(0x31, 0x31, 0x31, 0xFFFFFFFF);
  this->AddChild(this->m_contents);
  g_windowMgr.SetFocus(this->m_contents);
  this->m_contents->SetId(ID_RODEX_COMPOSE_EDIT);

  this->m_zeny = new UIEditCtrl_Currency();
  this->m_zeny->SetSize(84, 14);
  this->m_zeny->invalidatesParent = 0;
  this->m_zeny->Move(45, 348);
  this->m_zeny->maximum = 13;
  this->m_zeny->SetText("0");
  this->AddChild(this->m_zeny);

  this->m_sendButton = new UIBasicButton();
  this->m_sendButton->Configure(0x46, LookupMessage(MSI_RODEX_BUTTON_SEND));
  this->m_sendButton->Move(226, 376);
  this->m_sendButton->SetId(ID_SEND);
  this->AddChild(this->m_sendButton);
}
