#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Render/DeviceContext/DCSurface.h"
#include "UI/Quest/UIRenewQuestUI.h"
#include "UI/Quest/UIRenewQuestWnd.h"

#include "Client/Application/ApplicationWindow.h"
#include "Client/Replay/Replay.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Renderer.h"
#include "Render/Text/TextContext.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/SpritePixels.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Text/UITagTextViewer.h"
#include "UI/Buttons/UIStaticBitmap.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Window/UITab.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/ActiveQuestPacket.h"
#include "Network/Packets/PacketId.h"
#include "UI/Quest/UIQuestDisplay.h"
#include "UI/Lists/UIScrollBar.h"
#include <cstddef>
#include <cstring>

namespace {
enum RenewQuestRefreshType : int {
  RENEW_QUEST_REFRESH_ALL = 0,
  RENEW_QUEST_REFRESH_ONGOING = 1,
  RENEW_QUEST_REFRESH_RECOMMENDED = 2,
};

enum RenewQuestTab : int {
  RENEW_QUEST_TAB_ACTIVE = 0,
  RENEW_QUEST_TAB_RECOMMENDED = 1,
  RENEW_QUEST_TAB_INACTIVE = 2,
  RENEW_QUEST_TAB_COOLDOWN = 3,
};
}

// GLOBAL: gl_25172
bool g_renewQuestTitlesPending = true;

// OFFSET: 0x007F9070
// FUNCTION: fn_09931
UINpcSprWnd::UINpcSprWnd()
    : UIWindow(0), m_mapName(), m_action(nullptr), m_sprite(nullptr), m_destinationX(0), m_destinationY(0) {
  this->m_mapName.clear();
}

// OFFSET: 0x007F9130
// FUNCTION: fn_49268
// OFFSET: 0x007F91B0
// FUNCTION: fn_09932
UINpcSprWnd::~UINpcSprWnd() {
  this->m_mapName.clear();
}

// OFFSET: 0x007F9240
// FUNCTION: fn_09933
void UINpcSprWnd::SetSprite(int width, int height, std::string name) {
  std::string path = "npc\\" + name + ".act";
  if (ResourceMgr::Instance().Exists(path.c_str())) {
    this->m_action = static_cast<CActRes*>(ResourceMgr::Instance().Load(path.c_str()));
  }

  path = "npc\\" + name + ".spr";
  if (ResourceMgr::Instance().Exists(path.c_str())) {
    this->m_sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(path.c_str()));
  }

  if (this->m_action && this->m_sprite) {
    const ActionFrame& frame = this->m_action->Frame(0, 0);
    for (int index = 0; index < frame.cellCount; ++index) {
      const SpriteFrameCell& cell = frame.Cell(index);
      if (cell.image != -1) {
        const SpriteRleImage* image = this->m_sprite->images[cell.imageType][cell.image];
        width = image->width;
        height = image->height;
        break;
      }
    }
  }

  this->SetSize(width, height);
}

// OFFSET: 0x007F95D0
// FUNCTION: fn_09934
void UINpcSprWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
  if (this->parent) {
    this->parent->Invalidate();
  }

  if (this->m_action && this->m_sprite) {
    const ActionFrame& frame = this->m_action->Frame(0, 0);
    const std::uint32_t* palette = this->m_sprite->palette;
    SpriteAtlasRecord record{};
    for (int index = 0; index < frame.cellCount; ++index) {
      const SpriteFrameCell& cell = frame.Cell(index);
      if (cell.image == -1) {
        continue;
      }

      record.v0 = 0.0f;
      record.u0 = 0.0f;
      const SpriteRleImage* image = this->m_sprite->images[cell.imageType][cell.image];
      CTexture* texture;
      if (cell.imageType == 0) {
        texture = g_renderer->atlas.Find(image, palette, record);
        if (!texture) {
          texture = g_renderer->atlas.Insert(image, palette, record);
        }
      } else {
        texture = image->surface;
      }

      if (image->width != this->geometry.width || image->height != this->geometry.height) {
        this->Resize(image->width, image->height);
      }

      this->geometry.surface->DrawSurface(
        0, 0, texture, static_cast<int>(record.u0 * 256.0f), static_cast<int>(record.v0 * 256.0f), image->width, image->height, cell.mirrored, 1, 1, 0
      );
    }
  }
}

// OFFSET: 0x007F9770
// FUNCTION: fn_09935
void UINpcSprWnd::OnLBtnUp(int, int) {
  if (this->m_mapName.size() != 0) {
    g_navigationManager.StartNavigation(this->m_mapName, NAVIGATION_TARGET_CELL, 5, false, this->m_destinationX, this->m_destinationY, 1002);
  }
}

// OFFSET: 0x007F97F0
// FUNCTION: fn_09936
void UINpcSprWnd::ResetCursor(int, int) {
  g_modeMgr.currentMode->SetCursorAction(CURSOR_ACTION_BUTTON);
}

// OFFSET: 0x007F9800
// FUNCTION: fn_09937
int UINpcSprWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  return 0;
}

// OFFSET: 0x007F9820
// FUNCTION: fn_09938
void UINpcSprWnd::SetDestination(std::string mapName, int x, int y) {
  this->m_mapName = mapName;
  this->m_destinationX = x;
  this->m_destinationY = y;
}

// OFFSET: 0x007F9A70
// FUNCTION: fn_09940
UIOngoingQuestScrollWnd::UIOngoingQuestScrollWnd(int width, int height)
    : UIScrollWnd(width, height, 0), m_questId(0), m_lineHeight(18) {
  this->m_huntTexts.clear();
  static_cast<UIWindow*>(this)->OnCreate(width, height);
}

// OFFSET: 0x007F9B40
// FUNCTION: fn_51293
UIOngoingQuestScrollWnd::~UIOngoingQuestScrollWnd() = default;

// OFFSET: 0x007F9C20
// FUNCTION: fn_52197
void UIOngoingQuestScrollWnd::Create(int width, int height) {
  this->OnCreate(width, height);
}

// OFFSET: 0x007F9C30
// FUNCTION: fn_09942
void Nullsub254() {}

// OFFSET: 0x007F9C40
// FUNCTION: fn_09943
void UIOngoingQuestScrollWnd::OnCreate(int, int) {
  this->scrollBarWidth = 9;
}

// OFFSET: 0x007F9C50
// FUNCTION: fn_09944
void UIOngoingQuestScrollWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
  if (this->parent) {
    this->parent->Invalidate();
  }
}

// OFFSET: 0x007F9C70
// FUNCTION: fn_09945
void UIOngoingQuestScrollWnd::OnWheel(int delta) {
  if (this->wheelScroll == 1) {
    if (delta < 0) {
      this->SendMsg(this->scrollBar, UM_SCROLLVERT, 15, 0, 0, 0);
      return;
    }
    this->SendMsg(this->scrollBar, UM_SCROLLVERT, -15, 0, 0, 0);
  }
}

// OFFSET: 0x007F9CB0
// FUNCTION: fn_09946
void UIOngoingQuestScrollWnd::RefreshHuntTexts() {
  CRenewQuestMgr* manager = g_renewQuestMgr;
  const RenewQuestOngoingInfo& quest = manager->GetOngoingQuest(this->m_questId);
  TextContext context(*this->geometry.surface);
  context.SetFont(0, 12, 1, 0);

  for (int index = 0; index < quest.m_huntCount; ++index) {
    std::string text;
    if (quest.m_huntMobId[index] != 31999) {
      const char* name = quest.m_huntName[index];
      if (-1 >= quest.m_huntMinLevel[index] || -1 >= quest.m_huntMaxLevel[index] || (0 == quest.m_huntMinLevel[index] && 0 == quest.m_huntMaxLevel[index])) {
        text = static_cast<const std::string&>(FormatOwnedString("%s", name));
      } else if (0 == quest.m_huntMinLevel[index] && 0 != quest.m_huntMaxLevel[index]) {
        text = static_cast<const std::string&>(FormatOwnedString("%s Lv.%d▼", name, quest.m_huntMaxLevel[index]));
      } else if (0 != quest.m_huntMinLevel[index] && 0 == quest.m_huntMaxLevel[index]) {
        text = static_cast<const std::string&>(FormatOwnedString("%s Lv.%d▲", name, quest.m_huntMinLevel[index]));
      } else {
        text = static_cast<const std::string&>(FormatOwnedString("%s Lv.%d~Lv.%d", name, quest.m_huntMinLevel[index], quest.m_huntMaxLevel[index]));
      }
    } else {
      const int maxLevel = quest.m_huntMaxLevel[index];
      const int minLevel = quest.m_huntMinLevel[index];
      manager = g_renewQuestMgr;
      text = static_cast<const std::string&>(
        manager->GetMonsterConditionText(quest.m_huntConditionFlags[index], minLevel, maxLevel));
    }

    if (quest.m_huntMaxCount[index] > 0) {
      if (quest.m_huntKillCount[index] != quest.m_huntMaxCount[index]) {
        text = static_cast<const std::string&>(FormatOwnedString("%s ( %d / %d )", text.c_str(), quest.m_huntKillCount[index], quest.m_huntMaxCount[index]));
      } else {
        text = static_cast<const std::string&>(FormatOwnedString("%s ( %s )", text.c_str(), LookupMessage(MSI_COMPLETE_HUNTING_QUEST)));
      }
    }

    SIZE size;
    context.Measure(text.c_str(), static_cast<int>(text.size()), &size);
    this->m_huntTexts[index]->Resize(size.cx + 4, 14);
    this->m_huntTexts[index]->SetText(text.c_str(), 0);
  }

  this->Invalidate();
}

// OFFSET: 0x007FA100
// FUNCTION: fn_09947
int UIOngoingQuestScrollWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2,
                                     std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
    case UM_COMMAND:
      if (argument1 == ID_CLOSE) {
        g_windowMgr.CloseWindow(WID_RENEWDETAILQUESTINFOWND);
      }
      break;
    case UM_REFRESHITEM:
      this->RefreshHuntTexts();
      break;
  }

  return UIScrollWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x007FA150
// FUNCTION: fn_09948
void UIOngoingQuestScrollWnd::SetQuest(unsigned long questId) {
  const RenewQuestOngoingInfo& quest = g_renewQuestMgr->GetOngoingQuest(questId);
  this->Clear();
  this->horizontalBar = nullptr;
  this->scrollBar = nullptr;
  this->m_huntTexts.clear();
  this->m_questId = questId;
  TextContext context(*this->geometry.surface);
  SIZE size;

  UIStaticBitmap* bitmap = new UIStaticBitmap();
  bitmap->SetBitmap("유저인터페이스\\renew_questui\\img_poring.bmp");
  bitmap->SetSize(bitmap->geometry.width, bitmap->geometry.height);
  bitmap->Move(9, 9);
  this->AddScrollChild(bitmap);

  UIStaticText* label = new UIStaticText();
  context.SetFont(0, 12, 1, 0);
  context.Measure(LookupMessage(MSI_RENEW_QUEST_DETAIL_DESCRIPTION), static_cast<int>(std::strlen(LookupMessage(MSI_RENEW_QUEST_DETAIL_DESCRIPTION))), &size);
  label->SetSize(size.cx + 4, 12);
  const char* expText = LookupMessage(MSI_RENEW_QUEST_DETAIL_DESCRIPTION);
  label->SetText(expText, 0);
  label->Move(24, 9);
  this->AddScrollChild(label);

  UITagTextViewer* viewer = new UITagTextViewer();
  viewer->SetSize(290, 200);
  viewer->Move(32, 30);
  viewer->m_font = {0x38302E, 12, false, false};
  this->AddScrollChild(viewer);

  int height;
  if (quest.m_descriptions.empty()) {
    height = this->m_lineHeight;
  } else {
    for (unsigned int index = 0; index < quest.m_descriptions.size(); ++index) {
      viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>((quest.m_descriptions.begin() + index)->c_str()), 0, 0, 0);
    }
    height = viewer->ContentHeight();
  }
  viewer->Resize(290, height);
  int y = height + 30 + this->m_lineHeight;

  bitmap = new UIStaticBitmap();
  bitmap->SetBitmap("유저인터페이스\\renew_questui\\img_line.bmp");
  bitmap->SetSize(bitmap->geometry.width, bitmap->geometry.height);
  bitmap->Move(-1, y);
  this->AddScrollChild(bitmap);
  y += bitmap->geometry.height + 8;

  bitmap = new UIStaticBitmap();
  bitmap->SetBitmap("유저인터페이스\\renew_questui\\img_poring.bmp");
  bitmap->SetSize(bitmap->geometry.width, bitmap->geometry.height);
  bitmap->Move(9, y);
  this->AddScrollChild(bitmap);

  label = new UIStaticText();
  context.Measure(LookupMessage(MSI_RENEW_QUEST_DETAIL_MONSTER), static_cast<int>(std::strlen(LookupMessage(MSI_RENEW_QUEST_DETAIL_MONSTER))), &size);
  label->SetSize(size.cx + 4, 12);
  const char* jobExpText = LookupMessage(MSI_RENEW_QUEST_DETAIL_MONSTER);
  label->SetText(jobExpText, 0);
  label->Move(24, y);
  this->AddScrollChild(label);
  y += 22;

  for (int index = 0; index < quest.m_huntCount; ++index) {
    UIStaticText* hunt = new UIStaticText();
    hunt->SetSize(10, 14);
    hunt->Move(32, y);
    this->AddScrollChild(hunt);
    this->m_huntTexts.push_back(hunt);
    y += 17;
  }
  this->RefreshHuntTexts();

  bitmap = new UIStaticBitmap();
  bitmap->SetBitmap("유저인터페이스\\renew_questui\\img_line.bmp");
  bitmap->SetSize(bitmap->geometry.width, bitmap->geometry.height);
  bitmap->Move(-1, y);
  this->AddScrollChild(bitmap);
  y += bitmap->geometry.height + 8;

  if (!quest.npcSprite.empty()) {
    UINpcSprWnd* npc = new UINpcSprWnd();
    npc->SetSprite(75, 145, quest.npcSprite);
    npc->Move(this->geometry.width - npc->geometry.width - 30, y);
    if (!quest.destinationMap.empty()) {
      npc->SetDestination(quest.destinationMap, quest.destinationX, quest.destinationY);
    }
    this->AddScrollChild(npc);
  }

  bitmap = new UIStaticBitmap();
  bitmap->SetBitmap("유저인터페이스\\renew_questui\\img_poring.bmp");
  bitmap->SetSize(bitmap->geometry.width, bitmap->geometry.height);
  bitmap->Move(9, y);
  this->AddScrollChild(bitmap);

  label = new UIStaticText();
  context.Measure(LookupMessage(MSI_RENEW_QUEST_DETAIL_REWARD), static_cast<int>(std::strlen(LookupMessage(MSI_RENEW_QUEST_DETAIL_REWARD))), &size);
  label->SetSize(size.cx + 4, 12);
  const char* itemText = LookupMessage(MSI_RENEW_QUEST_DETAIL_REWARD);
  label->SetText(itemText, 0);
  label->Move(24, y);
  this->AddScrollChild(label);
  y += 22;

  label = new UIStaticText();
  context.Measure(LookupMessage(MSI_RENEW_QUEST_DETAIL_EXP), static_cast<int>(std::strlen(LookupMessage(MSI_RENEW_QUEST_DETAIL_EXP))), &size);
  label->SetSize(size.cx + 4, 12);
  const char* baseRewardText = LookupMessage(MSI_RENEW_QUEST_DETAIL_EXP);
  label->SetText(baseRewardText, 0);
  label->Move(32, y);
  this->AddScrollChild(label);

  label = new UIStaticText();
  context.Measure(quest.baseExpReward.c_str(), static_cast<int>(quest.baseExpReward.size()), &size);
  label->SetSize(size.cx + 4, 12);
  label->SetText(quest.baseExpReward.c_str(), 0);
  label->SetColor(29, 85, 160);
  label->Move(109, y);
  this->AddScrollChild(label);
  y += 20;

  label = new UIStaticText();
  context.Measure(LookupMessage(MSI_RENEW_QUEST_DETAIL_JEXP), static_cast<int>(std::strlen(LookupMessage(MSI_RENEW_QUEST_DETAIL_JEXP))), &size);
  label->SetSize(size.cx + 4, 12);
  const char* jobRewardText = LookupMessage(MSI_RENEW_QUEST_DETAIL_JEXP);
  label->SetText(jobRewardText, 0);
  label->Move(32, y);
  this->AddScrollChild(label);

  label = new UIStaticText();
  context.Measure(quest.jobExpReward.c_str(), static_cast<int>(quest.jobExpReward.size()), &size);
  label->SetSize(size.cx + 4, 12);
  label->SetText(quest.jobExpReward.c_str(), 0);
  label->SetColor(29, 85, 160);
  label->Move(109, y);
  this->AddScrollChild(label);
  y += 20;

  label = new UIStaticText();
  context.Measure(LookupMessage(MSI_RENEW_QUEST_DETAIL_ITEM), static_cast<int>(std::strlen(LookupMessage(MSI_RENEW_QUEST_DETAIL_ITEM))), &size);
  label->SetSize(size.cx + 4, 12);
  const char* itemRewardText = LookupMessage(MSI_RENEW_QUEST_DETAIL_ITEM);
  label->SetText(itemRewardText, 0);
  label->Move(32, y);
  this->AddScrollChild(label);

  for (unsigned int index = 0; index < quest.m_rewards.size(); ++index) {
    UIStaticBitmap* icon = new UIStaticBitmap();
    icon->SetBitmap("유저인터페이스\\renew_questui\\img_questIocn.bmp");
    icon->SetSize(icon->geometry.width, icon->geometry.height);
    icon->Move(109, y);
    this->AddScrollChild(icon);
    const int rowHeight = icon->geometry.height;

    if (quest.m_rewards[index].first != 0) {
      const ITEM_DESC& description = FindItemDescription(quest.m_rewards[index].first);
      const std::string path = FormatOwnedString("유저인터페이스\\item\\%s.bmp", description.identifiedResource ? description.identifiedResource : "사과");
      UIStaticBitmap* item = new UIStaticBitmap();
      item->SetBitmap(path.c_str());
      item->SetSize(item->geometry.width, item->geometry.height);
      item->Move(116, y + 7);
      this->AddScrollChild(item);

      UIStaticText* name = new UIStaticText();
      context.Measure(description.identifiedName, static_cast<int>(std::strlen(description.identifiedName)), &size);
      name->SetSize(size.cx + 4, 12);
      name->SetText(description.identifiedName, 0);
      name->SetColor(0, 0, 0);
      name->Move(154, y + 5);
      this->AddScrollChild(name);

      UIStaticText* count = new UIStaticText();
      const std::string countText = FormatOwnedString(LookupMessage(MSI_EA), quest.m_rewards[index].second);
      context.Measure(countText.c_str(), static_cast<int>(countText.size()), &size);
      count->SetSize(size.cx + 4, 12);
      count->SetText(countText.c_str(), 0);
      count->SetColor(29, 85, 160);
      count->Move(154, y + 20);
      this->AddScrollChild(count);
      y += rowHeight + 3;
    }
  }

  this->horizontalBar = new UIScrollBar();
  this->horizontalBar->Configure(0, this->geometry.height - this->scrollBarHeight, SCROLLBAR_HORIZONTAL, this->geometry.width - this->scrollBarWidth);
  this->AddChild(this->horizontalBar);
  this->scrollBar = new UIRenewQuestScrollBar();
  this->scrollBar->Configure(this->geometry.width - this->scrollBarWidth, 0, SCROLLBAR_VERTICAL, this->geometry.height - this->scrollBarHeight);
  this->AddChild(this->scrollBar);
  this->UpdateScrollRange();
  this->Invalidate();
}

// OFFSET: 0x007FAF70
// FUNCTION: fn_09949
UIRecommededQuestScrollWnd::UIRecommededQuestScrollWnd(int width, int height)
    : UIScrollWnd(width, height, 0), m_questId(0), m_lineHeight(14) {
  this->OnCreate(width, height);
}

// OFFSET: 0x007FAFF0
// FUNCTION: fn_48532
UIRecommededQuestScrollWnd::~UIRecommededQuestScrollWnd() = default;

// OFFSET: 0x007FB0B0
// FUNCTION: fn_52200
void UIRecommededQuestScrollWnd::Create(int width, int height) {
  this->OnCreate(width, height);
}

// OFFSET: 0x007FB0C0
// FUNCTION: fn_09951
void Nullsub255() {}

// OFFSET: 0x007FB0D0
// FUNCTION: fn_09952
void UIRecommededQuestScrollWnd::OnCreate(int, int) {
  this->scrollBarWidth = 9;
}

// OFFSET: 0x007FB0E0
// FUNCTION: fn_09953
void UIRecommededQuestScrollWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
  if (this->parent) {
    this->parent->Invalidate();
  }
}

// OFFSET: 0x007FB100
// FUNCTION: fn_09954
void UIRecommededQuestScrollWnd::OnWheel(int delta) {
  if (this->wheelScroll == 1) {
    if (delta < 0) {
      this->SendMsg(this->scrollBar, UM_SCROLLVERT, 15, 0, 0, 0);
      return;
    }
    this->SendMsg(this->scrollBar, UM_SCROLLVERT, -15, 0, 0, 0);
  }
}

// OFFSET: 0x007FB140
// FUNCTION: fn_09955
int UIRecommededQuestScrollWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2,
                                        std::intptr_t argument3, std::intptr_t argument4) {
  if (message == UM_COMMAND && argument1 == ID_CLOSE) {
    g_windowMgr.CloseWindow(WID_RENEWDETAILQUESTINFOWND);
  }

  return UIScrollWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// INLINED
static void SetViewerBackground(UITagTextViewer* viewer, std::uint32_t color) {
  viewer->m_backgroundColor = color;
  viewer->Invalidate();
}

// INLINED
static int RightAligned(const UIWindow* parent, const UIWindow* child, int margin) {
  return parent->geometry.width - child->geometry.width - margin;
}

// INLINED
static int BottomAligned(const UIWindow* parent, const UIWindow* child, int margin) {
  return parent->geometry.height - child->geometry.height - margin;
}

// OFFSET: 0x007FB190
// FUNCTION: fn_09956
void UIRecommededQuestScrollWnd::SetQuest(unsigned long questId) {
  const RenewQuestRecommendedInfo& quest = g_renewQuestMgr->GetRecommendedQuest(questId);
  this->Clear();
  this->horizontalBar = nullptr;
  this->scrollBar = nullptr;
  this->m_questId = questId;

  UITagTextViewer* viewers[3];
  viewers[0] = new UITagTextViewer();
  viewers[0]->SetSize(306, 121);
  viewers[0]->Move(18, 12);
  SetViewerBackground(viewers[0], 0xFFFF00FF);
  this->AddScrollChild(viewers[0]);

  viewers[1] = new UITagTextViewer();
  viewers[1]->SetSize(213, 60);
  viewers[1]->Move(16, 157);
  SetViewerBackground(viewers[1], 0xFFFF00FF);
  viewers[1]->m_font = {0x2A2A2A, 12, true, false};
  viewers[1]->m_outlined = 1;
  viewers[1]->m_outlineColor = 0xFFFFFF;
  viewers[1]->m_lineSpacing = 4;
  this->AddScrollChild(viewers[1]);

  viewers[2] = new UITagTextViewer();
  viewers[2]->SetSize(199, 83);
  viewers[2]->Move(18, 225);
  SetViewerBackground(viewers[2], 0xFFFF00FF);
  this->AddScrollChild(viewers[2]);

  for (int index = 0; index < 3; ++index) {
    for (auto it = quest.m_descriptions[index].begin(); it != quest.m_descriptions[index].end(); ++it) {
      viewers[index]->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(it->c_str()), 0, 0, 0);
    }
  }

  if (!quest.npcSprite.empty()) {
    UINpcSprWnd* npc = new UINpcSprWnd();
    npc->SetSprite(75, 145, quest.npcSprite);
    npc->Move(RightAligned(this, npc, 40), BottomAligned(this, npc, 10));
    if (!quest.destinationMap.empty()) {
      npc->SetDestination(quest.destinationMap, quest.destinationX, quest.destinationY);
    }
    this->AddScrollChild(npc);
  }

  this->Invalidate();
}

// OFFSET: 0x007FB4D0
// FUNCTION: fn_09957
UIRenewDetailQuestInfoWnd::UIRenewDetailQuestInfoWnd()
    : UIFrameWnd(0), m_ongoingWnd(nullptr), m_recommendedWnd(nullptr), m_questId(0), m_timeText(""), m_imageName(""),
      m_recommended(false) {
}

// OFFSET: 0x007FB5C0
// FUNCTION: fn_49349
// OFFSET: 0x007FB630
// FUNCTION: fn_09958
UIRenewDetailQuestInfoWnd::~UIRenewDetailQuestInfoWnd() = default;

// OFFSET: 0x007FB6C0
// FUNCTION: fn_09959
void UIRenewDetailQuestInfoWnd::OnCreate(int, int) {
  this->m_ongoingWnd = new UIOngoingQuestScrollWnd(342, 322);
  this->m_ongoingWnd->Move(0, 62);
  this->AddChild(this->m_ongoingWnd);

  this->m_recommendedWnd = new UIRecommededQuestScrollWnd(342, 322);
  this->m_recommendedWnd->Move(0, 62);
  this->AddChild(this->m_recommendedWnd);

  this->m_closeButton = new UIBitmapButton();
  this->m_closeButton->SetBitmap("유저인터페이스\\basic_interface\\btn_close.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_closeButton->SetBitmap("유저인터페이스\\basic_interface\\btn_close_a.bmp", BUTTON_STATE_HOVER, 0);
  this->m_closeButton->SetBitmap("유저인터페이스\\basic_interface\\btn_close_b.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_closeButton->SetSize(this->m_closeButton->BitmapWidth(), this->m_closeButton->BitmapHeight());
  this->m_closeButton->Move(288, 388);
  this->m_closeButton->SetId(ID_CLOSE);
  this->AddChild(this->m_closeButton);
}

// OFFSET: 0x007FB860
// FUNCTION: fn_09960
void UIRenewDetailQuestInfoWnd::Paint() {
  this->ClearSurface(0xFFFFFFFF);
  if (this->m_recommended) {
    this->DrawPanelBackground(0, 0, "유저인터페이스\\renew_questui\\bg_questSub2.bmp");
    this->DrawCenteredText(
      this->geometry.width >> 1, 39, g_renewQuestMgr->GetRecommendedQuest(this->m_questId).m_title.c_str(),
      static_cast<int>(g_renewQuestMgr->GetRecommendedQuest(this->m_questId).m_title.size()), 0, 12, 0x55321D, 1
    );
    if (!this->m_imageName.empty()) {
      this->DrawBitmap(3, 64, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->m_imageName.c_str()))), false);
    }

    CTexture* texture = g_texMgr.Load("유저인터페이스\\renew_questui\\bg_quest01.bmp", 0, false, true, false);
    if (texture) {
      this->geometry.surface->DrawScaledSurface(9, 70, 324, 138, texture, texture->Width(), texture->Height(), 1.0f, 1.0f, 0x80FFFFFF, false, 0, 0, 0, 0);
    }

    texture = g_texMgr.Load("유저인터페이스\\renew_questui\\bg_quest02.bmp", 0, false, true, false);
    if (texture) {
      this->geometry.surface->DrawScaledSurface(9, 283, 208, 92, texture, texture->Width(), texture->Height(), 1.0f, 1.0f, 0x80FFFFFF, false, 0, 0, 0, 0);
    }
  } else {
    this->DrawPanelBackground(0, 0, "유저인터페이스\\renew_questui\\bg_questSub.bmp");
    this->DrawCenteredText(
      this->geometry.width >> 1, 39, g_renewQuestMgr->GetOngoingQuest(this->m_questId).m_title.c_str(),
      static_cast<int>(g_renewQuestMgr->GetOngoingQuest(this->m_questId).m_title.size()), 0, 12, 0x55321D, 1
    );
    this->DrawTextAt(12, 393, this->m_timeText.c_str(), 0, 0, 12, 0x161BD2, 0, 0);
  }

  this->DrawTextAt(16, 2, LookupMessage(MSI_RENEW_QUEST_TITLE), 0, 0, 13, 0, 0, 0);
}

// OFFSET: 0x007FBAD0
// FUNCTION: fn_09961
void UIRenewDetailQuestInfoWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    UIFrameWnd::OnLBtnDown(x, y);
  }
}

// OFFSET: 0x007FBAF0
// FUNCTION: fn_09962
int UIRenewDetailQuestInfoWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2,
                                       std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
    case UM_COMMAND:
      if (argument1 == ID_CLOSE) {
        g_windowMgr.CloseWindow(WID_RENEWDETAILQUESTINFOWND);
      }
      return 0;
    case UM_REFRESHITEM:
      if (this->m_recommended) {
        this->m_recommendedWnd->SendMsg(this, UM_REFRESHITEM, 0, 0, 0, 0);
      } else {
        this->m_ongoingWnd->SendMsg(this, UM_REFRESHITEM, 0, 0, 0, 0);
      }
      return 0;
    default:
      return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
}

// OFFSET: 0x007FBB70
// FUNCTION: fn_09963
void UIRenewDetailQuestInfoWnd::SetQuest(unsigned long questId, bool recommended) {
  if (questId == 0) {
    return;
  }

  this->m_recommended = recommended;
  this->m_questId = questId;
  this->m_timeText = "";
  if (recommended) {
    this->m_ongoingWnd->Show(WINDOW_HIDDEN);
    this->m_recommendedWnd->Show(WINDOW_VISIBLE);
    this->m_recommendedWnd->SetQuest(this->m_questId);
    this->m_imageName = g_renewQuestMgr->GetRecommendedQuest(questId).backgroundImage;
    if (!this->m_imageName.empty()) {
      this->m_imageName = "유저인터페이스\\renew_questui\\" + this->m_imageName;
    }
  } else {
    const RenewQuestOngoingInfo& quest = g_renewQuestMgr->GetOngoingQuest(questId);
    if (quest.m_title.empty()) {
      MessageBoxA(hWnd, FormatOwnedString("Not found Quest Info = %lu", questId).c_str(), "Error", 0);
      return;
    }

    this->m_recommendedWnd->Show(WINDOW_HIDDEN);
    this->m_ongoingWnd->Show(WINDOW_VISIBLE);
    this->m_ongoingWnd->SetQuest(this->m_questId);
    if (quest.m_year > 1970) {
      this->m_timeText = static_cast<const std::string&>(FormatOwnedString(
        "%s [%02d/%02d/%02d %02d:%02d]", LookupMessage(MSI_QUESTUI_CLOSINGTIME), quest.m_year, quest.m_month, quest.m_day, quest.m_hour, quest.m_minute
      ));
    }
  }

  this->Invalidate();
}

// OFFSET: 0x007FBF60
// FUNCTION: fn_09966
UIRenewQuestScrollBar::UIRenewQuestScrollBar() : UIScrollBar() {
  this->arrowLength = 3;
  this->thickness = 7;
}

// OFFSET: 0x007FC0D0
// FUNCTION: fn_49354
// OFFSET: 0x007FC320
// FUNCTION: fn_09970
UIRenewQuestScrollBar::~UIRenewQuestScrollBar() = default;

// OFFSET: 0x007FBFD0
// FUNCTION: fn_09967
UIRenewQuestWnd::UIRenewQuestWnd()
    : UIFrameWnd(0), m_tabs(nullptr), m_scrollBar(nullptr), m_optionCheckBox(nullptr), m_closeButton(nullptr), m_tab(0), m_scroll(0),
      m_selected(0), m_scrollable(false), m_pressed(0) {
  std::memset(&this->m_rows, 0, sizeof(this->m_rows));
  for (int i = 0; i < 3; ++i) {
    this->m_questIds[i].clear();
  }
}

// OFFSET: 0x007FC120
// FUNCTION: fn_48995
UIRenewQuestWnd::~UIRenewQuestWnd() {
  g_windowMgr.CloseWindow(WID_RENEWDETAILQUESTINFOWND);
}

// OFFSET: 0x007FC4A0
// FUNCTION: fn_09972
void UIRenewQuestWnd::OnCreate(int, int) {
  this->m_tabs = new UITab();
  this->m_tabs->SetSize(29, 404);
  this->m_tabs->tabCount = 4;
  this->m_tabs->Move(0, 17);
  this->m_tabs->style = -1;
  this->AddChild(this->m_tabs);
  this->m_tabs->SendMsg(this, UM_SETSTATE, this->m_tab, 0, 0, 0);

  if (!g_windowMgr.questDisplayWnd) {
    g_windowMgr.EnsureWindow(WID_QUESTDISPLAY);
  }
  this->m_optionCheckBox = this->AddStyledCheckBox(
    213, 10, 12, LookupMessage(MSI_QUEST_DISPLAY_ONOFF), 38, 447, g_windowMgr.questDisplayWnd->geometry.visible != 0, nullptr, 12, 0x212121,
    "유저인터페이스\\renew_questui\\checkbox_on.bmp", "유저인터페이스\\renew_questui\\checkbox_off.bmp"
  );

  this->m_closeButton = new UIBitmapButton();
  this->m_closeButton->SetBitmap("유저인터페이스\\basic_interface\\btn_close.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_closeButton->SetBitmap("유저인터페이스\\basic_interface\\btn_close_a.bmp", BUTTON_STATE_HOVER, 0);
  this->m_closeButton->SetBitmap("유저인터페이스\\basic_interface\\btn_close_b.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_closeButton->SetSize(this->m_closeButton->BitmapWidth(), this->m_closeButton->BitmapHeight());
  this->m_closeButton->Move(327, 442);
  this->m_closeButton->SetId(ID_CLOSE);
  this->AddChild(this->m_closeButton);

  this->m_scrollBar = new UIRenewQuestScrollBar(0);
  this->m_scrollBar->Configure(374, 17, SCROLLBAR_VERTICAL, 422);
  this->m_scroll = 0;
  this->AddChild(this->m_scrollBar);

  for (int index = 0; index < 9; ++index) {
    UICheckBox* check = this->AddStyledCheckBox(
      RENEWQUEST_ROW_1 + index, 14, 14, nullptr, 350, index * 46 + 27, true, nullptr, 0, 0, "유저인터페이스\\renew_questui\\bt_check_on.bmp",
      "유저인터페이스\\renew_questui\\bt_check_off.bmp"
    );
    this->m_rows.checkBoxes[index] = check;
    check->m_message = 0;
    this->m_rows.checkBoxes[index]->SetTooltip(LookupMessage(MSI_RENEW_QUEST_CHECK_TOOTIP3_ITEM));
    this->m_rows.checkBoxes[index]->SetHidden(true);

    UICheckBox* lock = this->AddStyledCheckBox(
      RENEWQUEST_ROW_1 + index, 20, 17, nullptr, 344, index * 46 + 46, true, nullptr, 0, 0, "유저인터페이스\\renew_questui\\bt_lock_open.bmp",
      "유저인터페이스\\renew_questui\\bt_lock.bmp"
    );
    this->m_rows.lockBoxes[index] = lock;
    lock->m_message = 1;
    this->m_rows.lockBoxes[index]->SetHidden(true);

    this->m_rows.icons[index] = new UIStaticBitmap();
    this->m_rows.icons[index]->SetBitmap("유저인터페이스\\renew_questui\\ico_nq.bmp");
    this->m_rows.icons[index]->SetSize(this->m_rows.icons[index]->geometry.width, this->m_rows.icons[index]->geometry.height);
    this->m_rows.icons[index]->Move(46, index * 46 + 31);
    this->m_rows.icons[index]->Show(WINDOW_HIDDEN);
    this->AddChild(this->m_rows.icons[index]);
  }

  this->SendMsg(this, UM_REFRESHITEM, RENEW_QUEST_REFRESH_ALL, 0, 0, 0);
}

// OFFSET: 0x007FC870
// FUNCTION: fn_09973
void UIRenewQuestScrollBar::Paint() {
  this->ClearSurface(0xFFFF00FF);
  if (this->maximum == 0) {
    return;
  }

  this->DrawBitmap(1, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\renew_questui\\bt_scrollbar_arrow_upper.bmp"))), true);
  this->DrawBitmap(
    1, this->geometry.height - this->arrowLength - 1,
    static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\renew_questui\\bt_scrollbar_arrow_down.bmp"))), true
  );

  const int top = this->ThumbOffset() + this->arrowLength;
  this->DrawBitmap(0, top, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\renew_questui\\bt_scrollBar_up.bmp"))), true);
  const int bottom = this->ThumbLength() - 4 + top;
  for (int y = top + 4; y < bottom; y += 4) {
    this->DrawBitmap(0, y, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\renew_questui\\bt_scrollBar_up.bmp"))), true);
  }
  this->DrawBitmap(0, bottom, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\renew_questui\\bt_scrollBar_down.bmp"))), true);
}

// OFFSET: 0x007FC9B0
// FUNCTION: fn_09974
void UIRenewQuestWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
  this->DrawPanelBackground(0, 0, FormatOwnedString("유저인터페이스\\renew_questui\\bg_quest%d.bmp", this->m_tab + 1).c_str());
  this->DrawTextAt(45, 2, LookupMessage(MSI_RENEW_QUEST_TITLE), 0, 0, 13, 0, 0, 0);

  for (int index = 0; index < 9; ++index) {
    const int y = index * 46;
    const unsigned int row = this->m_scroll + index;
    const std::vector<unsigned long>& ids = this->m_questIds[this->m_tab];
    if (row >= ids.size()) {
      break;
    }

    const unsigned long questId = ids[row];
    const RenewQuestInfo* quest;
    if (this->m_tab == RENEW_QUEST_TAB_RECOMMENDED) {
      quest = g_renewQuestMgr->FindRecommendedQuest(questId);
    } else {
      quest = g_renewQuestMgr->FindOngoingQuest(questId);
    }
    if (!quest) {
      break;
    }

    const char* summary;
    int summaryY;
    if (row == static_cast<unsigned int>(this->m_selected)) {
      const char* background = this->m_pressed ? "유저인터페이스\\renew_questui\\bg_questList_press.bmp" : "유저인터페이스\\renew_questui\\bg_questList_check.bmp";
      CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(background)));
      this->DrawBitmap(38, this->m_pressed + 24 + y, bitmap, true);
      this->m_rows.icons[index]->Move(46, this->m_pressed + 31 + y);
      this->DrawTextAt(80, this->m_pressed + 30 + y, quest->m_title.empty() ? "" : quest->m_title.c_str(), 0, 0, 12,
        0xE47B2E, 1, 0
      );
      summary = quest->summary.empty() ? "" : quest->summary.c_str();
      summaryY = this->m_pressed + y;
    } else {
      this->DrawBitmap(38, y + 24, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\renew_questui\\bg_questList.bmp"))), true);
      this->m_rows.icons[index]->Move(46, y + 31);
      this->DrawTextAt(80, y + 30, quest->m_title.empty() ? "" : quest->m_title.c_str(), 0, 0, 12, 0x955322, 1, 0
      );
      summary = quest->summary.empty() ? "" : quest->summary.c_str();
      summaryY = y;
    }

    this->DrawTextAt(80, summaryY + 48, summary, 0, 0, 12, 0x38302E, 0, 0);
  }
}

// OFFSET: 0x007FC430
// FUNCTION: fn_48994
bool UIRenewQuestWnd::RowAt(int x, int y, unsigned int& row) {
  if (x >= 38 && x <= 368 && y >= 24 && y <= 438) {
    row = (y - 24) / 46 + this->m_scroll;
    if (this->m_questIds[this->m_tab].size() > row) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x007FCC90
// FUNCTION: fn_09975
void UIRenewQuestWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    UIFrameWnd::OnLBtnDown(x, y);
    return;
  }

  unsigned int row;
  if (this->RowAt(x, y, row)) {
    this->m_pressed = 1;
    this->m_selected = row;
    this->Invalidate();
    UIRenewDetailQuestInfoWnd* detail = static_cast<UIRenewDetailQuestInfoWnd*>(g_windowMgr.EnsureWindow(WID_RENEWDETAILQUESTINFOWND));
    if (detail) {
      const std::vector<unsigned long>& ids = this->m_questIds[this->m_tab];
      const bool recommended = this->m_tab == RENEW_QUEST_TAB_RECOMMENDED;
      detail->SetQuest(ids.empty() ? 0 : ids[this->m_selected], recommended);
    }
  }
}

// OFFSET: 0x007FCD80
// FUNCTION: fn_09976
void UIRenewQuestWnd::OnLBtnUp(int x, int y) {
  this->m_pressed = 0;
  this->Invalidate();
  UIFrameWnd::OnLBtnUp(x, y);
}

// OFFSET: 0x007FCDB0
// FUNCTION: fn_09977
void UIRenewQuestWnd::OnWheel(int delta) {
  if (this->m_scrollable) {
    if (delta < 0) {
      this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, 3, 0, 0, 0);
      return;
    }
    this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, -3, 0, 0, 0);
  }
}

// OFFSET: 0x007FCDF0
// FUNCTION: fn_09978
void UIRenewQuestWnd::RefreshRows() {
  for (int i = 0; i < 9; ++i) {
    unsigned int index = this->m_scroll + i;
    if (this->m_tab == RENEW_QUEST_TAB_RECOMMENDED) {
      const std::vector<unsigned long>& ids = this->m_questIds[1];
      if (index < ids.size()) {
        const RenewQuestRecommendedInfo& quest = g_renewQuestMgr->GetRecommendedQuest(ids[index]);
        UICheckBox* lock = this->m_rows.lockBoxes[i];
        lock->geometry.state = quest.m_state;
        lock->Invalidate();
        this->m_rows.lockBoxes[i]->SetTooltip(LookupMessage(MSI_RENEW_QUEST_CHECK_TOOTIP2_ITEM));
        this->m_rows.lockBoxes[i]->SetHidden(false);
        this->m_rows.checkBoxes[i]->SetHidden(true);
        std::string bitmap = quest.m_icon.empty() ? std::string("유저인터페이스\\renew_questui\\ico_nq.bmp") : "유저인터페이스\\renew_questui\\" + quest.m_icon;
        auto& icons = this->m_rows.icons;
        icons[i]->SetBitmap(bitmap.c_str());
        this->m_rows.icons[i]->SetTooltip(quest.m_iconTooltip.c_str());
        this->m_rows.icons[i]->Show(WINDOW_VISIBLE);
        this->m_rows.icons[i]->Invalidate();
        continue;
      }
    } else {
      const std::vector<unsigned long>& ids = this->m_questIds[this->m_tab];
      if (index < ids.size()) {
        const RenewQuestOngoingInfo& quest = g_renewQuestMgr->GetOngoingQuest(ids[index]);
        if (this->m_tab == RENEW_QUEST_TAB_COOLDOWN) {
          this->m_rows.checkBoxes[i]->SetHidden(true);
          this->m_rows.lockBoxes[i]->SetHidden(true);
        } else {
          UICheckBox* lock = this->m_rows.lockBoxes[i];
          lock->geometry.state = quest.m_state;
          lock->Invalidate();
          this->m_rows.lockBoxes[i]->SetTooltip(LookupMessage(MSI_RENEW_QUEST_CHECK_TOOTIP1_ITEM));
          this->m_rows.lockBoxes[i]->SetHidden(false);
          UICheckBox* check = this->m_rows.checkBoxes[i];
          check->geometry.state = quest.m_simpleView;
          check->Invalidate();
          this->m_rows.checkBoxes[i]->SetHidden(false);
        }
        std::string bitmap = quest.m_icon.empty() ? std::string("유저인터페이스\\renew_questui\\ico_nq.bmp") : "유저인터페이스\\renew_questui\\" + quest.m_icon;
        this->m_rows.icons[i]->SetBitmap(bitmap.c_str());
        this->m_rows.icons[i]->SetTooltip(quest.m_iconTooltip.c_str());
        this->m_rows.icons[i]->Show(WINDOW_VISIBLE);
        this->m_rows.icons[i]->Invalidate();
        continue;
      }
    }

    this->m_rows.checkBoxes[i]->SetHidden(true);
    this->m_rows.lockBoxes[i]->SetHidden(true);
    this->m_rows.icons[i]->Show(WINDOW_HIDDEN);
  }
}

// OFFSET: 0x007FD420
// FUNCTION: fn_09979
void UIRenewQuestWnd::UpdateScroll() {
  if (!this->m_questIds[this->m_tab].empty() && this->m_scrollBar) {
    int maximum = static_cast<int>(this->m_questIds[this->m_tab].size()) - 9;
    if (maximum < 0) {
      maximum = 0;
    }

    if (maximum > 0) {
      this->m_scrollable = true;
    } else {
      this->m_scrollable = false;
    }
    if (maximum > 0) {
      this->m_scrollBar->SetRange(maximum, 9, static_cast<int>(this->m_questIds[this->m_tab].size()));
      if (this->m_scroll < 0) {
        this->m_scroll = 0;
      } else if (this->m_scroll > maximum) {
        this->m_scroll = maximum;
      }
      this->m_scrollBar->SetPosition(this->m_scroll);
    } else {
      this->m_scroll = 0;
      this->m_scrollBar->SetRange(0, 9, static_cast<int>(this->m_questIds[this->m_tab].size()));
    }

    this->m_scrollBar->Invalidate();
  }

  this->RefreshRows();
}

// OFFSET: 0x007FD500
// FUNCTION: fn_09980
void UIRenewQuestWnd::RefreshQuestLists(int type, unsigned long questId) {
  if (type == RENEW_QUEST_REFRESH_ALL || type == RENEW_QUEST_REFRESH_ONGOING) {
    this->m_questIds[0].clear();
    this->m_questIds[2].clear();
    this->m_questIds[3].clear();
    CRenewQuestMgr* mgr = g_renewQuestMgr;
    for (auto it = mgr->m_ongoingQuests.begin(); mgr->m_ongoingQuests.end() != it; ++it) {
      if (it->second.questType == ONGOING_QUEST_COOLDOWN) {
        this->m_questIds[3].push_back(it->first);
      } else if (it->second.m_state == 1) {
        this->m_questIds[0].push_back(it->first);
      } else {
        this->m_questIds[2].push_back(it->first);
      }
    }
  }

  if (type == RENEW_QUEST_REFRESH_ALL || type == RENEW_QUEST_REFRESH_RECOMMENDED) {
    this->m_questIds[1].clear();
    CRenewQuestMgr* mgr = g_renewQuestMgr;
    for (auto it = mgr->m_recommendedQuests.begin(); mgr->m_recommendedQuests.end() != it; ++it) {
      if (it->second.m_state == 1) {
        this->m_questIds[1].push_back(it->first);
      }
    }
    for (auto it = mgr->m_recommendedQuests.begin(); mgr->m_recommendedQuests.end() != it; ++it) {
      if (it->second.m_state == 0) {
        this->m_questIds[1].push_back(it->first);
      }
    }
  }

  if (questId == 0) {
    this->m_selected = 0;
    return;
  }

  const std::vector<unsigned long>& ids = this->m_questIds[this->m_tab];
  unsigned int index = 0;
  for (; index < ids.size(); ++index) {
    if (questId == ids[index]) {
      break;
    }
  }

  this->m_selected = index;
  if (this->m_selected >= 9) {
    this->m_scroll = this->m_selected - 8;
    this->UpdateScroll();
    this->Invalidate();
  }

  UIRenewDetailQuestInfoWnd* detail = static_cast<UIRenewDetailQuestInfoWnd*>(g_windowMgr.EnsureWindow(WID_RENEWDETAILQUESTINFOWND));
  if (detail) {
    const std::vector<unsigned long>& current = this->m_questIds[this->m_tab];
    const bool recommended = this->m_tab == RENEW_QUEST_TAB_RECOMMENDED;
    detail->SetQuest(current.empty() ? 0 : current[this->m_selected], recommended);
  }
}

// INLINED
static void SetRecommendedQuestTitle(unsigned long id, CRenewQuestMgr* mgr, std::string title) {
  mgr->m_recommendedQuests[id].m_title = title;
}

// INLINED
static void SetRecommendedQuestSummary(unsigned long id, CRenewQuestMgr* mgr, std::string summary) {
  mgr->m_recommendedQuests[id].summary = summary;
}

// OFFSET: 0x007FD7F0
// FUNCTION: fn_09981
int UIRenewQuestWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3,
                             std::intptr_t argument4) {
  if (message == UM_TAB || argument1 == ID_CHECK) {
    this->RecordValues(message, argument1, argument2, argument3, argument4);
  }

  switch (message) {
  case UM_COMMAND:
    switch (argument1) {
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_RENEWQUESTWND);
      return 0;
    case ID_CHECK:
      if (g_windowMgr.questDisplayWnd) {
        g_windowMgr.questDisplayWnd->Show(argument2);
        return 0;
      }
      break;
    case RENEWQUEST_ROW_1:
    case RENEWQUEST_ROW_2:
    case RENEWQUEST_ROW_3:
    case RENEWQUEST_ROW_4:
    case RENEWQUEST_ROW_5:
    case RENEWQUEST_ROW_6:
    case RENEWQUEST_ROW_7:
    case RENEWQUEST_ROW_8:
    case RENEWQUEST_ROW_9:
      if (sender) {
        const unsigned long questId = this->m_questIds[this->m_tab][this->m_scroll + argument1 - RENEWQUEST_ROW_1];
        const int checkMessage = static_cast<UICheckBox*>(sender)->m_message;
        if (this->m_tab == RENEW_QUEST_TAB_RECOMMENDED) {
          if (checkMessage == 1) {
            g_renewQuestMgr->SetRecommendedQuestActive(questId, argument2 != 0);
            this->SendMsg(this, UM_REFRESHITEM, RENEW_QUEST_REFRESH_RECOMMENDED, 0, 0, 0);
            g_renewQuestMgr->SaveRecommendedActiveList();
            return 0;
          }
        } else if (checkMessage == 0) {
          g_renewQuestMgr->SetOngoingSimpleView(questId, argument2 != 0);
          g_renewQuestMgr->SaveOngoingSimpleViewList();
          if (g_windowMgr.questDisplayWnd) {
            g_windowMgr.questDisplayWnd->Invalidate();
            return 0;
          }
        } else {
          PACKET_CZ_ACTIVE_QUEST packet;
          packet.questId = questId;
          packet.packetType = ID_CZ_ACTIVE_QUEST;
          packet.active = argument2 != 0;
          GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
          return 0;
        }
      }
      break;
    }
    break;
  case UM_TAB:
    if (this->m_tab != argument1) {
      this->m_tab = argument1;
      if (argument1 < 0) {
        this->m_tab = RENEW_QUEST_TAB_ACTIVE;
      } else if (argument1 > 3) {
        this->m_tab = RENEW_QUEST_TAB_COOLDOWN;
      } else if (argument1 == 1 && g_renewQuestTitlesPending) {
        std::vector<unsigned long>& recommended = this->m_questIds[1];
        auto it = recommended.begin();
        if (it != recommended.end()) {
          for (; this->m_questIds[1].end() != it; it++) {
            if (!g_renewQuestMgr->GetRecommendedQuest(*it).m_state) {
              break;
            }
          }
          if (recommended.end() == it) {
            it = recommended.begin();
          }
          UIRenewDetailQuestInfoWnd* detail = static_cast<UIRenewDetailQuestInfoWnd*>(g_windowMgr.EnsureWindow(WID_RENEWDETAILQUESTINFOWND));
          if (detail) {
            detail->SetQuest(*it, true);
          }
        }

        CRenewQuestMgr* mgr = g_renewQuestMgr;
        if (!mgr->m_recommendedQuests.empty()) {
          auto quest = mgr->m_recommendedQuests.begin();
          while (mgr->m_recommendedQuests.end() != quest) {
            std::string title = quest->second.m_title;
            title = this->FitDisplayText(250, title.c_str(), 0, 12, 1);
            SetRecommendedQuestTitle(quest->first, g_renewQuestMgr, title);
            std::string summary = quest->second.summary;
            summary = this->FitDisplayText(250, summary.c_str(), 0, 12, 0);
            SetRecommendedQuestSummary(quest->first, g_renewQuestMgr, summary);
            ++quest;
          }
        }
        g_renewQuestTitlesPending = false;
      }
      this->m_selected = 0;
      this->m_scroll = 0;
      this->UpdateScroll();
      this->Invalidate();
    }
    break;
  case UM_REFRESHITEM:
    if (argument2 != 0) {
      bool found = false;
      for (int tab = 0; tab <= 2; ++tab) {
        for (auto it = this->m_questIds[tab].begin(); this->m_questIds[tab].end() != it; ++it) {
          if (static_cast<unsigned int>(argument2) == *it) {
            found = true;
            break;
          }
        }
        if (found) {
          this->SendMsg(this, UM_TAB, tab, 0, 0, 0);
          break;
        }
      }
      if (!found) {
        g_windowMgr.Confirm("not found quest info", MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        return 0;
      }
    }
    this->RefreshQuestLists(argument1, argument2);
    this->UpdateScroll();
    this->Invalidate();
    break;
  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN: {
    const int previous = this->m_scroll;
    int delta = argument1;
    if (message == UM_SCROLLVERTPAGEUP) {
      delta = -8;
    } else if (message == UM_SCROLLVERTPAGEDOWN) {
      delta = 8;
    }
    this->m_scroll = previous + delta;
    if (previous != this->m_scroll) {
      this->UpdateScroll();
      this->Invalidate();
    }
    return this->m_scroll - previous;
  }
  default:
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}


// OFFSET: 0x00A65FD0
// FUNCTION: fn_16604
template <>
int CUIListBoxEx<RenewQuestUI::CUIQuestItem, unsigned long>::AddData(const unsigned long& value, bool refresh) {
  this->data.push_back(value);
  if (refresh) {
    this->UpdateScrollBar();
  }
  return this->data.size() - 1;
}
