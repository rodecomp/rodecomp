#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "Render/Text/FontCache.h"
#include "UI/Window/UIEnums.h"
#include "Render/Text/TextContext.h"
#include "UI/Rodex/UIRodexContentsWnd.h"
#include "Client/Mode/CMode.h"

#include "Client/Input/InputCharset.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Rodex/RodexMailStore.h"
#include "Contents/Skin/SkinMgr.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Network/Packets/NoticeEnums.h"
#include "Contents/Tables/MessageTable.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "UI/Rodex/UIRodexInboxWnd.h"
#include "UI/Shop/ItemDrawing.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/GroupedInteger.h"

#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include "UI/Rodex/UIRodexInboxWnd.h"
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <map>

// OFFSET: 0x004763F0
// FUNCTION: fn_48958
// GLOBAL: gl_25979
static const std::string g_rodexNaviLinkBegin = "<NAVIL>";
// OFFSET: 0x00476390
// FUNCTION: fn_48959
// GLOBAL: gl_25980
static const std::string g_rodexNaviLinkEnd = "</NAVIL>";

namespace {
#pragma pack(push, 1)
struct RodexMailAttachmentRequestPacket {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int64_t mailId;
  /* 000A */ std::uint8_t mailType;
};

struct RodexMailReportPacket {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int32_t mailId;
};
#pragma pack(pop)
}

// OFFSET: 0x00801CC0
// FUNCTION: fn_10014
void UIRodexContentsWnd::SetContentsText(const char* text) {
  this->m_contents->SetText(text);
}

// OFFSET: 0x00801CE0
// FUNCTION: fn_10015
UIRodexContentsWnd::UIRodexContentsWnd()
    : UIFrameWnd(0), m_contents(nullptr), m_zeny(0), m_itemButton(nullptr), m_zenyButton(nullptr), m_confirmButton(nullptr),
      m_replyButton(nullptr) {
  this->m_items.clear();
  this->m_itemIndex = 0;
  this->m_hasLineBreak = false;
}

// OFFSET: 0x00801E30
// FUNCTION: fn_49353
// OFFSET: 0x00801ED0
// FUNCTION: fn_10016
UIRodexContentsWnd::~UIRodexContentsWnd() {
}

// OFFSET: 0x00801F80
// FUNCTION: fn_10017
ITEM_INFO UIRodexContentsWnd::GetItemAtPoint(int x, int y) {
  if (x < 30 || x > 190 || y < 309 || y > 333) {
    return ITEM_INFO(0);
  }

  this->m_itemIndex = 0;
  for (auto item = this->m_items.begin(); item != this->m_items.end(); ++item) {
    const int left = 30 + this->m_itemIndex * 34;
    if (x > left && x < left + 24) {
      return *item;
    }
    ++this->m_itemIndex;
  }
  return ITEM_INFO(0);
}

// OFFSET: 0x00802050
// FUNCTION: fn_10018
void UIRodexContentsWnd::DisableItemButton() {
  this->m_itemButton->Enable(0);
  this->Invalidate();
}

// OFFSET: 0x00802070
// FUNCTION: fn_10019
void UIRodexContentsWnd::DisableZenyButton() {
  this->m_zenyButton->Enable(0);
  this->m_zeny = 0;
  this->Invalidate();
}

// OFFSET: 0x008037C0
// FUNCTION: fn_46600
void UIRodexContentsWnd::CreateReportButton() {
  UIBasicButton* report = new UIBasicButton();
  report->Configure(70, LookupMessage(MSI_RODEX_TAB_RETURN));
  report->Move(224, 29);
  report->SetId(ID_REPORT_RODEX);
  report->SetDisabled(0);
  report->Invalidate();
  this->AddChild(report);
}

// OFFSET: 0x008020B0
// FUNCTION: fn_10020
void UIRodexContentsWnd::OnCreate(int, int) {
  this->AddBaseButton();
  this->AddCloseButton("", 0);

  CRodexSystemMgr* store = g_rodexMailStore;
  switch (store->inboxType) {
  case MAIL_INBOX_NORMAL: {
    RodexMailMap& mails = store->m_normalMails;
    const std::int64_t mailId = store->currentMailId;
    RodexMailMap::iterator mail = mails.find(mailId);
    if (mail != mails.end()) {
      this->SetMailContents(mail->second.sender, mail->second.title, mail->second.body, mail->second.hasItem, mail->second.zeny,
                            mail->second.type);

      if ((mail->second.type & MAIL_TYPE_NPC) == 0 && mail->second.isKnownSender == 0) {
        this->CreateReportButton();
      }
    }
    break;
  }
  case MAIL_INBOX_ACCOUNT: {
    RodexMailMap& mails = store->m_accountMails;
    const std::int64_t mailId = store->currentMailId;
    RodexMailMap::iterator mail = mails.find(mailId);
    if (mail != mails.end()) {
      this->SetMailContents(mail->second.sender, mail->second.title, mail->second.body, mail->second.hasItem, mail->second.zeny,
                            mail->second.type);
    }
    break;
  }
  case MAIL_INBOX_RETURNED: {
    RodexMailMap& mails = store->m_returnedMails;
    const std::int64_t mailId = store->currentMailId;
    RodexMailMap::iterator mail = mails.find(mailId);
    if (mail != mails.end()) {
      this->SetMailContents(mail->second.sender, mail->second.title, mail->second.body, mail->second.hasItem, mail->second.zeny,
                            mail->second.type);
    }
    break;
  }
  }

  this->m_confirmButton = new UIBasicButton();
  this->m_confirmButton->Configure(50, LookupMessage(MSI_RODEX_BUTTON_DELETE));
  this->m_confirmButton->Move(6, 376);
  this->m_confirmButton->SetId(ID_DELETE);
  this->AddChild(this->m_confirmButton);
}

// OFFSET: 0x008023F0
// FUNCTION: fn_10021
void UIRodexContentsWnd::Paint() {
  this->ClearSurface(0xFF00FF);

  this->DrawBitmap(
    0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\bg_rodex_read.bmp"))), false
  );
  this->DrawTitleBar(true, LookupMessage(MSI_RODEX_WND), 0);
  this->DrawTextAt(8, 29, this->m_title.c_str(), 0, 0, 12, 0x95330F, 1, 0);
  this->DrawTextAt(9, 52, this->m_sender.c_str(), 0, 0, 12, 0x313131, 0, 0);

  this->DrawBitmap(
    19, 342, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\icon_zeny.bmp"))), true
  );

  if (this->m_zeny > 0) {
    char amount[260];
    std::memset(amount, 0, sizeof(amount));
    FormatGroupedInteger(this->m_zeny, amount, sizeof(amount));
    this->DrawTextAt(50, 350, FormatOwnedString("%s Zeny", amount).c_str(), 0, 0, 11, 0x737373, 1, 0);
  }

  for (int x = 26; x < 196; x += 34) {
    this->DrawBitmap(
      x, 319, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\shadow_item_off.bmp"))), true
    );
  }

  int index = 0;
  for (auto item = this->m_items.begin(); item != this->m_items.end(); ++item) {
    const int x = index * 34 + 30;
    this->DrawBitmap(
      x - 4, 319, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\shadow_item_on.bmp"))), true
    );
    this->DrawItemAndQuantity(x, 309, *item, 0, 0);
    if (0 < item->grade) {
      this->DrawBitmap(
        x, 321,
        static_cast<CBitmapRes*>(
          ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\grade_icon%d.bmp", item->grade).c_str()))
        ),
        true
      );
    }
    ++index;
  }
}

// OFFSET: 0x008026E0
// FUNCTION: fn_10022
void UIRodexContentsWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    UIFrameWnd::OnLBtnDown(x, y);
  }
}

// OFFSET: 0x00802700
// FUNCTION: fn_10023
void UIRodexContentsWnd::OnMouseHover(int x, int y) {
  ITEM_INFO item = this->GetItemAtPoint(x, y);
  if (std::atoi(item.itemId.c_str()) != 0) {
    int tooltipY = 290;
    int tooltipX = this->m_itemIndex * 34 + 30;
    this->ToScreen(tooltipX, tooltipY);
    if (item.identified == 1 && item.optionCount != 0) {
      CMode* gameMode = g_modeMgr.currentMode;
      std::uint32_t color = g_session.GetItemNameColor(item);
      gameMode->ShowTooltip(FormatOwnedString(LookupMessage(MSI_EA6), item.DisplayName(0).c_str(), item.optionCount).c_str(), tooltipX, tooltipY,
                    color, 0, 1);
    } else {
      CMode* gameMode = g_modeMgr.currentMode;
      std::uint32_t color = g_session.GetItemNameColor(item);
      gameMode->ShowTooltip(item.DisplayName(0).c_str(), tooltipX, tooltipY, color, 0, 1);
    }
  }
}

// OFFSET: 0x00802910
// FUNCTION: fn_10024
void UIRodexContentsWnd::OnRBtnDown(int x, int y) {
  ITEM_INFO item = this->GetItemAtPoint(x, y);
  if (std::atoi(item.itemId.c_str()) != 0) {
    g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND)->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
  }
}

// OFFSET: 0x008029E0
// FUNCTION: fn_10025
int UIRodexContentsWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_COMMAND:
    switch (argument1) {
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_RODEXCONTENTSWND);
      g_rodexMailStore->currentMailId = 0;
      if (g_windowMgr.rodexInboxWnd) {
        static_cast<UIWindow*>(g_windowMgr.rodexInboxWnd)->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
      }
      break;
    case ID_BUTTON1:
      if (this->m_items.size() != 0) {
        if (g_modeMgr.GetGameMode() && g_modeMgr.GetGameMode()->IsMenuWindowOpen() == 1) {
          break;
        }
        RodexMailAttachmentRequestPacket packet;
        packet.packetType = ID_CZ_REQ_ITEM_FROM_RODEX;
        packet.mailId = g_rodexMailStore->currentMailId;
        packet.mailType = g_rodexMailStore->inboxType;
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
        UIBitmapButton* button = this->m_itemButton;
        button->SetDisabled(1);
        button->Invalidate();
        this->Invalidate();
      }
      break;
    case ID_BUTTON2:
      if (this->m_zeny > 0) {
        if (g_modeMgr.GetGameMode() && g_modeMgr.GetGameMode()->IsMenuWindowOpen() == 1) {
          break;
        }
        RodexMailAttachmentRequestPacket packet;
        packet.packetType = ID_CZ_REQ_ZENY_FROM_RODEX;
        packet.mailId = g_rodexMailStore->currentMailId;
        packet.mailType = g_rodexMailStore->inboxType;
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
        UIBitmapButton* button = this->m_zenyButton;
        button->SetDisabled(1);
        button->Invalidate();
        this->Invalidate();
      }
      break;
    case ID_DELETE: {
      if (g_rodexMailStore->inboxType == MAIL_INBOX_NORMAL) {
        const std::int64_t mailId = g_rodexMailStore->currentMailId;
        RodexMailMap::iterator mail = g_rodexMailStore->m_normalMails.find(mailId);
        if (mail != g_rodexMailStore->m_normalMails.end()) {
          if ((mail->second.type & (MAIL_TYPE_ZENY | MAIL_TYPE_ITEM)) == 0) {
            if (g_windowMgr.Confirm(LookupMessage(MSI_DO_YOU_REALLY_WANT_DELETE), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) == ID_YES) {
              g_modeMgr.GetGameMode()->SendMsg(MM_DELETE_MAIL, static_cast<int>(g_rodexMailStore->currentMailId), g_rodexMailStore->inboxType, 0, 0);
              if (g_windowMgr.rodexContentsWnd != 0) {
                g_windowMgr.CloseWindow(WID_RODEXCONTENTSWND);
              }
            }
          } else {
            g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_DELETE_MAIL)), 0x64FFFF, 0, 0, 0);
          }
        }
      } else if (g_rodexMailStore->inboxType == MAIL_INBOX_ACCOUNT) {
        const std::int64_t mailId = g_rodexMailStore->currentMailId;
        RodexMailMap::iterator mail = g_rodexMailStore->m_accountMails.find(mailId);
        if (mail != g_rodexMailStore->m_accountMails.end()) {
          if ((mail->second.type & (MAIL_TYPE_ZENY | MAIL_TYPE_ITEM)) == 0) {
            if (g_windowMgr.Confirm(LookupMessage(MSI_DO_YOU_REALLY_WANT_DELETE), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) == ID_YES) {
              g_modeMgr.GetGameMode()->SendMsg(MM_DELETE_MAIL, static_cast<int>(g_rodexMailStore->currentMailId), g_rodexMailStore->inboxType, 0, 0);
              if (g_windowMgr.rodexContentsWnd != 0) {
                g_windowMgr.CloseWindow(WID_RODEXCONTENTSWND);
              }
            }
          } else {
            g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_DELETE_MAIL)), 0x64FFFF, 0, 0, 0);
          }
        }
      } else {
        const std::int64_t mailId = g_rodexMailStore->currentMailId;
        RodexMailMap::iterator mail = g_rodexMailStore->m_returnedMails.find(mailId);
        if (mail != g_rodexMailStore->m_returnedMails.end()) {
          if ((mail->second.type & (MAIL_TYPE_ZENY | MAIL_TYPE_ITEM)) == 0) {
            if (g_windowMgr.Confirm(LookupMessage(MSI_DO_YOU_REALLY_WANT_DELETE), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) == ID_YES) {
              g_modeMgr.GetGameMode()->SendMsg(MM_DELETE_MAIL, static_cast<int>(g_rodexMailStore->currentMailId), g_rodexMailStore->inboxType, 0, 0);
              if (g_windowMgr.rodexContentsWnd != 0) {
                g_windowMgr.CloseWindow(WID_RODEXCONTENTSWND);
              }
            }
          } else {
            g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_DELETE_MAIL)), 0x64FFFF, 0, 0, 0);
          }
        }
      }
      break;
    }
    case ID_SEND_MAIL:
      if (this->m_hasLineBreak != 1) {
        g_modeMgr.GetGameMode()->SendMsg(MM_OPEN_WRITE_RODEX, reinterpret_cast<int>(this->m_title.c_str()), 0, 0, 0);
      }
      break;
    case ID_REPORT_RODEX: {
      RodexMailReportPacket packet;
      packet.packetType = ID_CZ_RODEX_RETURN;
      packet.mailId = static_cast<std::int32_t>(g_rodexMailStore->currentMailId);
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      break;
    }
    }
    break;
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
  case UM_SET_DISABLE:
    if (this->m_hasLineBreak && this->m_replyButton) {
      UIBasicButton* button = this->m_replyButton;
      button->SetDisabled(1);
      button->Invalidate();
    }
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

// OFFSET: 0x008030A0
// FUNCTION: fn_10026
void UIRodexContentsWnd::SetMailContents(
  std::string title, std::string sender, std::string body, unsigned char hasItem, std::int64_t zeny, unsigned char flags
) {
  this->m_title = title;
  this->m_sender = sender;
  std::string text = body;

  std::pair<bool, std::string> lineBreak = GetNavigationLinkParser()->RemoveLineBreakTag(this->m_sender);
  this->m_hasLineBreak = lineBreak.first;
  this->m_sender = lineBreak.second;

  this->m_title = GetNavigationLinkParser()->ExpandMessages(this->m_title);
  this->m_sender = GetNavigationLinkParser()->ExpandMessages(this->m_sender);
  text = GetNavigationLinkParser()->ExpandMessages(text);

  this->m_contents = new UIRodexEditCtrl3();
  this->m_contents->SetSize(267, 192);
  this->m_contents->invalidatesParent = 1;
  this->m_contents->Move(15, 81);
  this->m_contents->maximum = 1000;
  const std::uint32_t color = g_skinInfo.PaletteColor(SkinPaletteCell{1, 2}, g_skinInfo.Selected());
  this->m_contents->Background(GetRValue(color), GetGValue(color), GetBValue(color));
  this->m_contents->TextColor(0x31, 0x31, 0x31, 0xFFFFFFFF);
  UIRodexEditCtrl3* contents = this->m_contents;
  contents->disabled = 1;
  contents->Invalidate();
  this->m_contents->multiline = 1;
  this->m_contents->SetId(ID_RODEX_READ_CONTENTS);

  if (text.find(g_rodexNaviLinkBegin) == std::string::npos && text.find(g_rodexNaviLinkEnd) == std::string::npos) {
    this->m_contents->SetText(text.c_str());
  } else {
    this->m_contents->SendMsg(nullptr, UM_INSERT_ITEM_LINK, reinterpret_cast<std::intptr_t>(text.c_str()), 0, 0, 0);
  }

  this->m_contents->SetTagColor(0xD630A9);
  this->AddChild(this->m_contents);

  if (hasItem > 0) {
    this->m_itemButton = new UIBitmapButton();
    this->m_itemButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_receive_out.bmp", BUTTON_STATE_NORMAL, 0);
    this->m_itemButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_receive_over.bmp", BUTTON_STATE_HOVER, 0);
    this->m_itemButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_receive_press.bmp", BUTTON_STATE_PRESSED, 0);
    this->m_itemButton->SetSize(this->m_itemButton->BitmapWidth(), this->m_itemButton->BitmapHeight());
    this->m_itemButton->Move(252, 312);
    this->m_itemButton->SetId(ID_BUTTON1);
    this->AddChild(this->m_itemButton);
  }

  if (zeny > 0) {
    this->m_zeny = zeny;
    this->m_zenyButton = new UIBitmapButton();
    this->m_zenyButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_receive_out.bmp", BUTTON_STATE_NORMAL, 0);
    this->m_zenyButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_receive_over.bmp", BUTTON_STATE_HOVER, 0);
    this->m_zenyButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_receive_press.bmp", BUTTON_STATE_PRESSED, 0);
    this->m_zenyButton->SetSize(this->m_zenyButton->BitmapWidth(), this->m_zenyButton->BitmapHeight());
    this->m_zenyButton->Move(252, 345);
    this->m_zenyButton->SetId(ID_BUTTON2);
    this->AddChild(this->m_zenyButton);
  }

  if (g_rodexMailStore->inboxType == MAIL_INBOX_NORMAL && (flags & MAIL_TYPE_NPC) == 0) {
    this->m_replyButton = new UIBasicButton();
    this->m_replyButton->Configure(70, LookupMessage(MSI_RODEX_BUTTON_ANSWER));
    this->m_replyButton->Move(224, 376);
    this->m_replyButton->SetId(ID_SEND_MAIL);
    UIBasicButton* button = this->m_replyButton;
    button->SetDisabled(0);
    button->Invalidate();
    this->AddChild(this->m_replyButton);
  }

  if (this->m_hasLineBreak == 1) {
    this->SendMsg(nullptr, UM_SET_DISABLE, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00803760
// FUNCTION: fn_10027
void UIRodexContentsWnd::SetItemButtonDisabled(unsigned char disabled) {
  UIBitmapButton* button = this->m_itemButton;
  button->SetDisabled(disabled);
  button->Invalidate();
  this->Invalidate();
}

// OFFSET: 0x00803790
// FUNCTION: fn_10028
void UIRodexContentsWnd::SetZenyButtonDisabled(unsigned char disabled) {
  UIBitmapButton* button = this->m_zenyButton;
  button->SetDisabled(disabled);
  button->Invalidate();
  this->Invalidate();
}

// OFFSET: 0x008054D0
// FUNCTION: fn_10043
bool UIRodexInboxWnd::RequestMailAction(int type, std::int64_t mailId) {
  RodexMailMap* mails = RodexMailsOfType(type);
  if (mails == nullptr) {
    return false;
  }

  RodexMailMap::iterator mail = mails->find(mailId);
  if (mail == mails->end() || (mail->second.type & (MAIL_TYPE_ZENY | MAIL_TYPE_ITEM)) != 0) {
    return false;
  }

  g_modeMgr.GetGameMode()->SendMsg(MM_DELETE_MAIL, static_cast<int>(mailId), type, 0, 0);
  if (g_windowMgr.rodexContentsWnd != 0) {
    g_windowMgr.CloseWindow(WID_RODEXCONTENTSWND);
  }
  return true;
}

