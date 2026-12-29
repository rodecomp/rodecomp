#include "UI/Chat/UINewChatWnd.h"
#include "Resource/Json/JsonCppLoader.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Quest/UIQuestDisplay.h"
#include "UI/Quest/UIRenewQuestUI.h"
#include "UI/Quest/UIRenewQuestWnd.h"
#include "Client/Input/Mouse.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Render/Renderer.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowManagerWindows.h"
#include "UI/Text/ColoredText.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Text/TextMarkup.h"
#include "UI/Text/UITextViewer.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/ActiveQuestPacket.h"
#include "Network/Packets/PacketId.h"
#include <algorithm>
#include <cstring>

// OFFSET: 0x00948D10
// FUNCTION: fn_12881
void UIQuestDisplay::Create(int width, int height) {
  this->SetSize(width, height);
}

// OFFSET: 0x0094A400
// FUNCTION: fn_12887
bool UIQuestDisplay::IsTransmitMouseInput() {
  return true;
}

// OFFSET: 0x0094D910
// FUNCTION: fn_12911
void UIQuestDisplay::Paint() {
  this->ClearSurface(0xFF00FF);

  CRenewQuestMgr* manager = g_renewQuestMgr;
  int none = 0;
  int multiple = 0;
  int single = 0;
  for (auto it = manager->m_ongoingQuests.begin(); manager->m_ongoingQuests.end() != it; it++) {
    const unsigned int questId = it->first;
    const RenewQuestOngoingInfo& info = it->second;
    if (info.m_state != true || info.m_simpleView != true) {
      continue;
    }

    const int top = single * 50 + (none + multiple * 2) * 40;
    std::string title = info.m_title.size() == 0 ? FormatOwnedString("Unknown Quest, ID = %d", questId) : info.m_title;
    if (questId == this->selectedQuestId) {
      this->FillRegion(-12, top - 2, this->geometry.width - 10, 40, 0);
    }
    this->DrawShadowedText(0, top, title.c_str(), 0, 0xD6E1, 0, 0, 12, 0);

    std::string description = info.m_descriptions.empty() ? std::string("") : info.summary;
    description = StripColorCodes(description.c_str(), description.size());
    description = DisplayUrlTextTag(description);
    description = DisplayNavigationTextTag(description);
    description = DisplayTipBoxTextTag(description);
    description = DisplayItemTextTag(description);
    description = RemoveTextLinkInfo(description);
    if (g_windowMgr.chatWnd) {
      description = g_windowMgr.chatWnd->ConvertChat(description);
    }
    CTagMgr* parser = g_navigationLinkParser;
    description = parser->DisplayNavigationLink(description);
    description = DisplayQuestTextTag(description);

    if (std::strlen(description.c_str()) > 30) {
      description = this->TruncateText(description.c_str(), 30);
      description += std::string("...");
    }
    if (std::strlen(description.c_str()) != 0) {
      this->DrawShadowedText(0, top + 15, description.c_str(), 0, 0xFFFFFF, 0, 0, 12, 0);
    }

    if (info.m_huntCount == 0 || info.m_huntCount > 3) {
      ++none;
    } else {
      for (int index = 0; index < info.m_huntCount; ++index) {
        std::string hunt;
        if (info.m_huntMobId[index] != 31999) {
          if (-1 >= info.m_huntMinLevel[index] || -1 >= info.m_huntMaxLevel[index] || (0 == info.m_huntMinLevel[index] && 0 == info.m_huntMaxLevel[index])) {
            hunt = static_cast<const std::string&>(FormatOwnedString("%s", info.m_huntName[index]));
          } else if (0 == info.m_huntMinLevel[index] && 0 != info.m_huntMaxLevel[index]) {
            hunt = static_cast<const std::string&>(FormatOwnedString("%s Lv.%d▼", info.m_huntName[index], info.m_huntMaxLevel[index]));
          } else if (0 != info.m_huntMinLevel[index] && 0 == info.m_huntMaxLevel[index]) {
            hunt = static_cast<const std::string&>(FormatOwnedString("%s Lv.%d▲", info.m_huntName[index], info.m_huntMinLevel[index]));
          } else {
            hunt = static_cast<const std::string&>(
              FormatOwnedString("%s Lv.%d~Lv.%d", info.m_huntName[index], info.m_huntMinLevel[index], info.m_huntMaxLevel[index])
            );
          }
        } else {
          const int maxLevel = info.m_huntMaxLevel[index];
          const int minLevel = info.m_huntMinLevel[index];
          CRenewQuestMgr* manager = g_renewQuestMgr;
          hunt = static_cast<const std::string&>(manager->GetMonsterConditionText(info.m_huntConditionFlags[index], minLevel, maxLevel));
        }

        hunt = StripColorCodes(hunt.c_str(), hunt.size());
        description = DisplayUrlTextTag(description);
        description = DisplayNavigationTextTag(description);
        description = DisplayTipBoxTextTag(description);
        description = DisplayItemTextTag(description);
        description = RemoveTextLinkInfo(description);
        if (g_windowMgr.chatWnd) {
          description = g_windowMgr.chatWnd->ConvertChat(description);
        }
        CTagMgr* linkParser = g_navigationLinkParser;
        description = linkParser->DisplayNavigationLink(description);
        description = DisplayQuestTextTag(description);

        if (info.m_huntMaxCount[index] > 0) {
          if (info.m_huntKillCount[index] != info.m_huntMaxCount[index]) {
            hunt = static_cast<const std::string&>(FormatOwnedString("%s ( %d / %d )", hunt.c_str(), info.m_huntKillCount[index], info.m_huntMaxCount[index]));
          } else {
            hunt = static_cast<const std::string&>(FormatOwnedString("%s ( %s )", hunt.c_str(), LookupMessage(MSI_COMPLETE_HUNTING_QUEST)));
          }

          this->DrawTextAt(11, index * 13 + top + 29, hunt.c_str(), 0, 0, 12, 0, 0, 0);
          this->DrawTextAt(10, index * 13 + top + 28, hunt.c_str(), 0, 0, 12, 0xFFFFFF, 0, 0);
        }
      }

      if (info.m_huntCount > 1) {
        ++multiple;
      } else {
        ++single;
      }
    }

    if (single + multiple + none >= 5) {
      break;
    }
  }
}

// OFFSET: 0x00949AB0
// FUNCTION: fn_45700
void UIQuestDisplay::SelectQuestAt(int x, int y) {
  int none = 0;
  int multiple = 0;
  int single = 0;
  int index = 0;
  const auto end = g_renewQuestMgr->m_ongoingQuests.cend();
  for (auto it = g_renewQuestMgr->m_ongoingQuests.cbegin(); end != it; it++, ++index) {
    if (single + multiple + none >= 5) {
      break;
    }

    const int top = single * 50 + (none + multiple * 2) * 40;
    const RenewQuestOngoingInfo& info = it->second;
    if (info.m_state && info.m_simpleView) {
      if (y >= top && y <= top + 10) {
        this->m_selectedIndex = index;
        return;
      }

      if (info.m_huntCount == 0) {
        ++none;
      } else if (info.m_huntCount > 1) {
        ++multiple;
      } else {
        ++single;
      }
    }
  }

  this->m_selectedIndex = -1;
}

// OFFSET: 0x0094F1D0
// FUNCTION: fn_12934
void UIQuestDisplay::OnRBtnUp(int x, int y) {
  const int previous = this->m_selectedIndex;
  this->SelectQuestAt(x, y);
  auto& selectedIndex = this->m_selectedIndex;
  if (previous != selectedIndex) {
    this->Invalidate();
  }

  if (selectedIndex != -1) {
    this->SendMsg(nullptr, UM_MAKEMENU, 0, 0, 0, 0);
  }
}

// OFFSET: 0x009515D0
// FUNCTION: fn_12953
void UIQuestDisplay::StoreInfo() {
  if (this->m_info) {
    this->m_info->visible = this->geometry.visible;
  }
}

// OFFSET: 0x00950BC0
// FUNCTION: fn_12947
int UIQuestDisplay::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_SETINFO: {
    this->m_info = reinterpret_cast<QuestDisplayInfo*>(argument1);
    if (!this->m_info->IsValid()) {
      this->m_info->Reset();
    }
    this->Show(this->m_info->visible);
    break;
  }
  case UM_MENU_SELECTED: {
    int index = 0;
    const auto end = g_renewQuestMgr->m_ongoingQuests.end();
    for (auto it = g_renewQuestMgr->m_ongoingQuests.begin(); end != it; it++, ++index) {
      if (index == this->m_selectedIndex) {
        switch (this->m_menuItems[argument1].value) {
        case MENUID_TOGGLE_QUEST_ACTIVE: {
          PACKET_CZ_ACTIVE_QUEST packet;
          packet.packetType = ID_CZ_ACTIVE_QUEST;
          packet.questId = it->first;
          packet.active = !it->second.m_state;
          GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
          this->Invalidate();
          break;
        }
        case MENUID_VIEW_QUEST_INFO:
          g_renewQuestMgr->ShowOngoingQuestInfo(it->first);
          break;
        }
        break;
      }
    }
    break;
  }
  case UM_MAKEMENU: {
    this->m_menuItems.erase(this->m_menuItems.begin(), this->m_menuItems.end());
    if (g_windowMgr.menuWnd != 0) {
      this->Show(WINDOW_HIDDEN);
    }
    if (this->m_selectedIndex != -1) {
      this->m_menuItems.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_VIEW_QUEST_INFO_MSG)).c_str(), MENUID_VIEW_QUEST_INFO));
      this->m_menuItems.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_DELETE)).c_str(), MENUID_TOGGLE_QUEST_ACTIVE));
    }
    if (this->m_menuItems.size() != 0) {
      UIWindow* menu = g_windowMgr.EnsureWindow(WID_MENUWND);
      for (size_t i = 0; i < this->m_menuItems.size(); ++i) {
        menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(this->m_menuItems[i].text.c_str()), 0, 0, 0);
      }
      menu->SendMsg(nullptr, UM_SET_CALLER_WID, WID_QUESTDISPLAY, 0, 0, 0);
      menu->SendMsg(nullptr, UM_ADJUSTSIZE, 0, 0, 0, 0);

      int x = g_mouse.x + 1;
      int y = g_mouse.y + 1;
      if (x < 1) {
        x = 1;
      }
      int maxX = g_renderer->viewport.width - menu->geometry.width;
      if (x > maxX) {
        x = maxX;
      }
      if (y < 1) {
        y = 1;
      }
      int maxY = g_renderer->viewport.height - menu->geometry.height;
      if (y > maxY) {
        y = maxY;
      }
      menu->Move(x, y);
    }
    break;
  }
  default:
    return this->UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

// OFFSET: 0x00946EA0
// FUNCTION: fn_12855
UIQuestDisplay::UIQuestDisplay() : UIWindow(0) {
}

// OFFSET: 0x00947A10
// FUNCTION: fn_45796
UIQuestDisplay::~UIQuestDisplay() = default;

// OFFSET: 0x007F9070
// FUNCTION: fn_09931
UINpcSprWnd::UINpcSprWnd()
    : UIWindow(0), m_mapName(), m_action(nullptr), m_sprite(nullptr), m_destinationX(0), m_destinationY(0) {
  this->m_mapName.clear();
}

// OFFSET: 0x007F9820
// FUNCTION: fn_09938
void UINpcSprWnd::SetDestination(std::string mapName, int x, int y) {
  this->m_mapName = mapName;
  this->m_destinationX = x;
  this->m_destinationY = y;
}

// OFFSET: 0x007FBF60
// FUNCTION: fn_09966
UIRenewQuestScrollBar::UIRenewQuestScrollBar() : UIScrollBar() {
  this->arrowLength = 3;
  this->thickness = 7;
}

// OFFSET: 0x00A659B0
// FUNCTION: fn_16597
RenewQuestUI::CUIQuestItem::CUIQuestItem()
    : CUIListItem(), icon(nullptr), titleText(nullptr), descriptionText(nullptr), simpleViewCheckBox(nullptr), activeCheckBox(nullptr),
      questType(RENEW_QUEST_LIST_PROGRESS), questId(0), pressed(0), baseX(0), baseY(0) {
}

// OFFSET: 0x00A65A70
// FUNCTION: fn_16598
RenewQuestUI::CUIQuestList::CUIQuestList() : CUIControl(), list(nullptr), type(RENEW_QUEST_LIST_PROGRESS) {
}

// OFFSET: 0x00A65AF0
// FUNCTION: fn_16599
CUIRenewQuestUI::CUIRenewQuestUI()
    : tab(nullptr), checkBox(nullptr), filterLabel(nullptr), closeButton(nullptr), questLists(), searchBackground(nullptr), filterPanel(nullptr),
      searchEdit(nullptr), searchButton(nullptr), filter(QUEST_FILTER_ALL), searchText(),
      titleBar(nullptr), background(nullptr) {
}

// OFFSET: 0x00A65DB0
// FUNCTION: fn_48398
// OFFSET: 0x00A65F20
// FUNCTION: fn_16603
CUIRenewQuestUI::~CUIRenewQuestUI() {
  g_windowMgr.CloseWindow(WID_RECOMMENDEDQUESTINFO);
  g_windowMgr.CloseWindow(WID_ONGOINGQUESTINFO);
}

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

// GLOBAL: gl_25249
static bool s_recommendedTabFirstSelect = true;

// OFFSET: 0x00A67D40
// FUNCTION: fn_16632
int CUIRenewQuestUI::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    if (a == ID_CHECK) {
      const bool checked = b != 0;
      CUICheckBox* checkBox = this->checkBox;
      checkBox->checked = checked;
      checkBox->Invalidate();
      this->RecordValues(6, a, b != 0, 0, 0);
      if (UIWindow* window = g_windowMgr.LookupWindow(WID_QUESTDISPLAY)) {
        window->Show(checked);
      }
    }
    break;
  case UM_TAB:
    this->tab->SelectIndex(static_cast<int>(std::log2(static_cast<double>(a))));
    break;
  }

  return CUIFrameWnd::SendMsg(sender, message, a, b, c, d);
}

// OFFSET: 0x00A67EE0
// FUNCTION: fn_45516
void CUIRenewQuestUI::OnRecommendedTabClick() {
  this->RecordValues(0x16, RENEW_QUEST_LIST_RECOMMENDED, 0, 0, 0);
  for (RenewQuestUI::CUIQuestList* list : this->questLists) {
    if (list->type == RENEW_QUEST_LIST_RECOMMENDED) {
      if (list->list) {
        if (s_recommendedTabFirstSelect) {
          list->list->SelectIndex(0);
          s_recommendedTabFirstSelect = false;
          return;
        }
        list->list->scrollBar->SetPosition(0);
      }
      return;
    }
  }
}
