#include "UI/Quest/UIRecommendedQuestInfo.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Window/WindowId.h"

#include "Contents/Tables/MessageTable.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Render/Renderer.h"
#include "UI/Quest/UIRenewQuestWnd.h"
#include "UI/Text/UIStaticTextControl.h"
#include "UI/Window/UIRegisterMgr.h"
#include "UI/Window/UIWindowMgr.h"

#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <cstring>
#include <format>

// OFFSET: 0x00A58910
// FUNCTION: fn_49370
// OFFSET: 0x00A58A30
// FUNCTION: fn_16343
RecommendedQuestInfo::CUIQuestInfo::~CUIQuestInfo() = default;

// OFFSET: 0x00A58970
// FUNCTION: fn_49371
// OFFSET: 0x00A58AA0
// FUNCTION: fn_16344
CUIRecommendedQuestInfo::~CUIRecommendedQuestInfo() = default;

// OFFSET: 0x00A589C0
// FUNCTION: fn_49372
// OFFSET: 0x00A58B10
// FUNCTION: fn_16345
RecommendedQuestInfo::CUIScrollWindow::~CUIScrollWindow() = default;

// OFFSET: 0x00A568E0
// FUNCTION: fn_16321
void CUIRecommendedQuestInfo::Initialize() {
  this->m_ownsBackgroundColor = false;
  this->m_ownsBorderColor = false;
  this->m_resolveSkin = true;
  this->Resize(342, 412);
  this->Move(0, 0);
  this->OnCreate(this->geometry.width, this->geometry.height);
  this->OnInit();
}

// OFFSET: 0x00A570F0
// FUNCTION: fn_16323
void CUIRecommendedQuestInfo::OnCreate(int width, int height) {
  this->titleBar = new CUITitleBar();
  this->titleBar->SetSize(342, 17);
  this->titleBar->Move(0, 0);
  this->titleBar->SetImages(
    std::string("유저인터페이스\\basic_interface\\titlebar_left.bmp"), std::string("유저인터페이스\\basic_interface\\titlebar_mid.bmp"),
    std::string("유저인터페이스\\basic_interface\\titlebar_right.bmp")
  );
  this->AddChild(this->titleBar);

  CUIStaticText* title = new CUIStaticText();
  title->SetSize(100, 17);
  title->Move(18, 0);
  title->SetText("QUEST");
  title->SetFitText(0);
  title->SetAlign(TA_LEFT, TA_CENTER);
  title->SetFont(std::string("Gulim"));
  title->SetFontHeight(13);
  title->SetBold(0);
  title->SetColor(0);
  title->SetShadow(0, 0xFFFFFF);
  title->SetOutline(0, 0xFFFFFF);
  CUITitleBar* titleBar = this->titleBar;
  titleBar->titleText = title;
  titleBar->AddChild(title);

  CUIImageButton* firstButton = new CUIImageButton();
  firstButton->SetSize(11, 11);
  firstButton->Move(3, 3);
  firstButton->SetOnClick([this]() { this->OnFirstAction(); });
  firstButton->disabled = 0;
  firstButton->Invalidate();
  firstButton->SetImages(
    std::string("유저인터페이스\\basic_interface\\sys_base_off.bmp"), std::string("유저인터페이스\\basic_interface\\sys_base_on.bmp"),
    std::string("유저인터페이스\\basic_interface\\sys_base_on.bmp"), std::string("유저인터페이스\\basic_interface\\sys_base_off.bmp")
  );
  this->titleBar->AddChild(firstButton);

  this->background = new CUIStaticImage();
  this->background->SetSize(342, 395);
  this->background->Move(0, 17);
  this->background->SetImage(std::string("유저인터페이스\\Renew_QuestUI\\bg_detail_recommended.bmp"));
  this->AddChild(this->background);

  this->titleText = new CUIStaticText();
  this->titleText->SetSize(342, 12);
  this->titleText->Move(0, 39);
  this->titleText->SetText("");
  this->titleText->SetFitText(0);
  this->titleText->SetAlign(TA_CENTER, TA_TOP);
  this->titleText->SetFont(std::string("Gulim"));
  this->titleText->SetFontHeight(12);
  this->titleText->SetBold(1);
  this->titleText->SetColor(0x55321D);
  this->titleText->SetShadow(0, 0xFFFFFF);
  this->titleText->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->titleText);

  this->scrollWindow = new RecommendedQuestInfo::CUIScrollWindow();
  this->scrollWindow->SetSize(342, 322);
  this->scrollWindow->Move(0, 62);
  this->AddChild(this->scrollWindow);

  this->closeButton = new CUIImageButton();
  this->closeButton->SetSize(42, 20);
  this->closeButton->Move(288, 388);
  this->closeButton->SetOnClick([this]() { this->OnClose(); });
  CUIImageButton* closeButton = this->closeButton;
  closeButton->disabled = 0;
  closeButton->Invalidate();
  this->closeButton->SetImages(
    std::string("유저인터페이스\\basic_interface\\btn_close.bmp"), std::string("유저인터페이스\\basic_interface\\btn_close_b.bmp"),
    std::string("유저인터페이스\\basic_interface\\btn_close_a.bmp"), std::string("유저인터페이스\\basic_interface\\btn_close.bmp")
  );
  this->AddChild(this->closeButton);
}

// OFFSET: 0x00A58BA0
// FUNCTION: fn_16346
void CUIRecommendedQuestInfo::OnFirstAction() {
}

// OFFSET: 0x00A58BB0
// FUNCTION: fn_45469
void CUIRecommendedQuestInfo::OnClose() {
  g_windowMgr.CloseWindow(WID_RECOMMENDEDQUESTINFO);
}

// OFFSET: 0x00A58BE0
// FUNCTION: fn_16349
void CUIRecommendedQuestInfo::OnInit() {
  this->titleBar->SetTitle(LookupMessage(MSI_RENEW_QUEST_TITLE));
  UIWindow* window = g_windowMgr.LookupWindow(WID_RENEWQUESTUI);
  if (window) {
    this->Move(window->geometry.x + window->geometry.width, window->geometry.y);
  } else {
    this->Move((g_renderer->viewport.width - this->geometry.width) / 2, (g_renderer->viewport.height - this->geometry.height) / 2);
  }
}

namespace RecommendedQuestInfo {

// OFFSET: 0x00A58BC0
// FUNCTION: fn_16347
void CUIQuestInfo::Paint() {
  this->ClearSurface(0xFFFF00FF);
}

// OFFSET: 0x00A58BD0
// FUNCTION: fn_16348
void CUIQuestInfo::OnInit() {
}

// OFFSET: 0x00A569F0
// FUNCTION: fn_16322
void CUIQuestInfo::OnCreate(int width, int height) {
  this->textViewer = new CUITextViewer();
  this->textViewer->SetSize(300, 150);
  this->textViewer->Move(0, 0);
  this->textViewer->SetTextOffset(0, 0);
  this->textViewer->SetFont("Gulim");
  this->textViewer->SetFontHeight(12);
  this->textViewer->SetBold(0);
  this->textViewer->SetTextColor(0);
  this->textViewer->SetOutline(0, 0xFFFFFF);
  this->textViewer->SetLineSpacing(6);
  this->textViewer->SetBackgroundColor(0xFFFF00FF);
  this->textViewer->SetPadding(0, 0, 0, 0);
  this->textViewer->SetScrollBarSize(7, 150);
  this->textViewer->SetScrollStep(15);
  this->textViewer->SetScrollBarButtonImages(
    "유저인터페이스\\Renew_QuestUI\\bt_scrollbar_arrow_upper.bmp", "유저인터페이스\\Renew_QuestUI\\bt_scrollbar_arrow_down.bmp"
  );
  this->textViewer->SetScrollBarBackground("");
  this->textViewer->SetScrollBarThumbImages(
    "유저인터페이스\\Renew_QuestUI\\bt_scrollBar_up.bmp", "유저인터페이스\\Renew_QuestUI\\bt_scrollBar_mid.bmp",
    "유저인터페이스\\Renew_QuestUI\\bt_scrollBar_down.bmp"
  );
  this->AddChild(this->textViewer);
}

// OFFSET: 0x00A56930
// FUNCTION: fn_46598
inline CUIQuestInfo* CUIScrollWindow::CreateQuestInfo() {
  CUIQuestInfo* info = new CUIQuestInfo();
  info->SetSize(300, 150);
  this->AddChild(info);
  this->questInfos.push_back(info);
  return info;
}

// OFFSET: 0x00A57EF0
// FUNCTION: fn_16324
void CUIScrollWindow::OnCreate(int width, int height) {
  this->background = new CUIStaticImage();
  this->background->SetSize(336, 318);
  this->background->Move(3, 2);
  this->background->SetImage("");
  this->AddChild(this->background);

  this->topImage = new CUIStaticImage();
  this->topImage->SetSize(324, 138);
  this->topImage->Move(9, 8);
  this->topImage->SetImage("유저인터페이스\\Renew_QuestUI\\bg_quest01.png");
  this->AddChild(this->topImage);

  this->bottomImage = new CUIStaticImage();
  this->bottomImage->SetSize(208, 92);
  this->bottomImage->Move(9, 221);
  this->bottomImage->SetImage("유저인터페이스\\Renew_QuestUI\\bg_quest02.png");
  this->AddChild(this->bottomImage);

  for (int count = 3; count != 0; --count) {
    this->CreateQuestInfo();
  }

  this->questInfos[0]->Resize(306, 120);
  this->questInfos[0]->Move(18, 17);
  this->questInfos[0]->textViewer->Resize(306, 120);
  this->questInfos[0]->textViewer->SetScrollBarSize(7, 120);

  this->questInfos[1]->Resize(213, 60);
  this->questInfos[1]->Move(16, 153);
  this->questInfos[1]->textViewer->Resize(213, 60);
  this->questInfos[1]->textViewer->SetTextOffset(0, 6);
  this->questInfos[1]->textViewer->SetBold(true);
  this->questInfos[1]->textViewer->SetTextColor(0x2A2A2A);
  this->questInfos[1]->textViewer->SetOutline(true, 0xFFFFFF);
  this->questInfos[1]->textViewer->SetScrollBarSize(7, 60);

  this->questInfos[2]->Resize(182, 76);
  this->questInfos[2]->Move(22, 229);
  this->questInfos[2]->textViewer->Resize(182, 76);
  this->questInfos[2]->textViewer->SetScrollBarSize(7, 76);
}

// OFFSET: 0x00A58C70
// FUNCTION: fn_16350
void CUIScrollWindow::OnInit() {
  this->npcSprite = new UINpcSprWnd();
  this->npcSprite->SetSize(75, 145);
  this->npcSprite->Show(WINDOW_HIDDEN);
  this->AddChild(this->npcSprite);
}

}

namespace RecommendedQuestInfo {

// OFFSET: 0x00A58640
// FUNCTION: fn_16339
CUIQuestInfo::CUIQuestInfo() : CUIControl(), textViewer(nullptr) {
}

// OFFSET: 0x00A587C0
// FUNCTION: fn_16341
CUIScrollWindow::CUIScrollWindow()
    : CUIControl(), background(nullptr), topImage(nullptr), bottomImage(nullptr), questInfos(), npcSprite(nullptr) {
}

}

// OFFSET: 0x00A586C0
// FUNCTION: fn_16340
CUIRecommendedQuestInfo::CUIRecommendedQuestInfo()
    : titleBar(nullptr), background(nullptr), titleText(nullptr), scrollWindow(nullptr), closeButton(nullptr) {
}

// OFFSET: 0x00A56860
// FUNCTION: fn_16320
CUIFrameWnd* CreateRecommendedQuestInfo() {
  return new CUIRecommendedQuestInfo();
}

struct UIRegistration {
  // INLINED
  __forceinline UIRegistration(int id, std::function<CUIFrameWnd*()> factory) {
    Singleton<CUIRegisterMgr>::GetInstance()->Register(id, factory);
  }
};

// OFFSET: 0x004985B0
// FUNCTION: fn_45553
static UIRegistration s_recommendedQuestRegistered(10010, CreateRecommendedQuestInfo);

// INLINED
static void SetCaption(CUIRecommendedQuestInfo* window, const RenewQuestRecommendedInfo& quest) {
  window->titleText->SetText(quest.m_title);
}

// OFFSET: 0x00A58E00
// FUNCTION: fn_16351
void CUIRecommendedQuestInfo::SetQuest(unsigned long questId) {
  const auto& quests = g_renewQuestMgr->m_recommendedQuests;
  const auto found = quests.find(questId);
  const unsigned int selectedQuestId = questId;
  if (found != quests.end()) {
    SetCaption(this, found->second);
    this->scrollWindow->SetQuest(selectedQuestId);
  }
}

namespace RecommendedQuestInfo {

// OFFSET: 0x00A58D10
// FUNCTION: fn_46599
inline void CUIScrollWindow::SetQuestNpc(const std::string& sprite, const std::string& map, int x, int y) {
  if (sprite.size() == 0) {
    this->npcSprite->Show(WINDOW_HIDDEN);
    return;
  }

  this->npcSprite->SetSprite(75, 145, sprite);
  if (map.size() != 0) {
    this->npcSprite->SetDestination(map, x, y);
  }
  this->npcSprite->Move(this->geometry.width - this->npcSprite->geometry.width - 40, this->geometry.height - this->npcSprite->geometry.height - 10);
  this->npcSprite->Show(WINDOW_VISIBLE);
}

// OFFSET: 0x00A58E80
// FUNCTION: fn_16352
void CUIScrollWindow::SetQuest(unsigned long questId) {
  for (CUIQuestInfo* info : this->questInfos) {
    info->textViewer->Clear();
  }

  const auto& quests = g_renewQuestMgr->m_recommendedQuests;
  const auto& found = quests.find(questId);
  if (found != quests.end()) {
    const RenewQuestRecommendedInfo& quest = found->second;
    this->background->SetImage("유저인터페이스\\renew_questui\\" + quest.backgroundImage);

    for (std::size_t i = 0; i < std::min<std::size_t>(this->questInfos.size(), 3); ++i) {
      for (std::string line : quest.m_descriptions[i]) {
        this->questInfos[i]->textViewer->AddLine(line);
      }
    }

    this->SetQuestNpc(quest.npcSprite, quest.destinationMap, quest.destinationX, quest.destinationY);
  } else {
    std::string text = std::format("Not found Quest Info = %lu", static_cast<unsigned long>(questId));
    g_windowMgr.Confirm(text.c_str(), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
  }
}

}
