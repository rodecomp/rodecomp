#include "UI/Party/UISeekPartyWnd.h"

#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Status/UIJobListWnd.h"
#include "UI/Window/UIEnums.h"

#include "Resource/MSGSTRINGID.h"
#include <cstdio>
#include <cstdlib>
#include <string>
#include <utility>

// OFFSET: 0x00912010
// FUNCTION: fn_12525
UISeekPartyWnd::UISeekPartyWnd() : UIFrameWnd(0) {
  this->m_label = nullptr;
  this->m_cancelButton = nullptr;
  this->m_level = 1;
  this->m_type = 0;
  this->m_frameDuration = 1000;
  this->m_elapsed = 0;
  this->m_frameElapsed = 0;
  this->m_frameTick = 0;
  this->expandedHeight = 0;
  this->m_minimized = 0;
  this->m_elapsed = GetTickCount() - g_session.m_partyBooking.registeredTick;
}

// OFFSET: 0x00914770
// FUNCTION: fn_45687
UISeekPartyWnd::~UISeekPartyWnd() {
}

// OFFSET: 0x009281A0
// FUNCTION: fn_12651
void UISeekPartyWnd::OnCreate(int, int) {
  char text[0x80] = {};
  if (g_session.m_partyBookingLevelLimit + 15 > g_session.m_maxLevel) {
    std::sprintf(text, "%s - %d~%d", LookupMessage(MSI_PARTY_BOOKING_REQURT), g_session.m_partyBookingLevelLimit, g_session.m_maxLevel);
  } else {
    std::sprintf(text, "%s - %d~%d", LookupMessage(MSI_PARTY_BOOKING_REQURT), g_session.m_partyBookingLevelLimit, g_session.m_partyBookingLevelLimit + 15);
  }

  this->m_label = new UIStaticText();
  this->m_label->SetSize(this->geometry.width - 32, 15);
  this->m_label->SetTextFitted(text);
  this->m_label->Move(16, 2);
  this->m_label->shadow = 1;
  this->AddChild(this->m_label);

  this->AddCloseButton("", 0);
  this->AddMinimizeButton("", 0);

  {
    const std::string path = "유저인터페이스\\";
    this->m_cancelButton = new UIBitmapButton();
    this->m_cancelButton->SetBitmap((path + "btn_cancel" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_cancelButton->SetBitmap((path + "btn_cancel_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_cancelButton->SetBitmap((path + "btn_cancel_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_cancelButton->SetSize(this->m_cancelButton->BitmapWidth(), this->m_cancelButton->BitmapHeight());
    this->m_cancelButton->Move(this->geometry.width - 46, this->geometry.height - 24);
    this->m_cancelButton->SetId(ID_CLOSE);
    this->AddChild(this->m_cancelButton);
  }

  {
    const std::string path = "유저인터페이스\\";
    this->m_rewriteButton = new UIBitmapButton();
    this->m_rewriteButton->SetBitmap((path + "btn_rewrite" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_rewriteButton->SetBitmap((path + "btn_rewrite_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_rewriteButton->SetBitmap((path + "btn_rewrite_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_rewriteButton->SetSize(this->m_rewriteButton->BitmapWidth(), this->m_rewriteButton->BitmapHeight());
    this->m_rewriteButton->Move(this->geometry.width - 92, this->geometry.height - 24);
    this->m_rewriteButton->SetId(ID_CHARGE);
    this->AddChild(this->m_rewriteButton);
  }

  this->m_type = std::rand() % 5;
  this->m_frameDuration = 1000;
}

// OFFSET: 0x00944B20
// FUNCTION: fn_12833
void UISeekPartyWnd::SetJobs(const std::int16_t* jobs) {
  g_partyBookingJobs.clear();
  for (int index = 0; index < 6; ++index) {
    if (jobs[index] < 0) {
      break;
    }
    g_partyBookingJobs.insert(std::pair<const int, bool>(jobs[index], true));
  }
}
