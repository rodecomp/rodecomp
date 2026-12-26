#include "UI/Rodex/UIRodexInboxWnd.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"

#include "Contents/Tables/MessageTable.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/PacketLengths.h"
#include "Network/Packets/NoticeEnums.h"
#include "UI/Window/UIWindowMgr.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIBmpRadioBtn.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/UIRadioBtn.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Edit/UIEditCtrl.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <cstring>
#include <list>

namespace {
#pragma pack(push, 1)
struct PACKET_CZ_OPEN_RODEXBOX {
  std::int16_t packetType;
  std::int64_t lastNormalMailId;
  std::int64_t lastReturnedMailId;
  std::int64_t lastAccountMailId;
};

struct PACKET_CZ_REQ_REFRESH_RODEX {
  std::int16_t packetType;
  std::int64_t lastNormalMailId;
  std::int64_t lastReturnedMailId;
  std::int64_t lastAccountMailId;
};

struct RodexMailRequestPacket {
  std::int16_t id;
  std::int64_t mailId;
  std::uint8_t type;
};

struct PACKET_CZ_RODEX_RETURN {
  std::int16_t packetType;
  std::uint32_t mailId;
};
#pragma pack(pop)
}

// OFFSET: 0x00804D50
// FUNCTION: fn_10038
UIRodexInboxWnd::UIRodexInboxWnd()
    : UIItemWnd(), mailTab(0), accountTab(0), returnTab(0), refreshButton(nullptr), writeButton(nullptr),
      receiveButton(nullptr), deleteButton(nullptr), previousPageButton(nullptr), nextPageButton(nullptr), page(0), pageCount(0),
      expired(0), searchEdit(nullptr), searchButton(0), searchTab(0), searchActive(0), searchResults(), normalMails(), accountMails(), returnedMails() {
  SecureZeroMemory(this->senderButtons, sizeof(this->senderButtons));
  SecureZeroMemory(this->subjectButtons, sizeof(this->subjectButtons));
  SecureZeroMemory(this->checks, sizeof(this->checks));
  SecureZeroMemory(this->returnButtons, sizeof(this->returnButtons));
  g_rodexMailStore->isPageComplete = false;
  PACKET_CZ_OPEN_RODEXBOX packet;
  packet.packetType = ID_CZ_OPEN_ALL_RODEX;
  packet.lastNormalMailId = 0;
  if (g_rodexMailStore->m_normalMails.size() > 0) {
    packet.lastNormalMailId = g_rodexMailStore->m_normalMails.rbegin()->first;
  }
  packet.lastReturnedMailId = 0;
  if (g_rodexMailStore->m_returnedMails.size() > 0) {
    packet.lastReturnedMailId = g_rodexMailStore->m_returnedMails.rbegin()->first;
  }
  packet.lastAccountMailId = 0;
  if (g_rodexMailStore->m_accountMails.size() > 0) {
    packet.lastAccountMailId = g_rodexMailStore->m_accountMails.rbegin()->first;
  }
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
}

// OFFSET: 0x00807640
// FUNCTION: fn_10049
void UIRodexInboxWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    UIFrameWnd::OnLBtnDown(x, y);
  }
}

// OFFSET: 0x00807660
// FUNCTION: fn_10050
void UIRodexInboxWnd::OnMouseHover(int, int) {}

// OFFSET: 0x00807670
// FUNCTION: fn_10051
void UIRodexInboxWnd::OnProcess() {}

// OFFSET: 0x00807680
// FUNCTION: fn_10052
void UIRodexInboxWnd::OnRBtnDown(int, int) {}

// OFFSET: 0x00805750
// FUNCTION: fn_10045
void UIRodexInboxWnd::DrawMailIcons(int row, int attachmentType, unsigned char read, unsigned char returned) {
  const int y = row * 44;
  const char* status = returned == 1
    ? "유저인터페이스\\basic_interface\\rodexsystem\\renewal\\icon_status_mail_returned.bmp"
    : read != 0
      ? "유저인터페이스\\basic_interface\\rodexsystem\\renewal\\icon_status_mail_read.bmp"
      : "유저인터페이스\\basic_interface\\rodexsystem\\renewal\\icon_status_mail_received.bmp";
  CBitmapRes* statusIcon = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(status)));
  this->DrawBitmap(36, y + 124, statusIcon, true);

  const unsigned char attachments = static_cast<unsigned char>(attachmentType);
  if ((attachments & (MAIL_TYPE_ZENY | MAIL_TYPE_ITEM)) == (MAIL_TYPE_ZENY | MAIL_TYPE_ITEM)) {
    this->DrawBitmap(
      216, y + 139,
      static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\shadow_item_on.bmp"))), true
    );
    this->DrawBitmap(
      219, y + 127,
      static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\icon_zeny_n_item.bmp"))), true
    );
  } else if ((attachments & MAIL_TYPE_ZENY) != 0) {
    this->DrawBitmap(
      216, y + 139,
      static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\shadow_item_on.bmp"))), true
    );
    this->DrawBitmap(
      219, y + 127, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\icon_zeny.bmp"))),
      true
    );
  } else if ((attachments & MAIL_TYPE_ITEM) != 0) {
    this->DrawBitmap(
      216, y + 139,
      static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\shadow_item_on.bmp"))), true
    );
    this->DrawBitmap(
      219, y + 127, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\icon_item.bmp"))),
      true
    );
  }
}

// OFFSET: 0x008058B0
// FUNCTION: fn_10046
bool UIRodexInboxWnd::NeedsFrameRefresh() {
  return true;
}

// OFFSET: 0x008058C0
// FUNCTION: fn_10047
void UIRodexInboxWnd::OnCreate(int width, int height) {
  g_rodexMailStore->PurgeFlagged();
  this->AddBaseButton();
  this->AddCloseButton("", 0);

  this->returnTab = new UIBmpRadioBtn();
  this->returnTab->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_listtab_empty_out.bmp", BUTTON_STATE_NORMAL);
  this->returnTab->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_listtab_empty_over.bmp", BUTTON_STATE_HOVER);
  this->returnTab->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_listtab_empty_press.bmp", BUTTON_STATE_PRESSED);
  this->returnTab->SetLabel(LookupMessage(MSI_RODEX_TAB_RETURN));
  {
    const int textX = static_cast<int>(
      static_cast<float>(this->returnTab->geometry.width - this->TextWidth(LookupMessage(MSI_RODEX_TAB_RETURN), 0, 0, 12, 0, 0)) * g_depthAverageHalf
    );
    const int textY = static_cast<int>(
      static_cast<float>(this->returnTab->geometry.height - this->TextHeight(LookupMessage(MSI_RODEX_TAB_RETURN), 0, 0, 12, 0, 0) - 3) * g_depthAverageHalf
    );
    this->returnTab->AddText(0, 12, 0xCCB5AD, true, false, textX, textY);
    this->returnTab->AddText(1, 12, 0x9C3E1F, true, false, textX, textY);
    this->returnTab->AddText(2, 12, 0x9C3E1F, true, false, textX, textY);
  }
  this->returnTab->Move(207, 70);
  this->AddChild(this->returnTab);
  this->returnTab->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);

  this->accountTab = new UIBmpRadioBtn();
  this->accountTab->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_listtab_empty_out.bmp", BUTTON_STATE_NORMAL);
  this->accountTab->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_listtab_empty_over.bmp", BUTTON_STATE_HOVER);
  this->accountTab->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_listtab_empty_press.bmp", BUTTON_STATE_PRESSED);
  this->accountTab->SetLabel(LookupMessage(MSI_RODEX_TAB_ADMIN));
  {
    const int textX = static_cast<int>(
      static_cast<float>(this->accountTab->geometry.width - this->TextWidth(LookupMessage(MSI_RODEX_TAB_ADMIN), 0, 0, 12, 0, 0)) * g_depthAverageHalf
    );
    const int textY = static_cast<int>(
      static_cast<float>(this->accountTab->geometry.height - this->TextHeight(LookupMessage(MSI_RODEX_TAB_ADMIN), 0, 0, 12, 0, 0) - 3) * g_depthAverageHalf
    );
    this->accountTab->AddText(0, 12, 0xCCB5AD, true, false, textX, textY);
    this->accountTab->AddText(1, 12, 0x9C3E1F, true, false, textX, textY);
    this->accountTab->AddText(2, 12, 0x9C3E1F, true, false, textX, textY);
  }
  this->accountTab->Move(19, 70);
  this->AddChild(this->accountTab);
  this->accountTab->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);

  this->mailTab = new UIBmpRadioBtn();
  this->mailTab->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_listtab_empty_out.bmp", BUTTON_STATE_NORMAL);
  this->mailTab->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_listtab_empty_over.bmp", BUTTON_STATE_HOVER);
  this->mailTab->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_listtab_empty_press.bmp", BUTTON_STATE_PRESSED);
  this->mailTab->SetLabel(LookupMessage(MSI_RODEX_TAB_DEFAULT));
  {
    const int textX = static_cast<int>(
      static_cast<float>(this->mailTab->geometry.width - this->TextWidth(LookupMessage(MSI_RODEX_TAB_DEFAULT), 0, 0, 12, 0, 0)) * g_depthAverageHalf
    );
    const int textY = static_cast<int>(
      static_cast<float>(this->mailTab->geometry.height - this->TextHeight(LookupMessage(MSI_RODEX_TAB_DEFAULT), 0, 0, 12, 0, 0) - 3) * g_depthAverageHalf
    );
    this->mailTab->AddText(0, 12, 0xCCB5AD, true, false, textX, textY);
    this->mailTab->AddText(1, 12, 0x9C3E1F, true, false, textX, textY);
    this->mailTab->AddText(2, 12, 0x9C3E1F, true, false, textX, textY);
  }
  this->mailTab->Move(113, 70);
  this->AddChild(this->mailTab);
  this->mailTab->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);

  switch (g_rodexMailStore->inboxType) {
  case MAIL_INBOX_NORMAL:
    this->mailTab->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
    break;
  case MAIL_INBOX_ACCOUNT:
    this->accountTab->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
    break;
  case MAIL_INBOX_RETURNED:
    this->returnTab->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
    break;
  }

  this->refreshButton = new UIBitmapButton();
  this->refreshButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_refresh_out.bmp", BUTTON_STATE_NORMAL, 0);
  this->refreshButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_refresh_over.bmp", BUTTON_STATE_HOVER, 0);
  this->refreshButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_refresh_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->refreshButton->SetTooltip(LookupMessage(MSI_RODEX_REFRESH));
  this->refreshButton->SetSize(this->refreshButton->BitmapWidth(), this->refreshButton->BitmapHeight());
  this->refreshButton->Move(239, 20);
  this->refreshButton->SetId(ID_REFRESH);
  this->AddChild(this->refreshButton);

  this->writeButton = new UIBitmapButton();
  this->writeButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_write_out.bmp", BUTTON_STATE_NORMAL, 0);
  this->writeButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_write_over.bmp", BUTTON_STATE_HOVER, 0);
  this->writeButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_write_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->writeButton->SetTooltip(LookupMessage(MSI_MAIL_WRITE));
  this->writeButton->SetSize(this->writeButton->BitmapWidth(), this->writeButton->BitmapHeight());
  this->writeButton->Move(268, 18);
  this->writeButton->SetId(ID_SEND_MAIL);
  this->AddChild(this->writeButton);

  for (int row = 0; row < 6; ++row) {
    this->checks[row] = new UICheckBox();
    this->checks[row]->SetSize(14, 14);
    this->checks[row]->SetBitmaps(
      "유저인터페이스\\basic_interface\\rodexsystem\\renewal\\checkbox_on.bmp", "유저인터페이스\\basic_interface\\rodexsystem\\renewal\\checkbox_off.bmp"
    );
    this->checks[row]->Move(17, row * 44 + 108);
    this->checks[row]->SetChecked(CHECKBOX_UNCHECKED);
    this->checks[row]->m_message = 0;
    this->checks[row]->Show(WINDOW_HIDDEN);
    this->AddChild(this->checks[row]);

    this->subjectButtons[row] = new UITextButton();
    this->subjectButtons[row]->Configure("", 0, 0, 12, 0, 0);
    this->subjectButtons[row]->m_hoverColor = 0x51417E;
    this->subjectButtons[row]->Move(69, row * 44 + 102);
    this->subjectButtons[row]->SetId(RODEX_BUTTON_SUBJECT);
    this->subjectButtons[row]->SetTooltip(LookupMessage(MSI_RODEX_READ));
    this->subjectButtons[row]->Enable(0);
    this->AddChild(this->subjectButtons[row]);

    this->senderButtons[row] = new UITextButton();
    this->senderButtons[row]->Configure("", 0x844A42, 0, 11, 1, 0);
    this->senderButtons[row]->m_hoverColor = 0x51417E;
    this->senderButtons[row]->Move(71, row * 44 + 118);
    this->senderButtons[row]->SetId(RODEX_BUTTON_SENDER);
    this->senderButtons[row]->SetTooltip(LookupMessage(MSI_RODEX_FOWARD));
    this->senderButtons[row]->Enable(0);
    this->AddChild(this->senderButtons[row]);

    this->returnButtons[row] = new UIBitmapButton();
    this->returnButtons[row]->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_return_out.bmp", BUTTON_STATE_NORMAL, 0);
    this->returnButtons[row]->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_return_over.bmp", BUTTON_STATE_HOVER, 0);
    this->returnButtons[row]->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_return_press.bmp", BUTTON_STATE_PRESSED, 0);
    this->returnButtons[row]->SetSize(this->returnButtons[row]->BitmapWidth(), this->returnButtons[row]->BitmapHeight());
    this->returnButtons[row]->Move(186, row * 44 + 131);
    this->returnButtons[row]->SetTooltip(LookupMessage(MSI_RODEX_RETURN));
    this->returnButtons[row]->SetId(ID_REPORT_RODEX);
    this->returnButtons[row]->Enable(0);
    this->AddChild(this->returnButtons[row]);
  }

  UIBasicButton* button = new UIBasicButton();
  this->receiveButton = button;
  button->Configure(0x46, LookupMessage(MSI_RODEX_BUTTON_DELETE_ALL));
  this->receiveButton->SetId(RODEX_BUTTON_RECEIVE_ALL);
  this->receiveButton->Move(4, 376);
  this->AddChild(this->receiveButton);

  button = new UIBasicButton();
  this->deleteButton = button;
  button->Configure(0x46, LookupMessage(MSI_RODEX_BUTTON_RECEIVE_ALL));
  this->deleteButton->Move(84, 392);
  this->deleteButton->SetId(RODEX_BUTTON_DELETE_ALL);
  this->AddChild(this->deleteButton);

  this->previousPageButton = new UIBitmapButton();
  this->previousPageButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_prev_out.bmp", BUTTON_STATE_NORMAL, 0);
  this->previousPageButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_prev_over.bmp", BUTTON_STATE_HOVER, 0);
  this->previousPageButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_prev_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->previousPageButton->SetTooltip(LookupMessage(MSI_BOOK_PREV));
  this->previousPageButton->SetSize(this->previousPageButton->BitmapWidth(), this->previousPageButton->BitmapHeight());
  this->previousPageButton->Move(246, 374);
  this->previousPageButton->SetId(ID_PREV_PAGE);
  this->AddChild(this->previousPageButton);

  this->nextPageButton = new UIBitmapButton();
  this->nextPageButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_next_out.bmp", BUTTON_STATE_NORMAL, 0);
  this->nextPageButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_next_over.bmp", BUTTON_STATE_HOVER, 0);
  this->nextPageButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_next_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->nextPageButton->SetTooltip(LookupMessage(MSI_BOOK_NEXT));
  this->nextPageButton->SetSize(this->nextPageButton->BitmapWidth(), this->nextPageButton->BitmapHeight());
  this->nextPageButton->Move(270, 374);
  this->nextPageButton->SetId(ID_NEXT_PAGE);
  this->AddChild(this->nextPageButton);

  const int searchTexts[2] = {0xC78, 0xC79};
  for (int index = 0; index < 2; ++index) {
    this->searchModeButtons[index] = new UIRadioBtn();
    this->searchModeButtons[index]->SetSize(51, 12);
    this->searchModeButtons[index]->SetBitmaps(
      "유저인터페이스\\basic_interface\\rodexsystem\\renewal\\checkbox_search_on.bmp",
      "유저인터페이스\\basic_interface\\rodexsystem\\renewal\\checkbox_search_off.bmp"
    );
    this->searchModeButtons[index]->SetText(LookupMessage(searchTexts[index]));
    this->searchModeButtons[index]->textColor = 0x654939;
    this->searchModeButtons[index]->Move(index * 51 + 22, 68);
    this->searchModeButtons[index]->value = 0x141;
    this->searchModeButtons[index]->SendMsg(this, UM_SETSTATE, 1 - index, 0, 0, 0);
    this->AddChild(this->searchModeButtons[index]);
  }

  this->searchEdit = new UIEditCtrl();
  this->searchEdit->SetSize(132, 18);
  this->searchEdit->Move(133, 65);
  this->searchEdit->maximum = 16;
  this->searchEdit->flat = 0;
  this->searchEdit->Border(0xAD, 0xAD, 0xAD);
  this->searchEdit->preserveInput = 1;
  this->AddChild(this->searchEdit);

  this->searchButton = new UIBitmapButton();
  this->searchButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_search_out.bmp", BUTTON_STATE_NORMAL, 0);
  this->searchButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_search_over.bmp", BUTTON_STATE_HOVER, 0);
  this->searchButton->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_search_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->searchButton->SetSize(this->searchButton->BitmapWidth(), this->searchButton->BitmapHeight());
  this->searchButton->Move(264, 65);
  this->searchButton->SetId(ID_SEARCH);
  this->AddChild(this->searchButton);

  this->searchTab = new UIBmpRadioBtn();
  this->searchTab->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_listtab_empty_out.bmp", BUTTON_STATE_NORMAL);
  this->searchTab->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_listtab_empty_over.bmp", BUTTON_STATE_HOVER);
  this->searchTab->SetBitmap("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\btn_listtab_empty_press.bmp", BUTTON_STATE_PRESSED);
  this->searchTab->SetLabel(LookupMessage(MSI_RODEX_TAB_SEARCH));
  {
    const int textX = static_cast<int>(
      static_cast<float>(this->searchTab->geometry.width - this->TextWidth(LookupMessage(MSI_RODEX_TAB_SEARCH), 0, 0, 12, 0, 0)) * g_depthAverageHalf
    );
    const int textY = static_cast<int>(
      static_cast<float>(this->searchTab->geometry.height - this->TextHeight(LookupMessage(MSI_RODEX_TAB_SEARCH), 0, 0, 12, 0, 0) - 3) * g_depthAverageHalf
    );
    this->searchTab->AddText(0, 12, 0xCCB5AD, true, false, textX, textY);
    this->searchTab->AddText(1, 12, 0x9C3E1F, true, false, textX, textY);
    this->searchTab->AddText(2, 12, 0x9C3E1F, true, false, textX, textY);
  }
  this->searchTab->Move(223, 86);
  this->AddChild(this->searchTab);
  this->searchTab->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);

  this->accountTab->Move(19, 86);
  this->mailTab->Move(87, 86);
  this->returnTab->Move(155, 86);
  this->refreshButton->Move(248, 20);
  this->writeButton->Move(277, 18);
  for (int row = 0; row < 6; ++row) {
    const int y = row * 44 + 121;
    this->checks[row]->Move(17, y + 7);
    this->subjectButtons[row]->Move(69, y);
    this->senderButtons[row]->Move(71, y + 20);
  }
  this->receiveButton->Move(4, 392);
  this->previousPageButton->Move(255, 390);
  this->nextPageButton->Move(279, 390);
  this->RefreshMailLists();
  this->Invalidate();
}

// OFFSET: 0x00806D40
// FUNCTION: fn_10048
void UIRodexInboxWnd::Paint() {
  this->ClearSurface(0xFF00FF);
  this->DrawBitmap(
    0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\bg_rodex_list.bmp"))), false
  );
  for (int i = 0; i < 6; ++i) {
    this->returnButtons[i]->Enable(0);
  }

  if (!g_rodexMailStore->isPageComplete) {
    this->DrawBitmap(
      31, 154, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\rodexsystem\\renewal\\img_notice.bmp"))), true
    );
    this->DrawWrappedFormattedText(31, 229, std::string(LookupMessage(MSI_RODEX_DOWNLOADING)), 248, 3, 6, 0, 12, 0, 0);
    this->DrawCenteredText(31, 270, LookupMessage(MSI_RODEX_NOW_LOADING), 248, 0, 18, 0xC89482, 1);
    return;
  }

  if (this->searchActive == 1) {
    unsigned int index = this->page * 6;
    for (int row = 0; row < 6; ++index, ++row) {
      if (index < this->searchResults.size()) {
        RodexMailMap* mails = RodexMailsOfType(this->searchResults[index].first);
        if (mails) {
          RodexMailMap::iterator it = mails->find(this->searchResults[index].second);
          if (it != mails->end()) {
            this->DrawMailIcons(row, it->second.type, it->second.isRead, this->searchResults[index].first == 2);
            this->DrawExpireTime(row, it->second.sentAt, it->second.expiresAt, this->searchResults[index].first == 2);
            if (this->expired == 1) {
              this->expired = 0;
              mails->erase(it);
            } else {
              this->SetMailRow(row, this->searchResults[index].second, it->second.sender, it->second.title, it->second.isRead,
                               it->second.isReturned, it->second.isKnownSender);
            }
          }
        }
      } else {
        this->checks[row]->Show(WINDOW_HIDDEN);
        this->checks[row]->SetChecked(CHECKBOX_UNCHECKED);
        this->checks[row]->m_message = 0;
        this->senderButtons[row]->Enable(0);
        this->subjectButtons[row]->Enable(0);
      }
    }
  } else {
    unsigned int index = this->page * 6;
    for (int row = 0; row < 6; ++row, ++index) {
      this->checks[row]->Show(WINDOW_HIDDEN);
      this->senderButtons[row]->Enable(0);
      this->subjectButtons[row]->Enable(0);
      switch (g_rodexMailStore->inboxType) {
        case MAIL_INBOX_ACCOUNT:
          if (index < this->accountMails.size()) {
            RodexMailMap::iterator it = g_rodexMailStore->m_accountMails.find(this->accountMails[index].second);
            if (it != g_rodexMailStore->m_accountMails.end()) {
              this->DrawMailIcons(row, it->second.type, it->second.isRead, 0);
              this->DrawExpireTime(row, it->second.sentAt, it->second.expiresAt, 0);
              if (this->expired == 1) {
                this->expired = 0;
                g_rodexMailStore->m_accountMails.erase(it);
              } else {
                this->checks[row]->Show(WINDOW_VISIBLE);
                this->senderButtons[row]->Enable(1);
                this->subjectButtons[row]->Enable(1);
                this->SetMailRow(row, it->first, it->second.sender, it->second.title, it->second.isRead, it->second.isReturned, -1);
              }
            }
          }
          break;
        case MAIL_INBOX_RETURNED:
          if (index < this->returnedMails.size()) {
            RodexMailMap::iterator it = g_rodexMailStore->m_returnedMails.find(this->returnedMails[index].second);
            if (it != g_rodexMailStore->m_returnedMails.end()) {
              this->DrawMailIcons(row, it->second.type, it->second.isRead, 0);
              this->DrawExpireTime(row, it->second.sentAt, it->second.expiresAt, 0);
              if (this->expired == 1) {
                this->expired = 0;
                g_rodexMailStore->m_returnedMails.erase(it);
              } else {
                this->checks[row]->Show(WINDOW_VISIBLE);
                this->senderButtons[row]->Enable(1);
                this->subjectButtons[row]->Enable(1);
                this->SetMailRow(row, it->first, it->second.sender, it->second.title, it->second.isRead, it->second.isReturned, -1);
              }
            }
          }
          break;
        default:
          this->senderButtons[row]->Enable(0);
          this->subjectButtons[row]->Enable(0);
          if (index < this->normalMails.size()) {
            RodexMailMap::iterator it = g_rodexMailStore->m_normalMails.find(this->normalMails[index].second);
            if (it != g_rodexMailStore->m_normalMails.end()) {
              this->DrawMailIcons(row, it->second.type, it->second.isRead, 0);
              this->DrawExpireTime(row, it->second.sentAt, it->second.expiresAt, 0);
              if (this->expired == 1) {
                this->expired = 0;
                g_rodexMailStore->m_normalMails.erase(it);
              } else {
                this->SetMailRow(row, it->first, it->second.sender, it->second.title, it->second.isRead, it->second.isReturned,
                                 it->second.isKnownSender);
              }
            }
          }
      }
    }
  }

  this->DrawRightAlignedText(273, 46, FormatOwnedString("%d", g_rodexMailStore->dailySendCount).c_str(), 0, 0, 11, 0xC89482, 1);
  this->DrawTextAt(273, 46, LookupMessage(MSI_DAILYSENDRODEXCNT_LIMIT), 0, 0, 11, 0xC89482, 1, 0);
}

// OFFSET: 0x00808FD0
// FUNCTION: fn_10056
void UIRodexInboxWnd::SetButtonsDisabled(unsigned char disabled) {
  UIButton* button = this->previousPageButton;
  button->SetDisabled(disabled);
  button->Invalidate();
  this->previousPageButton->Invalidate();

  button = this->nextPageButton;
  button->SetDisabled(disabled);
  button->Invalidate();
  this->nextPageButton->Invalidate();

  button = this->refreshButton;
  button->SetDisabled(disabled);
  button->Invalidate();
  this->refreshButton->Invalidate();

  button = this->receiveButton;
  button->SetDisabled(disabled);
  button->Invalidate();
  this->receiveButton->Invalidate();

  button = this->writeButton;
  button->SetDisabled(disabled);
  button->Invalidate();
  this->writeButton->Invalidate();

  button = this->deleteButton;
  button->SetDisabled(disabled);
  button->Invalidate();
  this->deleteButton->Invalidate();

  this->Invalidate();
}

// OFFSET: 0x008090C0
// FUNCTION: fn_10057
void UIRodexInboxWnd::SetMailRow(
  int row, std::int64_t mailId, std::string name, std::string subject, unsigned char read, unsigned char returned, int noAttachment
) {
  std::string nameText = name;
  std::string subjectText = subject;
  const std::pair<bool, std::string> stripped = GetNavigationLinkParser()->RemoveLineBreakTag(subjectText);
  subjectText = stripped.second;
  if (stripped.first == true) {
    this->senderButtons[row]->SetTooltip("");
  }

  nameText = GetNavigationLinkParser()->ExpandMessages(nameText);
  subjectText = GetNavigationLinkParser()->ExpandMessages(subjectText);

  this->checks[row]->Show(WINDOW_VISIBLE);
  this->checks[row]->m_message = static_cast<int>(mailId);

  this->senderButtons[row]->SetLabel(nameText.c_str());
  this->senderButtons[row]->ResizeToTextClipped(140, this->senderButtons[row]->geometry.height);
  this->senderButtons[row]->m_value = static_cast<int>(mailId);
  this->senderButtons[row]->Enable(1);

  std::uint32_t color = 0;
  if (noAttachment == 0) {
    this->returnButtons[row]->Enable(1);
    this->returnButtons[row]->m_argument = static_cast<int>(mailId);
    color = read != 1 ? 0xFF : 0xC8C8E6;
  } else if (read == 1) {
    color = 0xC8C8C8;
  }

  this->subjectButtons[row]->m_color = color;
  this->subjectButtons[row]->SetLabel(subjectText.c_str());
  this->subjectButtons[row]->ResizeToTextClipped(140, this->subjectButtons[row]->geometry.height);
  this->subjectButtons[row]->m_value = static_cast<int>(mailId);
  this->subjectButtons[row]->Enable(1);

  if (returned == 1) {
    this->checks[row]->m_message = -1;
    this->senderButtons[row]->Enable(0);
    this->subjectButtons[row]->m_color = 0xC8C8C8;
    this->subjectButtons[row]->SetLabel(LookupMessage(MSI_RODEX_DELETED_MAIL));
    this->subjectButtons[row]->ResizeToTextClipped(140, this->subjectButtons[row]->geometry.height);
    this->subjectButtons[row]->m_value = -1;
    this->subjectButtons[row]->Enable(1);
  }
}

// INLINED
static void AssignExpireText(std::string& text, const std::string& value) {
  text = value;
}

// OFFSET: 0x00809670
// FUNCTION: fn_10058
void UIRodexInboxWnd::DrawExpireTime(int row, __time32_t sendTime, __time32_t expireTime, unsigned char returned) {
  const __time32_t now = _time32(nullptr);
  _difftime32(now, sendTime);
  int remaining = static_cast<int>(_difftime32(expireTime, _time32(nullptr)));
  if (remaining <= 0) {
    remaining = 0;
  }
  if (remaining == 0) {
    this->expired = 1;
    return;
  }

  std::string text;
  if (remaining / 86400 > 0) {
    AssignExpireText(text, FormatOwnedString(LookupMessage(MSI_RODEX_DELETE_TIME_DAY), remaining / 86400));
  } else if (remaining / 3600 > 0) {
    AssignExpireText(text, FormatOwnedString(LookupMessage(MSI_RODEX_DELETE_TIME_HOUR), remaining / 3600));
  } else {
    AssignExpireText(text, FormatOwnedString(LookupMessage(MSI_RODEX_DELETE_TIME_MINUTE), remaining / 60));
  }

  if (returned == 1) {
    this->DrawCenteredText(260, row * 44 + 125, LookupMessage(MSI_RODEX_RETURNED), 0, 0, 11, 0x666673, 0);
    this->DrawCenteredText(260, row * 44 + 138, text.c_str(), 0, 0, 11, 0x666673, 0);
  } else {
    this->DrawCenteredText(260, row * 44 + 130, text.c_str(), 0, 0, 11, 0xA0AE9, 1);
  }
}

// OFFSET: 0x008098D0
// FUNCTION: fn_10059
void UIRodexInboxWnd::ClearChecks() {
  ++this->page;
  for (int i = 0; i < 6; ++i) {
    this->checks[i]->SetChecked(CHECKBOX_UNCHECKED);
    this->checks[i]->m_message = 0;
  }
  this->Invalidate();
}

// OFFSET: 0x00809990
// FUNCTION: fn_10061
void UIRodexInboxWnd::RefreshMailLists() {
  this->normalMails.clear();
  this->returnedMails.clear();
  this->accountMails.clear();

  for (RodexMailMap::iterator it = g_rodexMailStore->m_normalMails.begin(); it != g_rodexMailStore->m_normalMails.end(); ++it) {
    std::int64_t id = it->first;
    this->normalMails.push_back(RodexMailEntry(0, id));
  }
  std::sort(this->normalMails.begin(), this->normalMails.end(), RodexMailEntryLess());

  for (RodexMailMap::iterator it = g_rodexMailStore->m_returnedMails.begin(); it != g_rodexMailStore->m_returnedMails.end(); ++it) {
    std::int64_t id = it->first;
    this->returnedMails.push_back(RodexMailEntry(2, id));
  }
  std::sort(this->returnedMails.begin(), this->returnedMails.end(), RodexMailEntryLess());

  for (RodexMailMap::iterator it = g_rodexMailStore->m_accountMails.begin(); it != g_rodexMailStore->m_accountMails.end(); ++it) {
    std::int64_t id = it->first;
    this->accountMails.push_back(RodexMailEntry(1, id));
  }
  std::sort(this->accountMails.begin(), this->accountMails.end(), RodexMailEntryLess());
}

// OFFSET: 0x00809B60
// FUNCTION: fn_10062
void UIRodexInboxWnd::RemoveInboxMail(int id) {
  for (std::vector<RodexMailEntry>::iterator it = this->normalMails.begin(); it != this->normalMails.end(); ++it) {
    if (id == it->second) {
      this->normalMails.erase(it);
      return;
    }
  }
}

// OFFSET: 0x00809C80
// FUNCTION: fn_10067
void UIRodexInboxWnd::SearchBySender(const std::string keyword) {
  this->searchResults.clear();

  std::vector<RodexMailEntry>& results = this->searchResults;
  std::for_each(
    g_rodexMailStore->m_normalMails.begin(), g_rodexMailStore->m_normalMails.end(), [&results, keyword](const std::pair<const std::int64_t, RodexMail>& mail) {
      if (mail.second.sender.find(keyword, 0) != std::string::npos) {
        results.push_back(RodexMailEntry(0, mail.first));
      }
    }
  );
  std::for_each(
    g_rodexMailStore->m_accountMails.begin(), g_rodexMailStore->m_accountMails.end(),
    [&results, keyword](const std::pair<const std::int64_t, RodexMail>& mail) {
      if (mail.second.sender.find(keyword, 0) != std::string::npos) {
        results.push_back(RodexMailEntry(1, mail.first));
      }
    }
  );
  std::for_each(
    g_rodexMailStore->m_returnedMails.begin(), g_rodexMailStore->m_returnedMails.end(),
    [&results, keyword](const std::pair<const std::int64_t, RodexMail>& mail) {
      if (mail.second.sender.find(keyword, 0) != std::string::npos) {
        results.push_back(RodexMailEntry(2, mail.first));
      }
    }
  );

  std::sort(this->searchResults.begin(), this->searchResults.end(), RodexMailEntryLess());
}

// OFFSET: 0x00809F70
// FUNCTION: fn_10068
void UIRodexInboxWnd::SearchByTitle(const std::string keyword) {
  this->searchResults.clear();

  std::vector<RodexMailEntry>& results = this->searchResults;
  std::for_each(
    g_rodexMailStore->m_normalMails.begin(), g_rodexMailStore->m_normalMails.end(), [&results, keyword](const std::pair<const std::int64_t, RodexMail>& mail) {
      if (mail.second.title.find(keyword, 0) != std::string::npos) {
        results.push_back(RodexMailEntry(0, mail.first));
      }
    }
  );
  std::for_each(
    g_rodexMailStore->m_accountMails.begin(), g_rodexMailStore->m_accountMails.end(),
    [&results, keyword](const std::pair<const std::int64_t, RodexMail>& mail) {
      if (mail.second.title.find(keyword, 0) != std::string::npos) {
        results.push_back(RodexMailEntry(1, mail.first));
      }
    }
  );
  std::for_each(
    g_rodexMailStore->m_returnedMails.begin(), g_rodexMailStore->m_returnedMails.end(),
    [&results, keyword](const std::pair<const std::int64_t, RodexMail>& mail) {
      if (mail.second.title.find(keyword, 0) != std::string::npos) {
        results.push_back(RodexMailEntry(2, mail.first));
      }
    }
  );

  std::sort(this->searchResults.begin(), this->searchResults.end(), RodexMailEntryLess());
}

// OFFSET: 0x00809910
// FUNCTION: fn_10060
void UIBasicButton::SetText(std::string value) {
  this->text = value;
  this->Invalidate();
}

// OFFSET: 0x00807690
// FUNCTION: fn_10053
void UIRodexInboxWnd::RequestMailAttachments(int type, std::int64_t mailId) {
  if (g_modeMgr.GetGameMode() != nullptr && g_modeMgr.GetGameMode()->IsMenuWindowOpen() == true) {
    return;
  }

  RodexMailMap* mails = nullptr;
  if (type == MAIL_INBOX_NORMAL) {
    mails = &g_rodexMailStore->m_normalMails;
  } else if (type == MAIL_INBOX_ACCOUNT) {
    mails = &g_rodexMailStore->m_accountMails;
  } else if (type == MAIL_INBOX_RETURNED) {
    mails = &g_rodexMailStore->m_returnedMails;
  }
  unsigned char flags = 0;
  if (mails != nullptr) {
    RodexMailMap::iterator mail = mails->find(mailId);
    if (mail != mails->end()) {
      flags = mail->second.type;
    }
  }

  RodexMailRequestPacket packet;
  if ((flags & MAIL_TYPE_ITEM) != 0) {
    packet.id = ID_CZ_REQ_ITEM_FROM_RODEX;
    packet.mailId = mailId;
    packet.type = static_cast<std::uint8_t>(type);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
  }
  if ((flags & MAIL_TYPE_ZENY) != 0) {
    packet.id = ID_CZ_REQ_ZENY_FROM_RODEX;
    packet.mailId = mailId;
    packet.type = static_cast<std::uint8_t>(type);
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
  }
}

// OFFSET: 0x008078E0
// FUNCTION: fn_10054
void UIRodexInboxWnd::InitializeMailActions() {
  this->page = 0;
  for (int i = 0; i < 6; ++i) {
    this->checks[i]->SetChecked(CHECKBOX_UNCHECKED);
    this->checks[i]->m_message = 0;
  }

  this->receiveButton->SetText(LookupMessage(MSI_RODEX_BUTTON_DELETE_ALL));
  this->receiveButton->SetId(RODEX_BUTTON_RECEIVE_ALL);
  this->deleteButton->SetText(LookupMessage(MSI_RODEX_BUTTON_RECEIVE_ALL));
  this->deleteButton->SetId(RODEX_BUTTON_DELETE_ALL);
  this->Invalidate();
}

// OFFSET: 0x00805350
// FUNCTION: fn_10041
bool RodexMailEntryLess::operator()(const RodexMailEntry& left, const RodexMailEntry& right) const {
  RodexMailMap* leftMails = RodexMailsOfType(left.first);
  if (!leftMails) {
    return false;
  }
  RodexMailMap::iterator leftMail = leftMails->find(left.second);
  if (leftMail == leftMails->end()) {
    return false;
  }
  RodexMailMap* rightMails = RodexMailsOfType(right.first);
  if (!rightMails) {
    return false;
  }
  RodexMailMap::iterator rightMail = rightMails->find(right.second);
  if (rightMail == rightMails->end()) {
    return false;
  }
  if (leftMail->second.isRead == 0) {
    if (rightMail->second.isRead == 1) {
      return true;
    }
  } else if (rightMail->second.isRead == 0) {
    return false;
  }
  return leftMail->second.sentAt > rightMail->second.sentAt;
}

// OFFSET: 0x008054D0
// FUNCTION: fn_10043
__declspec(noinline) bool UIRodexInboxWnd::RequestMailAction(int type, std::int64_t mailId) {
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

// OFFSET: 0x00805570
// FUNCTION: fn_10044
void UIRodexInboxWnd::RequestAllMailActions() {
  int requested = 0;
  int skipped = 0;
  if (this->searchActive == 1) {
    for (std::vector<RodexMailEntry>::iterator entry = this->searchResults.begin(); entry != this->searchResults.end(); ++entry) {
      RodexMailMap* mails = RodexMailsOfType(entry->first);
      if (mails == nullptr) {
        continue;
      }

      RodexMailMap::iterator mail = mails->find(entry->second);
      if (mail == mails->end()) {
        continue;
      }

      if ((mail->second.type & (MAIL_TYPE_ZENY | MAIL_TYPE_ITEM)) == 0) {
        g_modeMgr.GetGameMode()->SendMsg(MM_DELETE_MAIL, static_cast<int>(entry->second), entry->first, 0, 0);
        ++requested;
      } else {
        ++skipped;
      }
    }
  } else {
    int type = g_rodexMailStore->inboxType;
    RodexMailMap* mails = RodexMailsOfType(type);
    if (mails == nullptr) {
      return;
    }

    for (RodexMailMap::iterator mail = mails->begin(); mail != mails->end(); ++mail) {
      if ((mail->second.type & (MAIL_TYPE_ZENY | MAIL_TYPE_ITEM)) == 0) {
        g_modeMgr.GetGameMode()->SendMsg(MM_DELETE_MAIL, static_cast<int>(mail->first), type, 0, 0);
        ++requested;
      } else {
        ++skipped;
      }
    }
  }

  if (requested > 0 && g_windowMgr.rodexContentsWnd != 0) {
    g_windowMgr.CloseWindow(WID_RODEXCONTENTSWND);
  }
  if (skipped > 0) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_DELETE_MAIL)), 0x64FFFF, 0, 0, 0);
  }
}

// OFFSET: 0x008077C0
// FUNCTION: fn_48969
void UIRodexInboxWnd::RequestAllAttachments() {
  if (this->searchActive == 1) {
    for (std::vector<RodexMailEntry>::iterator entry = this->searchResults.begin(); entry != this->searchResults.end(); ++entry) {
      if (entry->first == 0) {
        RodexMailMap& mails = g_rodexMailStore->m_normalMails;
        RodexMailMap::iterator mail = mails.find(entry->second);
        if (mail != mails.end() && mail->second.isKnownSender <= 0) {
          continue;
        }
      }
      this->RequestMailAttachments(entry->first, entry->second);
    }
  } else {
    const int mailType = g_rodexMailStore->inboxType;
    RodexMailMap* mails = RodexMailsOfType(mailType);
    if (mails != nullptr) {
      for (RodexMailMap::iterator mail = mails->begin(); mail != mails->end(); ++mail) {
        if (mail->second.isKnownSender > 0) {
          this->RequestMailAttachments(mailType, mail->first);
        }
      }
    }
  }
}

// OFFSET: 0x00807AA0
// FUNCTION: fn_10055
int UIRodexInboxWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (g_windowMgr.rodexComposeWnd != nullptr || g_windowMgr.rodexContentsWnd != nullptr) {
    return 0;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  if (g_rodexMailStore->isPageComplete == false && !(message == UM_COMMAND && argument1 == ID_CLOSE)) {
    return 0;
  }

  switch (message) {
  case UM_COMMAND:
    switch (argument1) {
    case ID_RADIOBTN:
      if (argument2 == ID_SEARCH) {
        for (int i = 0; i < 2; ++i) {
          UIRadioBtn* radio = this->searchModeButtons[i];
          if (radio == sender) {
            radio->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
          } else {
            radio->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
          }
        }
        this->Invalidate();
      } else {
        this->mailTab->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
        this->accountTab->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
        this->returnTab->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
        this->searchTab->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
        sender->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
        for (int i = 0; i < 6; ++i) {
          this->checks[i]->SetChecked(CHECKBOX_UNCHECKED);
          this->checks[i]->m_message = 0;
        }
        this->page = 0;

        if (this->mailTab == sender) {
          g_rodexMailStore->inboxType = MAIL_INBOX_NORMAL;
        } else if (this->accountTab == sender) {
          g_rodexMailStore->inboxType = MAIL_INBOX_ACCOUNT;
        } else if (this->returnTab == sender) {
          g_rodexMailStore->inboxType = MAIL_INBOX_RETURNED;
        }
        this->searchActive = this->searchTab == sender;
        this->Invalidate();
      }
      break;

    case ID_PREV_PAGE:
      if (--this->page < 0) {
        this->page = 0;
      } else {
        for (int i = 0; i < 6; ++i) {
          this->checks[i]->SetChecked(CHECKBOX_UNCHECKED);
          this->checks[i]->m_message = 0;
        }
      }
      this->Invalidate();
      break;

    case ID_NEXT_PAGE: {
      if (this->searchActive == 1) {
        if (this->searchResults.size() > static_cast<std::size_t>((this->page + 1) * 6)) {
          this->ClearChecks();
          break;
        }
      } else {
        RodexMailMap* mails;
        if (g_rodexMailStore->inboxType == MAIL_INBOX_NORMAL) {
          mails = &g_rodexMailStore->m_normalMails;
        } else if (g_rodexMailStore->inboxType == MAIL_INBOX_ACCOUNT) {
          mails = &g_rodexMailStore->m_accountMails;
        } else if (g_rodexMailStore->inboxType == MAIL_INBOX_RETURNED) {
          mails = &g_rodexMailStore->m_returnedMails;
        }
        if (mails->size() > static_cast<std::size_t>((this->page + 1) * 6)) {
          this->ClearChecks();
          break;
        }
      }
      break;
    }

    case ID_REFRESH: {
      g_rodexMailStore->PurgeFlagged();
      for (int i = 0; i < 6; ++i) {
        this->checks[i]->SetChecked(CHECKBOX_UNCHECKED);
        this->checks[i]->m_message = 0;
      }

      PACKET_CZ_REQ_REFRESH_RODEX packet;
      packet.packetType = ID_CZ_UPDATE_ALL_RODEX;
      packet.lastNormalMailId = 0;
      if (g_rodexMailStore->m_normalMails.size() > 0) {
        packet.lastNormalMailId = g_rodexMailStore->m_normalMails.rbegin()->first;
      }
      packet.lastReturnedMailId = 0;
      if (g_rodexMailStore->m_returnedMails.size() > 0) {
        packet.lastReturnedMailId = g_rodexMailStore->m_returnedMails.rbegin()->first;
      }
      packet.lastAccountMailId = 0;
      if (g_rodexMailStore->m_accountMails.size() > 0) {
        packet.lastAccountMailId = g_rodexMailStore->m_accountMails.rbegin()->first;
      }
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      this->SetButtonsDisabled(1);
      break;
    }

    case ID_SEND_MAIL:
      if (g_windowMgr.HasNavigationBlocker() != true) {
        mode->SendMsg(MM_OPEN_WRITE_RODEX, 0, 0, 0, 0);
      }
      break;

    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_RODEXINBOXWND);
      break;

    case ID_DELETE:
      if (this->searchActive == 1) {
        std::vector<RodexMailEntry> selected;
        const int firstRow = this->page * 6;
        for (int i = 0; i < 6; ++i) {
          UICheckBox* check = this->checks[i];
          if (check->geometry.visible == 1 && check->geometry.state != CHECKBOX_UNCHECKED && check->m_message != -1) {
            const int index = firstRow + i;
            selected.push_back(RodexMailEntry(this->searchResults[index].first, this->searchResults[index].second));
          }
        }

        if (selected.size() == 0) {
          break;
        }
        if (g_windowMgr.Confirm(LookupMessage(MSI_RODEX_DELETE_SELECT_MAIL), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) != ID_YES) {
          break;
        }
        for (int i = 0; i < 6; ++i) {
          this->checks[i]->SetChecked(CHECKBOX_UNCHECKED);
          this->checks[i]->m_message = 0;
        }

        bool success = true;
        for (std::vector<RodexMailEntry>::iterator entry = selected.begin(); entry != selected.end(); ++entry) {
          success &= this->RequestMailAction(entry->first, entry->second);
        }
        if (!success) {
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_DELETE_MAIL)), 0x64FFFF, 0, 0, 0);
        }
      } else {
        std::list<int> selected;
        for (int i = 0; i < 6; ++i) {
          UICheckBox* check = this->checks[i];
          if (check->geometry.visible == 1 && check->geometry.state != CHECKBOX_UNCHECKED) {
            const int id = check->m_message;
            if (id != -1) {
              selected.push_back(id);
            }
          }
        }

        if (selected.size() == 0) {
          break;
        }
        if (g_windowMgr.Confirm(LookupMessage(MSI_RODEX_DELETE_SELECT_MAIL), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) != ID_YES) {
          break;
        }
        for (int i = 0; i < 6; ++i) {
          this->checks[i]->SetChecked(CHECKBOX_UNCHECKED);
          this->checks[i]->m_message = 0;
        }

        bool success = true;
        for (std::list<int>::iterator id = selected.begin(); id != selected.end(); ++id) {
          success &= this->RequestMailAction(g_rodexMailStore->inboxType, *id);
        }
        if (!success) {
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FAILED_DELETE_MAIL)), 0x64FFFF, 0, 0, 0);
        }
      }
      break;

    case ID_SEARCH:
      if (this->searchModeButtons[0]->geometry.state == 1) {
        this->SearchByTitle(this->searchEdit->Text());
      } else if (this->searchModeButtons[1]->geometry.state == 1) {
        this->SearchBySender(this->searchEdit->Text());
      }
      this->SendMsg(this->searchTab, UM_COMMAND, ID_RADIOBTN, 0, 0, 0);
      this->Invalidate();
      break;

    case ID_CHECK: {
      int checked = 0;
      for (int i = 0; i < 6; ++i) {
        if (this->checks[i]->geometry.state > CHECKBOX_UNCHECKED) {
          ++checked;
        }
      }

      if (checked != 0) {
        this->receiveButton->SetText(LookupMessage(MSI_RODEX_BUTTON_DELETE_SELECTED));
        this->receiveButton->SetId(ID_DELETE);
        this->deleteButton->SetText(LookupMessage(MSI_RODEX_BUTTON_RECEIVE_SELECTED));
        this->deleteButton->SetId(RODEX_BUTTON_DELETE_SELECTED);
      } else {
        this->receiveButton->SetText(LookupMessage(MSI_RODEX_BUTTON_DELETE_ALL));
        this->receiveButton->SetId(RODEX_BUTTON_RECEIVE_ALL);
        this->deleteButton->SetText(LookupMessage(MSI_RODEX_BUTTON_RECEIVE_ALL));
        this->deleteButton->SetId(RODEX_BUTTON_DELETE_ALL);
      }
      break;
    }

    case ID_REPORT_RODEX:
      if (g_rodexMailStore->inboxType == MAIL_INBOX_NORMAL) {
        PACKET_CZ_RODEX_RETURN returnPacket;
        RodexMailMap::iterator mail = g_rodexMailStore->m_normalMails.find(argument2);
        if (mail != g_rodexMailStore->m_normalMails.end()) {
          returnPacket.packetType = ID_CZ_RODEX_RETURN;
          returnPacket.mailId = static_cast<std::uint32_t>(mail->first);
          GetRagConnection().Send(GetRagConnection().GetPacketSize(returnPacket.packetType), &returnPacket);
        }
      }
      break;

    case RODEX_BUTTON_RECEIVE_ALL: {
      std::string type;
      if (this->searchActive == 1) {
        type = LookupMessage(MSI_RODEX_TAB_SEARCH);
      } else {
        switch (g_rodexMailStore->inboxType) {
        case MAIL_INBOX_NORMAL:
          type = LookupMessage(MSI_RODEX_TAB_DEFAULT);
          break;
        case MAIL_INBOX_ACCOUNT:
          type = LookupMessage(MSI_RODEX_TAB_ADMIN);
          break;
        case MAIL_INBOX_RETURNED:
          type = LookupMessage(MSI_RODEX_TAB_RETURN);
          break;
        }
      }

      const std::string confirmation = FormatOwnedString(LookupMessage(MSI_RODEX_MESSAGE_DELETE_ALL), type.c_str());
      if (g_windowMgr.Confirm(confirmation.c_str(), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) == ID_YES) {
        this->RequestAllMailActions();
      }
      break;
    }

    case RODEX_BUTTON_DELETE_SELECTED: {
      if (this->searchActive == 1) {
        std::vector<RodexMailEntry> selected;
        const int firstRow = this->page * 6;
        for (int i = 0; i < 6; ++i) {
          UICheckBox* check = this->checks[i];
          if (check->geometry.visible == 1 && check->geometry.state != CHECKBOX_UNCHECKED && check->m_message != -1) {
            const int index = firstRow + i;
            selected.push_back(RodexMailEntry(this->searchResults[index].first, this->searchResults[index].second));
          }
        }

        if (selected.size() > 0 &&
            g_windowMgr.Confirm(LookupMessage(MSI_RODEX_MESSAGE_RECEIVE_SELECTED), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) == ID_YES) {
          for (std::vector<RodexMailEntry>::iterator entry = selected.begin(); entry != selected.end(); ++entry) {
            this->RequestMailAttachments(entry->first, entry->second);
          }
          for (int i = 0; i < 6; ++i) {
            this->checks[i]->SetChecked(CHECKBOX_UNCHECKED);
            this->checks[i]->m_message = 0;
          }
        }
      } else {
        std::vector<int> selected;
        for (int i = 0; i < 6; ++i) {
          UICheckBox* check = this->checks[i];
          if (check->geometry.visible == 1 && check->geometry.state != CHECKBOX_UNCHECKED) {
            const std::uint32_t id = check->m_message;
            if (id != -1) {
              selected.push_back(id);
            }
          }
        }

        if (selected.size() > 0 &&
            g_windowMgr.Confirm(LookupMessage(MSI_RODEX_MESSAGE_RECEIVE_SELECTED), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) == ID_YES) {
          for (std::vector<int>::iterator id = selected.begin(); id != selected.end(); ++id) {
            this->RequestMailAttachments(g_rodexMailStore->inboxType, *id);
          }
          for (int i = 0; i < 6; ++i) {
            this->checks[i]->SetChecked(CHECKBOX_UNCHECKED);
            this->checks[i]->m_message = 0;
          }
        }
      }
      break;
    }

    case RODEX_BUTTON_DELETE_ALL: {
      std::string type;
      if (this->searchActive == 1) {
        type = LookupMessage(MSI_RODEX_TAB_SEARCH);
      } else {
        switch (g_rodexMailStore->inboxType) {
        case MAIL_INBOX_NORMAL:
          type = LookupMessage(MSI_RODEX_TAB_DEFAULT);
          break;
        case MAIL_INBOX_ACCOUNT:
          type = LookupMessage(MSI_RODEX_TAB_ADMIN);
          break;
        case MAIL_INBOX_RETURNED:
          type = LookupMessage(MSI_RODEX_TAB_RETURN);
          break;
        }
      }

      const std::string confirmation = FormatOwnedString(LookupMessage(MSI_RODEX_MESSAGE_RECEIVE_ALL), type.c_str());
      if (g_windowMgr.Confirm(confirmation.c_str(), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) == ID_YES) {
        this->RequestAllAttachments();
      }
      break;
    }
    }
    break;

  case UM_REFRESH:
    this->Invalidate();
    break;

  case UM_TEXT_LBTN_UP:
    switch (argument1) {
    case RODEX_BUTTON_SENDER: {
      if (g_rodexMailStore->inboxType != MAIL_INBOX_NORMAL) {
        break;
      }
      RodexMailMap::iterator mail = g_rodexMailStore->m_normalMails.find(argument2);
      if (mail == g_rodexMailStore->m_normalMails.end() || (mail->second.type & MAIL_TYPE_NPC) != 0 || mail->second.sender.size() == 0) {
        break;
      }
      const auto stripped = GetNavigationLinkParser()->RemoveLineBreakTag(mail->second.title);
      if (stripped.first != true) {
        mode->SendMsg(MM_OPEN_WRITE_RODEX, reinterpret_cast<int>(mail->second.sender.c_str()), 0, 0, 0);
      }
      break;
    }
    case RODEX_BUTTON_SUBJECT: {
      RodexMailMap::iterator mail = g_rodexMailStore->m_normalMails.find(argument2);
      if (mail != g_rodexMailStore->m_normalMails.end() && mail->second.isKnownSender == 0) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RODEX_SPAMOPTION_WARNING)), 0xFF, 0, 0, 0);
        if (g_windowMgr.Confirm(LookupMessage(MSI_RODEX_SPAMOPTION_WARNING), MESSAGE_BOX_YES_NO, false, false, 0, "메시지", 280, 120, 0) == ID_NO) {
          break;
        }
      }
      mode->SendMsg(MM_OPEN_MAIL, argument2, g_rodexMailStore->inboxType, 0, 0);
      break;
    }
    }
    break;

  case UM_REFRESHITEM:
    this->RefreshMailLists();
    this->InitializeMailActions();
    this->SetButtonsDisabled(0);
    this->Invalidate();
    break;

  case UM_DEFPUSH:
    if (this->searchEdit == sender) {
      this->SendMsg(this->searchButton, UM_COMMAND, ID_SEARCH, 0, 0, 0);
    }
    break;

  default:
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

// OFFSET: 0x00805260
// FUNCTION: fn_51294
UIRodexInboxWnd::~UIRodexInboxWnd() = default;
