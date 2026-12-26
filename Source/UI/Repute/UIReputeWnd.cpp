#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Repute/UIReputeWnd.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Repute/ReputeMgr.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIBasicButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "UI/Lists/UIComboBoxEx.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Resource/Json/JsonCppLoader.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <new>
#include <string>
#include <vector>

// GLOBAL: gl_25000
template <>
CReputeMgr* Singleton<CReputeMgr>::s_instance = nullptr;

// OFFSET: 0x0060EF80
// FUNCTION: fn_04309
UIReputeWnd::UIReputeWnd()
    : UIFrameWnd(0), m_groupCombo(nullptr), m_searchEdit(nullptr),
      m_perPage(8), m_page(1), m_pageCount(1), m_groupSelected(false), m_totalPoints(0), m_reputes() {}

// OFFSET: 0x0060F050
// FUNCTION: fn_49341
// OFFSET: 0x0060F0F0
// FUNCTION: fn_04311
UIReputeWnd::~UIReputeWnd() = default;

// OFFSET: 0x0060F170
// FUNCTION: fn_04312
bool UIReputeWnd::IsFrameWnd() {
  return true;
}

// OFFSET: 0x0060F180
// FUNCTION: fn_04313
void UIReputeWnd::OnCreate(int width, int height) {
  this->AddBaseButton();
  this->AddCloseButton("", 0);

  this->m_groupCombo = new UIComboBoxDefWnd();
  this->m_groupCombo->dropdownHeight = 160;
  this->m_groupCombo->SetSize(122, 18);
  this->m_groupCombo->Move(8, 25);
  this->m_groupCombo->SetColor(239, 239, 239);
  this->m_groupCombo->SetBorderColor(99, 99, 99);
  this->AddChild(this->m_groupCombo);

  this->m_searchEdit = new UIEditCtrl();
  this->m_searchEdit->SetSize(200, 18);
  this->m_searchEdit->Move(136, 25);
  this->m_searchEdit->maximum = 20;
  this->m_searchEdit->preserveInput = 1;
  this->m_searchEdit->Background(239, 239, 239);
  this->m_searchEdit->Border(99, 99, 99);
  this->m_searchEdit->flat = 0;
  this->AddChild(this->m_searchEdit);

  UIBitmapButton* search = new UIBitmapButton();
  search->SetBitmap("유저인터페이스\\Reputation\\btn_search.bmp", BUTTON_STATE_NORMAL, 0);
  search->SetBitmap("유저인터페이스\\Reputation\\btn_search_over.bmp", BUTTON_STATE_HOVER, 0);
  search->SetBitmap("유저인터페이스\\Reputation\\btn_search_press.bmp", BUTTON_STATE_PRESSED, 0);
  search->SetSize(search->BitmapWidth(), search->BitmapHeight());
  search->SetLabel(LookupMessage(MSI_SEARCH));
  search->Move(336, 25);
  search->SetId(ID_SEARCH);
  this->AddChild(search);
  this->m_message0 = ID_SEARCH;

  this->m_prevButton = new UIBitmapButton();
  this->m_prevButton->SetBitmap("유저인터페이스\\Reputation\\arrow_prev.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_prevButton->SetBitmap("유저인터페이스\\Reputation\\arrow_prev.bmp", BUTTON_STATE_HOVER, 0);
  this->m_prevButton->SetBitmap("유저인터페이스\\Reputation\\arrow_prev.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_prevButton->SetSize(this->m_prevButton->BitmapWidth(), this->m_prevButton->BitmapHeight());
  this->m_prevButton->Move(567, 402);
  this->m_prevButton->Enable(0);
  this->m_prevButton->SetTooltip(LookupMessage(MSI_PREV_PAGE));
  this->m_prevButton->SetId(ID_PREV_PAGE);
  this->AddChild(this->m_prevButton);

  this->m_nextButton = new UIBitmapButton();
  this->m_nextButton->SetBitmap("유저인터페이스\\Reputation\\arrow_next.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_nextButton->SetBitmap("유저인터페이스\\Reputation\\arrow_next.bmp", BUTTON_STATE_HOVER, 0);
  this->m_nextButton->SetBitmap("유저인터페이스\\Reputation\\arrow_next.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_nextButton->SetSize(this->m_nextButton->BitmapWidth(), this->m_nextButton->BitmapHeight());
  this->m_nextButton->Move(623, 402);
  this->m_nextButton->Enable(0);
  this->m_nextButton->SetTooltip(LookupMessage(MSI_NEXT_PAGE));
  this->m_nextButton->SetId(ID_NEXT_PAGE);
  this->AddChild(this->m_nextButton);

  UIBasicButton* close = new UIBasicButton();
  close->Configure(42, LookupMessage(MSI_CLOSE));
  close->Move(589, 425);
  close->SetId(ID_CLOSE);
  this->AddChild(close);

  this->m_groupCombo->AddOption(LookupMessage(MSI_REPUTE_TOTAL), 0);
  const std::vector<std::string> groups = Singleton<CReputeMgr>::GetInstance()->GetGroupNames();
  for (auto it = groups.begin(); it != groups.end(); ++it) {
    this->m_groupCombo->AddOption(*it, 0);
  }

  this->m_groupCombo->Select(0);
  this->m_reputes = Singleton<CReputeMgr>::GetInstance()->GetAllReputes();
  this->SetPage(1);
}

// OFFSET: 0x0060F8F0
// FUNCTION: fn_04314
void UIReputeWnd::Paint() {
  this->ClearSurface(0xFFFFFFFF);
  const int titleHeight = this->DrawTitleBar(false, LookupMessage(MSI_REPUTE_WND), 0);
  const int barHeight = this->DrawButtonBar(2, 0, 1);
  this->DrawRectOutline(0, titleHeight - 1, this->geometry.width, this->geometry.height - barHeight - titleHeight + 2, 0xC6C6C6);
  this->DrawRectOutline(0, titleHeight, this->geometry.width, 1, 0);

  if (Singleton<CReputeMgr>::GetInstance()->m_waitingForPoints == true) {
    this->DrawRoundedOutline(225, 155, 190, 140, 0xCE9484);
    this->DrawFilledRoundedOutline(226, 156, 188, 138, 0xFFE7DE);
    this->DrawFilledRoundedOutline(231, 161, 178, 128, 0xFFFFFF);
    this->DrawBitmap(288, 182, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\notice_poring.bmp"))), true);
    this->DrawCenteredText(225, 260, LookupMessage(MSI_REPUTE_NOW_LOADING), 190, 0, 15, 0xC89482, 1);
    return;
  }

  for (unsigned int i = 0; i < this->m_perPage; ++i) {
    const unsigned int index = (this->m_page - 1) * this->m_perPage + i;
    if (index >= this->m_reputes.size()) {
      break;
    }

    const ReputeInfo* info = this->m_reputes[index];
    if (!info) {
      continue;
    }

    const int left = (i & 1) * 316;
    const int top = (i >> 1) * 86;
    if (info->updated == true) {
      this->DrawBitmap(left + 7, top + 50, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\Reputation\\bg_highlight.bmp"))), false);
    } else {
      this->DrawBitmap(left + 7, top + 50, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\Reputation\\bg_info.bmp"))), false);
    }
    this->DrawTextAt(left + 12, top + 56, info->name.c_str(), 0, 0, 12, 0, 1, 0);

    const std::int64_t point = info->point;
    if (point < 0) {
      const std::int64_t value = -point;
      for (std::uint64_t k = 0; k < info->maxPointNegative / 1000; ++k) {
        this->DrawBitmap(
          left + 12 + static_cast<int>(k) * 14, top + 72,
          static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\Reputation\\light_empty.bmp"))), true
        );
      }

      for (std::uint64_t k = 0; k < value / 1000; ++k) {
        this->DrawBitmap(
          left + 12 + static_cast<int>(k) * 14, top + 72,
          static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\Reputation\\light_red.bmp"))), true
        );
      }

      const std::uint64_t remain = value % 1000;
      this->FillRegion(left + 12, top + 100, static_cast<int>(static_cast<float>(remain) / 1000.0f * 299.0f), 6, 0xFF);
      this->DrawRightAlignedText(left + 311, top + 114, FormatOwnedString(LookupMessage(MSI_REPUTE_POINT), remain).c_str(), 0, 0, 12, 0, 1);
    } else {
      for (std::uint64_t k = 0; k < info->maxPointPositive / 1000; ++k) {
        this->DrawBitmap(
          left + 12 + static_cast<int>(k) * 14, top + 72,
          static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\Reputation\\light_empty.bmp"))), true
        );
      }

      for (std::uint64_t k = 0; k < info->point / 1000; ++k) {
        this->DrawBitmap(
          left + 12 + static_cast<int>(k) * 14, top + 72,
          static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\Reputation\\light_blue.bmp"))), true
        );
      }

      const std::uint64_t remain = info->point % 1000;
      this->FillRegion(left + 12, top + 100, static_cast<int>(static_cast<float>(remain) / 1000.0f * 299.0f), 6, 0xCD9279);
      this->DrawRightAlignedText(left + 311, top + 114, FormatOwnedString(LookupMessage(MSI_REPUTE_POINT), remain).c_str(), 0, 0, 12, 0, 1);
    }
  }

  if (this->m_groupSelected == true) {
    this->FillRegion(375, 26, 256, 16, 0xEFEFEF);
    this->DrawRectOutline(374, 25, 258, 18, 0x636363);
    this->DrawTextAt(377, 29, "GROUP :", 0, 0, 12, 0, 1, 0);
    this->DrawRightAlignedText(627, 29, FormatOwnedString("%I64d P", this->m_totalPoints).c_str(), 0, 0, 12, 0, 1);

    if (0 == this->m_totalPoints) {
      this->DrawBitmap(439, 28, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\Reputation\\light_empty.bmp"))), true);
    } else if (this->m_totalPoints > 0) {
      this->DrawBitmap(439, 28, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\Reputation\\light_blue.bmp"))), true);
    } else {
      this->DrawBitmap(439, 28, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\Reputation\\light_red.bmp"))), true);
    }
  }

  const std::string separator = " / ";
  const unsigned int separatorWidth = this->TextWidth(separator.c_str(), 0, 0, 12, 0, 0);
  this->DrawCenteredText(574, 402, separator.c_str(), 49, 0, 12, 0, 1);
  this->DrawRightAlignedText(static_cast<int>((49 - separatorWidth) * 0.5 + 574.0), 402, std::to_string(this->m_page).c_str(), 0, 0, 12, 0, 1);
  this->DrawTextAt(static_cast<int>((separatorWidth + 49) * 0.5 + 574.0), 402, std::to_string(this->m_pageCount).c_str(), 0, 0, 12, 0, 1, 0
  );
}

// INLINED
static int FindComboLine(UIComboBoxDefWnd* combo, const std::string& text) {
  return combo->list->FindLine(text);
}

// OFFSET: 0x006104F0
// FUNCTION: fn_04315
int UIReputeWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMBOBOX_SELECTED:
    if (sender == this->m_groupCombo) {
      std::string group = this->m_groupCombo->GetSelectedText();
      if (group.size() == 0) {
        break;
      }

      this->m_searchEdit->SetText("");
      this->ClearUpdated();
      this->FilterByGroup(group);
      this->SetPage(1);
      this->Invalidate();
    }
    break;
  case UM_COMMAND:
    switch (a) {
    case ID_PREV_PAGE:
      this->ClearUpdated();
      this->SetPage(this->m_page - 1);
      this->Invalidate();
      break;
    case ID_NEXT_PAGE:
      this->ClearUpdated();
      this->SetPage(this->m_page + 1);
      this->Invalidate();
      break;
    case ID_CLOSE:
      this->ClearUpdated();
      g_windowMgr.CloseWindow(WID_REPUTEWND);
      break;
    case ID_SEARCH: {
      std::string keyword(this->m_searchEdit->Text() ? this->m_searchEdit->Text() : "");
      if (keyword.size() == 0) {
        this->SendMsg(this->m_groupCombo, UM_COMBOBOX_SELECTED, 0, 0, 0, 0);
        break;
      }
      this->ClearUpdated();
      this->m_reputes.clear();
      this->m_reputes = Singleton<CReputeMgr>::GetInstance()->FindReputes(keyword);
      this->SetPage(1);
      this->Invalidate();
      break;
    }
    }
    break;
  case UM_TAB:
    if (a) {
      int index;
      if (std::string(reinterpret_cast<const char*>(a)) == LookupMessage(MSI_REPUTE_TOTAL)) {
        index = 0;
      } else {
        UIComboBoxDefWnd* combo = this->m_groupCombo;
        index = FindComboLine(combo, reinterpret_cast<const char*>(a));
        if (index == -1) {
          break;
        }
      }

      this->m_groupCombo->Select(index);
      this->SendMsg(this->m_groupCombo, UM_COMBOBOX_SELECTED, 0, 0, 0, 0);
    }
    break;
  case UM_REFRESH_REPUTE_FILTER: {
    std::string keyword(this->m_searchEdit->Text() ? this->m_searchEdit->Text() : "");
    if (keyword.size() == 0) {
      std::string group = this->m_groupCombo->GetSelectedText();
      if (group.size() == 0) {
        break;
      }

      this->FilterByGroup(group);
    } else {
      this->m_reputes.clear();
      this->m_reputes = Singleton<CReputeMgr>::GetInstance()->FindReputes(keyword);
    }

    this->SetPage(this->m_page);
    this->Invalidate();
    break;
  }
  }

  return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
}

// OFFSET: 0x006109D0
// FUNCTION: fn_04316
void UIReputeWnd::FilterByGroup(const std::string& group) {
  this->m_reputes.clear();
  if (group == LookupMessage(MSI_REPUTE_TOTAL)) {
    this->m_reputes = Singleton<CReputeMgr>::GetInstance()->GetAllReputes();
    this->m_groupSelected = false;
    return;
  }

  this->m_reputes = Singleton<CReputeMgr>::GetInstance()->GetGroupReputes(group);
  this->m_groupSelected = true;
  std::int64_t total = 0;
  for (auto it = this->m_reputes.begin(); it != this->m_reputes.end(); ++it) {
    const ReputeInfo* info = *it;
    if (info) {
      total += info->point;
    }
  }

  this->m_totalPoints = total;
}

// OFFSET: 0x00610BE0
// FUNCTION: fn_04317
void UIReputeWnd::SetPage(unsigned int page) {
  if (this->m_reputes.empty()) {
    this->m_pageCount = 1;
  } else {
    this->m_pageCount = (this->m_reputes.size() - 1) / this->m_perPage + 1;
  }

  this->m_page = std::max(1u, std::min(this->m_pageCount, page));
  this->m_prevButton->Enable(this->m_page > 1);
  this->m_nextButton->Enable(this->m_pageCount > this->m_page);
}

// OFFSET: 0x00610C80
// FUNCTION: fn_04318
void UIReputeWnd::ClearUpdated() {
  for (unsigned int i = 0; i < this->m_perPage; ++i) {
    const unsigned int index = (this->m_page - 1) * this->m_perPage + i;
    if (index >= this->m_reputes.size()) {
      return;
    }

    const ReputeInfo* info = this->m_reputes[index];
    if (info) {
      const_cast<ReputeInfo*>(info)->updated = false;
    }
  }
}
