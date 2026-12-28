#include "UI/Chat/ChatTarget.h"
#include "UI/Chat/UINewChatWnd.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"

#include "Client/Input/Mouse.h"
#include "Client/Mode/CMode.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Tables/MessageTable.h"
#include "Network/TextEncoding.h"
#include "Render/Renderer.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Chat/UISubChatHisWnd.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Lists/UIChatHisBox.h"
#include "UI/Lists/UITabControl.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Text/TextMarkup.h"
#include "UI/Text/TextWrapping.h"
#include "UI/Text/UITextViewer.h"
#include "Client/Mode/ModeMgr.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
#include <windows.h>
#include <mbstring.h>

#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

enum ChatMenuMode : int {
  CHAT_MENU_WHISPER_HISTORY = 0,
  CHAT_MENU_TARGET = 1,
};

// OFFSET: 0x0093C210
// FUNCTION: fn_12761
int UISubChatHisWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_DEFPUSH:
    if (sender == this->m_edit && this->m_edit->geometry.x != -100) {
      std::string local(this->m_edit->Text());
      const int previousWidth = this->m_inputWidth;
      if (local.size() > 0) {
        if (this->TextWidth(local.c_str(), 0, 0, 12, 0, 0) + 10 < this->geometry.width - 50) {
          this->m_name = local;
          g_session.m_subChatWnds[this->m_index].name = this->m_name;
          const int renamed = this->TextWidth(local.c_str(), 0, 0, 12, 0, 0);
          this->m_inputWidth = renamed + 10;
          if (this->m_inputWidth < 25) {
            this->m_inputWidth = 25;
          }
        }
      }
      if (this->TextWidth(local.c_str(), 0, 0, 12, 0, 0) + 10 >= this->geometry.width - 50) {
        g_windowMgr.Confirm(LookupMessage(MSI_FAILED_CHANGE_TABNAME), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      }
      this->m_edit->Move(-100, -100);
      this->m_edit->SetText("");
      this->Invalidate();
      this->ApplyButtonLayout();
      g_windowMgr.SetFocus(ChatWindow());
      RECT rectangle;
      rectangle.left = 0;
      rectangle.top = 0;
      rectangle.right = (previousWidth < this->m_inputWidth ? this->m_inputWidth : previousWidth) + 50;
      rectangle.bottom = this->m_inputHeight + 10;
      this->FillSurface(0xFFFF00FF, &rectangle);
      if (UIWindow* window = g_windowMgr.LookupWindow(WID_BATTLEMSGOPTIONWND)) {
        window->SendMsg(this, UM_COMMAND, ID_OPTION, this->m_index, 0, 2);
      }
      return 0;
    }
    if (ChatWindow() != nullptr) {
      ChatWindow()->SendMsg(this, UM_DEFPUSH, 0, 0, 0, 0);
      return 0;
    }
    return 0;
  case UM_CHILD_CHANGED:
    if (sender == this->m_chatBox && this->geometry.height > this->m_inputHeight) {
      RECT rectangle;
      rectangle.left = this->m_chatBox->geometry.x;
      rectangle.top = this->m_chatBox->geometry.y;
      rectangle.right = this->geometry.width - 3;
      rectangle.bottom = this->geometry.height - this->headerHeight;
      this->FillSurface(0xFFFF00FF, &rectangle);
      return 0;
    }
    return 0;
  case UM_SETINFO: {
    this->m_saved = reinterpret_cast<SubChatHisWndInfo*>(argument1);
    if (this->m_saved->IsValid() == 0) {
      this->m_saved->Reset(this->geometry.id);
    }
    this->Move(this->m_saved->x, this->m_saved->y);
    this->Resize(this->m_saved->width, this->m_saved->height);
    return 0;
  }
  case UM_ADDCHAT: {
    char detail[25];
    std::memset(detail, 0, sizeof(detail));
    if (argument3 != 0) {
      std::strcpy(detail, reinterpret_cast<const char*>(argument3));
    }
    const char* text = reinterpret_cast<const char*>(argument1);
    this->m_chatBox->AddLinkRecord(text, argument2, detail);
    if (_mbsstr(reinterpret_cast<const unsigned char*>(text), reinterpret_cast<const unsigned char*>(s_chatItemLinkOpening.c_str())) != nullptr) {
      this->m_chatBox->AddText(text, argument2, detail);
    } else {
      this->m_chatBox->AddTextWrapped(text, argument2, detail);
    }
    return 0;
  }
  case UM_RESIZE:
    if (g_session.m_canDragWnd != 0 && argument1 == 7) {
      int width = argument2;
      int height = argument3;
      if (width > 512) {
        width = 512;
      }
      if (height > 384) {
        height = 384;
      }
      if (width < 280) {
        width = 280;
      }
      if (height < 74) {
        height = 74;
      }
      width = (width - 280) / 32 * 32 + 280;
      height = (height - 74) / 32 * 32 + 74;
      if (width != this->geometry.width || height != this->geometry.height) {
        this->Resize(width, height);
        this->m_resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
        this->ApplyButtonLayout();
        return 0;
      }
    }
    return 0;
  case UM_PAGEDOWNPUSH:
    if (this->m_chatBox->verticalOverflow != 0) {
      this->m_chatBox->SendMsg(nullptr, UM_SCROLLVERTPAGEDOWN, 0, 0, 0, 0);
      return 0;
    }
    return 0;
  case UM_PAGEUPPUSH:
    if (this->m_chatBox->verticalOverflow != 0) {
      this->m_chatBox->SendMsg(nullptr, UM_SCROLLVERTPAGEUP, 0, 0, 0, 0);
      return 0;
    }
    return 0;
  case UM_COMMAND:
    switch (argument1) {
    case ID_NAME:
      g_windowMgr.SelectWhisperName(reinterpret_cast<const char*>(argument2));
      return 0;
    case ID_OPTION:
      if (UIWindow* window = g_windowMgr.EnsureWindow(WID_BATTLEMSGOPTIONWND)) {
        window->SendMsg(this, UM_COMMAND, ID_OPTION, this->m_index, 0, 0);
        return 0;
      }
      return 0;
    case ID_STICK_ON:
      if (ChatWindow() != nullptr) {
        ChatWindow()->SendMsg(this, UM_ATTACH_CHAT_TAB, 0, 0, 0, 0);
        return 0;
      }
      return 0;
    case ID_MINI: {
      std::map<int, SubChatWndInfo>& names = g_session.m_subChatWnds;
      std::map<int, SubChatWndInfo>::iterator it = names.find(this->m_index);
      if (it == names.end()) {
        return 0;
      }
      const int key = it->first;
      names.erase(it);
      if (key != static_cast<int>(names.size())) {
        std::map<int, SubChatWndInfo> saved(names);
        names.clear();
        int index = 0;
        for (it = saved.begin(); it != saved.end(); ++it, ++index) {
          names[index] = it->second;
        }
      }
      g_windowMgr.ReleaseRetainedWindow(this->m_index);
      if (UIWindow* window = g_windowMgr.LookupWindow(WID_BATTLEMSGOPTIONWND)) {
        window->SendMsg(this, UM_COMMAND, ID_OPTION, this->m_index, 0, 1);
      }
      std::map<int, UIWindow*>& retained = g_windowMgr.retainedWindows;
      if (this->m_index != static_cast<int>(retained.size())) {
        const std::map<int, UIWindow*> saved(retained);
        retained.clear();
        int index = 0;
        for (std::map<int, UIWindow*>::const_iterator it = saved.begin(); it != saved.end(); ++it, ++index) {
          static_cast<UISubChatHisWnd*>(it->second)->m_index = index;
          retained[index] = it->second;
        }
      }
      return 0;
    }
    default:
      return 0;
    }
  default:
    break;
  }
  return this->UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x0047F6F0
// FUNCTION: fn_49104
// GLOBAL: gl_25380
const std::string s_chatItemLinkOpening = "<ITEML>";

// OFFSET: 0x0047F690
// FUNCTION: fn_49105
// GLOBAL: gl_25450
static const std::string s_chatItemLinkClosing = "</ITEML>";

// OFFSET: 0x00940D80
// FUNCTION: fn_45679
void UINewChatWnd::SetStickOn(unsigned char enabled) {
  g_windowMgr.chatWndStickOn = enabled;
  if (enabled) {
    this->m_currentTab = 0;
    if (this->m_savedRowCount == 0) {
      this->m_savedRowCount = 1;
    }
    this->ResizeRows(this->m_savedRowCount);
  } else {
    this->m_savedRowCount = this->geometry.state;
    this->ResizeRows(0);
  }
  this->Invalidate();
}

// INLINED
int UINewChatWnd::HandleCase_detachdrag(UIWindow* sender, std::intptr_t a, UIWindow* window) {
    if (sender != this) {
      int x = 0;
      int y = 0;
      this->ToScreen(x, y);
      g_windowMgr.ReleaseCapture();
      window->Move(x, y);
      window->OnLBtnDown(g_mouse.x - this->m_tabWidth * a - x, g_mouse.y - y);
    }
    this->ApplyHeaderLayout();
  return 0;
}

// OFFSET: 0x0091B9C0
// FUNCTION: fn_52258
UIChatHisBox* UINewChatWnd::TabWithOption(int option) {
  int index = 0;
  for (std::map<int, SubChatWndInfo>::iterator it = g_session.m_noSubChatWnds.begin(); it != g_session.m_noSubChatWnds.end(); ++it, ++index) {
    if (it->second.options[option]) {
      return this->m_tabs[index];
    }
  }

  return nullptr;
}

// OFFSET: 0x00936360
// FUNCTION: fn_12750
int UINewChatWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (g_replayAnimationScaling != 0) {
    const unsigned char restricted = Replay::Instance().header.options.recordRestricted;
    if (restricted == 0) {
      return 1;
    }
  }

  switch (message) {
  case UM_RESOLVE_PLAYER_TAGS:
    for (std::map<int, SubChatWndInfo>::iterator it = g_session.m_noSubChatWnds.begin(); it != g_session.m_noSubChatWnds.end(); ++it) {
      const char* textArr[1] = {reinterpret_cast<const char*>(a)};
      static_cast<UIChatHisBox*>((*(&this->m_tabs))[it->first])->ResolvePlayerTags(textArr[0]);
    }
    return 0;
  case UM_DETACH_CHAT_TAB: {
    if (!g_session.m_canDragWnd || g_session.m_noSubChatWnds.size() <= 1) {
      return 0;
    }
    std::map<int, SubChatWndInfo>& names = g_session.m_noSubChatWnds;
    std::map<int, SubChatWndInfo>::iterator found = names.find(this->m_currentTab);
    if (found == names.end()) {
      return 0;
    }
    int detached = static_cast<int>(g_session.m_subChatWnds.size());
    g_session.m_subChatWnds[detached] = found->second;
    int keyArr[1] = {found->first};
    const int& key = keyArr[0];
    names.erase(found);
    if (key != names.size()) {
      std::map<int, SubChatWndInfo> saved(names);
      names.clear();
      int index = 0;
      for (found = saved.begin(); found != saved.end(); ++found, ++index) {
        names[index] = found->second;
      }
    }

    this->m_tabControl->RemoveTab(this->m_currentTab);
    this->m_tabWidth = this->m_tabControl->geometry.width / names.size();
    UIWindow* window = g_windowMgr.OpenSubChatWindow(static_cast<int>(g_windowMgr.retainedWindows.size()), -1, -1, 0, 0);
    if (window == nullptr) {
      return 0;
    }

    std::vector<UIChatHisBox*>::iterator tab = this->m_tabs.begin() + this->m_currentTab;
    if (tab != this->m_tabs.end()) {
      static_cast<UISubChatHisWnd*>(window)->ChatBox()->CopyHistory(*static_cast<UIChatHisBox*>(*tab));
      this->RemoveChild(*tab, 1);
      this->m_tabs.erase(tab);
    }

    RECT rectangle;
    rectangle.left = 3;
    rectangle.top = 0;
    rectangle.right = this->m_tabWidth + 3 + this->m_tabControl->geometry.width;
    rectangle.bottom = this->m_tabControl->geometry.height;
    this->FillSurface(0xFFFF00FF, &rectangle);
    if (this->m_currentTab > 0) {
      --this->m_currentTab;
      this->m_tabControl->activeTabIndex = this->m_currentTab;
    }
    this->RefreshTabs(true);

    this->HandleCase_detachdrag(sender, a, window);
    return 0;
  }
  case UM_ATTACH_CHAT_TAB: {
    if (!g_session.m_canDragWnd || this->m_tabControl->geometry.width + this->m_tabWidth > this->geometry.width - 90) {
      return 0;
    }
    int index = static_cast<UISubChatHisWnd*>(sender)->m_index;
    std::map<int, SubChatWndInfo>& windows = g_session.m_subChatWnds;
    std::map<int, SubChatWndInfo>::iterator found = windows.find(index);
    if (found == windows.end()) {
      return 0;
    }

    int count = static_cast<int>(g_session.m_noSubChatWnds.size());
    if (this->TextWidth(found->second.name.c_str(), 0, 0, 12, 0, 0) * (count + 1)
        > this->geometry.width - 90) {
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_OVER_TABSIZE)), 0xFF, 0, 0, 0);
      g_windowMgr.Promote(sender);
      return 0;
    }

    g_session.m_noSubChatWnds[count] = found->second;
    this->m_tabControl->AddTab(found->second.name.c_str(), "");
    this->m_tabWidth = this->m_tabControl->geometry.width / g_session.m_noSubChatWnds.size();
    const int key = found->first;
    windows.erase(found);
    if (key != windows.size()) {
      std::map<int, SubChatWndInfo> saved(windows);
      windows.clear();
      int renumbered = 0;
      for (found = saved.begin(); found != saved.end(); ++found, ++renumbered) {
        windows[renumbered] = found->second;
      }
    }

    int height = this->geometry.height - this->m_inputOffsetY - this->m_inputAreaHeight - 4;
    if (height < 0) {
      height = this->m_inputAreaHeight;
    }
    UIChatHisBox* box = new UIChatHisBox();
    box->Configure(0, 0, this->geometry.width - 8, height, 0);
    box->Move(-100 - this->geometry.width, -100);
    this->AddChild(box);
    box->CopyHistory(*static_cast<UISubChatHisWnd*>(g_windowMgr.retainedWindows[index])->ChatBox());
    this->m_tabs.push_back(box);
    g_windowMgr.ReleaseRetainedWindow(index);
    if (index != g_windowMgr.retainedWindows.size()) {
      std::map<int, UIWindow*> saved(g_windowMgr.retainedWindows);
      g_windowMgr.retainedWindows.clear();
      int renumbered = 0;
      for (std::map<int, UIWindow*>::iterator it = saved.begin(); it != saved.end(); ++it, ++renumbered) {
        static_cast<UISubChatHisWnd*>(it->second)->m_index = renumbered;
        g_windowMgr.retainedWindows[renumbered] = it->second;
      }
    }

    RECT rectangle;
    rectangle.left = 3;
    rectangle.top = 0;
    rectangle.right = this->m_tabControl->geometry.width + 3;
    rectangle.bottom = this->m_tabControl->geometry.height;
    this->FillSurface(0xFFFF00FF, &rectangle);
    this->m_currentTab = count;
    this->m_tabControl->activeTabIndex = count;
    this->RefreshTabs(true);
    this->ApplyHeaderLayout();
    return 0;
  }
  case UM_CHILD_CHANGED:
    if (this->geometry.height <= this->m_inputOffsetY + this->m_inputAreaHeight) {
      return 0;
    }
    if (sender == this->m_tabControl) {
      if (a != 0) {
        g_session.m_noSubChatWnds[b].name = reinterpret_cast<const char*>(a);
        this->m_tabWidth = this->m_tabControl->geometry.width / g_session.m_noSubChatWnds.size();
        g_windowMgr.SetFocus(this->m_inputEdit);
        if (UIWindow* window = g_windowMgr.LookupWindow(WID_BATTLEMSGOPTIONWND)) {
          window->SendMsg(this, UM_COMMAND, ID_OPTION, this->m_currentTab, 1, 2);
        }
      }
      RECT rectangle;
      rectangle.left = 3;
      rectangle.top = 0;
      rectangle.right = (c != 0 ? c : this->m_tabControl->geometry.width) + 3;
      rectangle.bottom = this->m_tabControl->geometry.height;
      this->FillSurface(0xFFFF00FF, &rectangle);
      this->ApplyHeaderLayout();
      this->Invalidate();
      return 0;
    } else {
      RECT rectangle;
      rectangle.left = 5;
      rectangle.top = this->m_inputOffsetY + 2;
      rectangle.right = this->geometry.width - 6;
      rectangle.bottom = this->geometry.height - this->m_inputAreaHeight - 2;
      this->FillSurface(0xFFFF00FF, &rectangle);
      return 0;
    }
  case UM_TAB:
    if (a != this->m_currentTab) {
      this->m_currentTab = a;
      this->RefreshTabs(true);
    } else {
      this->RefreshTabs(false);
    }
    return 0;
  case UM_DELETE_WHISPER_NAME: {
    std::string name(reinterpret_cast<const char*>(a));
    int countIndex[2] = {static_cast<int>(this->m_whisperEdit->history.size()), 0};
    const int& count = countIndex[0];
    int& index = countIndex[1];
    auto it = this->m_whisperEdit->history.begin();
    if (it == this->m_whisperEdit->history.end()) {
      return 0;
    }
    do {
      if (*it == name) {
        UIWhisperEditCtrl* whisperArr[1] = {this->m_whisperEdit};
        UIWhisperEditCtrl*& whisper = whisperArr[0];
        whisper->history.erase(it);
        if (this->m_whisperEdit->historyIndex == index) {
          this->m_whisperEdit->historyIndex = count - 1;
        } else if (this->m_whisperEdit->historyIndex > index) {
          this->m_whisperEdit->historyIndex = this->m_whisperEdit->historyIndex - 1;
        }
        return 0;
      }
      ++it;
      ++index;
    } while (it != this->m_whisperEdit->history.end());
    break;
  }
  case UM_COMBOBOX_SELECTED:
    switch (this->m_menuMode) {
    case CHAT_MENU_TARGET:
      g_session.m_chatTarget = a;
      switch (a) {
      case CHAT_TARGET_ALL:
        this->m_chatEdit->TextColor(0, 0, 0, 0xFFFFFFFF);
        break;
      case CHAT_TARGET_PARTY:
        this->m_chatEdit->TextColor(0x80, 0, 0x80, 0xFFFFFFFF);
        break;
      case CHAT_TARGET_GUILD:
        this->m_chatEdit->TextColor(0, 0x80, 0x80, 0xFFFFFFFF);
        break;
      case CHAT_TARGET_ALLY:
        this->m_chatEdit->TextColor(0x94, 0, 0xD3, 0xFFFFFFFF);
        break;
      }
      this->Invalidate();
      return 0;
    case CHAT_MENU_WHISPER_HISTORY: {
      std::vector<std::string>* historyPtr = &this->m_whisperEdit->history;
      int countArr[1] = {static_cast<int>(historyPtr->size())};
      const int& count = countArr[0];
      if (a >= 0 && a <= count) {
        if (a == count) {
          this->m_whisperEdit->SetText("");
        } else {
          this->m_whisperEdit->SetText((*historyPtr)[a].c_str());
        }
        this->m_whisperEdit->historyIndex = a;
      }
      g_windowMgr.SetFocus(this->m_whisperEdit);
      g_windowMgr.SetFocus(this->m_chatEdit);
      return 0;
    }
    default:
      return 0;
    }
  case UM_GET_EDIT_FOCUS:
    g_windowMgr.SetFocus(this->m_chatEdit);
    return 0;
  case UM_ADDCHAT:
  case UM_ADDCHAT2:
    if (message != UM_ADDCHAT2) {
      std::vector<std::string> lines;
      char name[25] = {};
      if (d != 0) {
        std::strcpy(name, reinterpret_cast<const char*>(d));
      }

      switch (c) {
      case CHAT_MESSAGE_GENERAL:
      case CHAT_MESSAGE_PARTY:
      case CHAT_MESSAGE_GUILD:
      case CHAT_MESSAGE_CLAN: {
        std::string text(reinterpret_cast<const char*>(a));
        const int length = static_cast<int>(std::strlen(reinterpret_cast<const char*>(a)));
        const int position = static_cast<int>(text.find(" :"));
        if (position > 0 && position < length && position < 24) {
          std::memcpy(name, reinterpret_cast<const char*>(a), position);
          name[position] = '\0';
        }
        break;
      }
      case CHAT_MESSAGE_PARTY_ITEM_PICKUP:
      case CHAT_MESSAGE_PARTY_STATUS_CHANGE: {
        const int length = static_cast<int>(std::strlen(reinterpret_cast<const char*>(a)));
        break;
      }
      }

      if (g_serviceType == ServiceGermany && std::strlen(name) > 24) {
        return 0;
      }

      if (std::strcmp(name, g_session.DecodePlayerName()) == 0) {
        name[0] = '\0';
      }

      bool hasLink = false;
      std::string plain = RemoveTextColors(reinterpret_cast<const char*>(a));
      CTagMgr* parser = g_navigationLinkParser;
      if (parser->HasLink(plain)) {
        hasLink = true;
        lines.push_back(plain);
      } else {
        WrapPlainText(
          RemoveTextColors(reinterpret_cast<const char*>(a)).c_str(), lines, 0x5E
        );
      }

      bool everyTab = false;
      if (c == CHAT_MESSAGE_ALL_TABS || (c == CHAT_MESSAGE_STANDARD && b == 0xFF)) {
        everyTab = true;
      }
      int index = 0;
      for (std::map<int, SubChatWndInfo>::iterator it = g_session.m_noSubChatWnds.begin(); it != g_session.m_noSubChatWnds.end(); ++it, ++index) {
        if ((it->second.options[c] || everyTab) && this->m_tabs[index] != nullptr) {
          static_cast<UIChatHisBox*>(this->m_tabs[index])->AddLinkRecord(reinterpret_cast<const char*>(a), b, name);
          for (unsigned int line = 0; line < lines.size(); ++line) {
            if (this->m_tabs[index]->geometry.width - 20 >= this->TextWidth(lines[line].c_str(), 0, 0, 12, 0, 0) || hasLink) {
              static_cast<UIChatHisBox*>(this->m_tabs[index])->AddText(lines[line].c_str(), b, name);
            } else {
              static_cast<UIChatHisBox*>(this->m_tabs[index])->AddTextWrapped(lines[line].c_str(), b, name);
            }
          }
        }
      }

      std::map<int, SubChatWndInfo>::iterator it = g_session.m_subChatWnds.begin();
      for (int subIndex = 0; it != g_session.m_subChatWnds.end(); ++it, ++subIndex) {
        if (it->second.options[c] || everyTab) {
          g_windowMgr.retainedWindows[subIndex]->SendMsg(this, UM_ADDCHAT, a, b, reinterpret_cast<std::intptr_t>(name), 0);
        }
      }
    }
    return 0;
  case UM_SETINFO: {
    bool reset = false;
    if (g_windowMgr.chatWndX < 0) {
      reset = true;
    }
    if (g_windowMgr.chatWndY < 0) {
      reset = true;
    }
    if (g_windowMgr.chatWndX > g_renderer->viewport.width - this->geometry.width) {
      reset = true;
    }
    if (g_windowMgr.chatWndY > g_renderer->viewport.height - this->geometry.height) {
      reset = true;
    }
    if (reset) {
      g_windowMgr.chatWndX = 0;
      g_windowMgr.chatWndY = g_renderer->viewport.height - this->geometry.height;
    }
    this->geometry.x = g_windowMgr.chatWndX;
    this->geometry.y = g_windowMgr.chatWndY;
    this->ResizeRows(g_windowMgr.chatWndStatus);
    this->Move(this->geometry.x, this->geometry.y);
    return 0;
  }
  case UM_COMMAND:
    switch (a) {
    case ID_OPTION:
      if (UIWindow* window = g_windowMgr.EnsureWindow(WID_BATTLEMSGOPTIONWND)) {
        window->SendMsg(this, UM_COMMAND, ID_OPTION, this->m_currentTab, 1, 0);
      }
      return 0;
    case ID_NAME:
      g_windowMgr.SelectWhisperName(reinterpret_cast<const char*>(b));
      return 0;
    case ID_STICK_ON:
      this->SetStickOn(1);
      return 0;
    case ID_STICK_OFF:
      this->SendMsg(this, UM_DETACH_CHAT_TAB, this->m_currentTab, 0, 0, 0);
      return 0;
    case ID_TALKTOWHOCOMBO: {
      this->m_menuMode = CHAT_MENU_TARGET;
      if (g_windowMgr.comboBoxWnd != nullptr) {
        g_windowMgr.CloseWindow(WID_COMBOBOXWND);
      }
      UIWindow* menu = g_windowMgr.EnsureWindow(WID_COMBOBOXWND);
      menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SEND_TO_ALL)), 0, 0, 0);
      menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SEND_TO_PARTY)), 0, 0, 0);
      menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SEND_TO_GUILD)), 0, 0, 0);
      menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SEND_TO_CLAN)), 0, 0, 0);
      menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_SEND_TO_ALLY)), 0, 0, 0);
      menu->SendMsg(nullptr, UM_SETCURITEM, g_session.m_chatTarget, 0, 0, 0);
      menu->Resize(112, 48);
      menu->SendMsg(nullptr, UM_SET_CALLER_WID, WID_CHATWND, 0, 0, 0);
      int x = this->geometry.width - 115;
      int y = this->geometry.height - this->m_inputAreaHeight;
      this->ToScreen(x, y);
      menu->Move(x + 1, y - 47);
      return 0;
    }
    case ID_WHISPERCOMBO: {
      this->m_menuMode = CHAT_MENU_WHISPER_HISTORY;
      if (g_windowMgr.comboBoxWnd != nullptr) {
        g_windowMgr.CloseWindow(WID_COMBOBOXWND);
      }
      const int count = static_cast<int>(this->m_whisperEdit->history.size());
      if (count != 0) {
        UIWindow* menu = g_windowMgr.EnsureWindow(WID_COMBOBOXWND);
        for (int i = 0; i < count; ++i) {
          menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(this->m_whisperEdit->history[i].c_str()), 0, 0, 0);
        }
        menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(""), 0, 0, 0);
        int height = (count + 1) * 16;
        if (height > 80) {
          height = 80;
        }
        menu->SendMsg(nullptr, UM_SETCURITEM, this->m_whisperEdit->historyIndex, 0, 0, 0);
        menu->Resize(112, height);
        menu->SendMsg(nullptr, UM_SET_CALLER_WID, WID_CHATWND, 0, 0, 0);
        int x = 0;
        int y = this->geometry.height - this->m_inputAreaHeight;
        this->ToScreen(x, y);
        menu->Move(x + 1, y - height + 1);
      } else {
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOWHISPERLIST)), 0xFF, 0, 0, 0);
      }
      return 0;
    }
    case ID_OK: {
      if (!g_windowMgr.inputSuggestionsEnabled && g_windowMgr.chatModeChanged) {
        break;
      }

      char buffer[0x16A];
      std::memset(buffer, 0, sizeof(buffer));
      std::string text(this->m_chatEdit->Text());
      std::size_t lineEndArr[1] = {text.find(10, 0)};
      const std::size_t& lineEnd = lineEndArr[0];
      if (lineEnd != std::string::npos) {
        text = text.substr(0, lineEnd);
      }

      UIChatEditCtrl* edit = this->m_chatEdit;
      if (edit->HasItemLinkTag(edit->Text()) == 1) {
        this->m_chatEdit->SetText("");
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MSG_IS_ILLEGAL_MSG)), 0xFF, 0, 0, 0);
        break;
      }

      UIItemTagOnChat* tags = this->m_chatEdit->itemTags;
      if (tags != nullptr && tags->linkedText.size() != 0) {
        text = std::string(tags->linkedText);
        this->m_chatEdit->itemTags->linkedText.clear();
        this->m_chatEdit->itemTags->ClearTags();
        if (this->m_chatEdit->LinkedText().size() != 0) {
          this->m_chatEdit->SetText("");
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MSG_IS_ILLEGAL_MSG)), 0xFF, 0, 0, 0);
          break;
        }
      }

      if (this->m_chatEdit->LinkedText().size() != 0) {
        text = static_cast<const std::string&>(this->m_chatEdit->LinkedText());
      }
      edit = this->m_chatEdit;
      if (edit->HasNaviLinkTag(edit->Text()) == 1) {
        this->m_chatEdit->SetText("");
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MSG_IS_ILLEGAL_MSG)), 0xFF, 0, 0, 0);
        break;
      }

      StringFormat(buffer, sizeof(buffer), static_cast<std::size_t>(-1), "%s", text.c_str());
      this->m_chatEdit->PushHistory();
      this->m_inputEdit = this->m_chatEdit;
      g_windowMgr.SetFocus(this->m_chatEdit);
      this->m_chatEdit->linkedText.erase();
      if (std::strlen(buffer) == 0) {
        return 0;
      }

      if (g_serviceType == ServiceAmerica && !g_session.ValidateCharacterName(buffer)) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ENGLISHONLY)), 0xFF, 0, 0, 0);
        break;
      }

      if (this->m_whisperEdit->Length() != 0 && buffer[0] != '/') {
        g_windowMgr.SetChatInputText(buffer);
        CMode* mode = g_modeMgr.currentMode;
        mode->SendMsg(MM_WHISPERMSG, reinterpret_cast<int>(this->m_whisperEdit->Text()), 0, 0, 0);
      } else if (g_session.ProcessEmotionShortcut(buffer) == 0) {
        std::string parts[3];
        int talkType;
        const int offset = g_session.GetTalkType(buffer, &talkType, parts);
        if (talkType == 0x37 || talkType == 0x1A || talkType == 0x12) {
          if (_mbsstr(reinterpret_cast<const unsigned char*>(buffer), reinterpret_cast<const unsigned char*>(s_chatItemLinkOpening.c_str())) != nullptr
              || _mbsstr(reinterpret_cast<const unsigned char*>(buffer), reinterpret_cast<const unsigned char*>(s_chatItemLinkClosing.c_str())) != nullptr) {
            g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOT_USING_TAG_TO_NAME)), 0x64FFFF, 0, 0, 0);
            break;
          }
        }
        if (offset != -1) {
          g_windowMgr.SetChatInputText(buffer + offset);
        }
        g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, talkType, reinterpret_cast<int>(parts), 0, 0);
      }
      return 0;
    }
    case ID_HIS:
      this->SendMsg(nullptr, UM_TOGGLEPUSH, 0, 0, 0, 0);
      return 0;
    case ID_ADD_CHAT_TAB: {
      int noSubCount = static_cast<int>(g_session.m_noSubChatWnds.size());
      int subCount = static_cast<int>(g_session.m_subChatWnds.size());
      int totalArr[1] = {noSubCount + subCount};
      const int& total = totalArr[0];
      if (total == this->m_maxTabs) {
        g_windowMgr.Confirm(LookupMessage(MSI_FAILED_ADD_TAB), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }

      SubChatWndInfo info;
      std::memset(info.options, 0, sizeof(info.options));
      info.height = 0;
      info.width = 0;
      info.x = 0;
      info.y = 0;
      info.name = "NewTab_";
      char number[12];
      info.name += _itoa(total + 1, number, 10);
      if ((noSubCount + 1) * this->m_tabWidth <= this->geometry.width - 90) {
        g_session.m_noSubChatWnds[noSubCount] = info;
        this->m_tabControl->AddTab(info.name.c_str(), "");
        this->m_tabWidth = this->m_tabControl->geometry.width / g_session.m_noSubChatWnds.size();
        UIChatHisBox* box = new UIChatHisBox();
        static_cast<UIChatHisBox*>(box)->Configure(
          0, 0, this->geometry.width - 8, this->geometry.height - this->m_inputAreaHeight - this->m_inputOffsetY - 4, 0
        );
        box->Move(-100 - this->geometry.width, -100);
        this->AddChild(box);
        this->m_tabs.push_back(box);

        RECT rectangle;
        rectangle.left = 3;
        rectangle.top = 0;
        rectangle.right = this->m_tabControl->geometry.width + 3;
        rectangle.bottom = this->m_tabControl->geometry.height;
        this->FillSurface(0xFFFF00FF, &rectangle);
        this->m_currentTab = noSubCount;
        this->m_tabControl->activeTabIndex = noSubCount;
        this->RefreshTabs(true);
        this->ApplyHeaderLayout();
      } else {
        g_session.m_subChatWnds[subCount] = info;
        g_windowMgr.OpenSubChatWindow(static_cast<int>(g_windowMgr.retainedWindows.size()), -1, -1, 0, 0);
      }
    }
      break;
    case ID_MINI: {
      std::map<int, SubChatWndInfo>& names = g_session.m_noSubChatWnds;
      if (names.size() <= 1) {
        return 0;
      }
      std::map<int, SubChatWndInfo>::iterator found = names.find(this->m_currentTab);
      if (found == names.end()) {
        return 0;
      }
      const int key = found->first;
      names.erase(found);
      if (key != names.size()) {
        std::map<int, SubChatWndInfo> saved(names);
        names.clear();
        int index = 0;
        for (found = saved.begin(); found != saved.end(); ++found, ++index) {
          names[index] = found->second;
        }
      }

      std::vector<UIChatHisBox*>::iterator tab = this->m_tabs.begin() + this->m_currentTab;
      if (tab != this->m_tabs.end()) {
        this->RemoveChild(*tab, 1);
        this->m_tabs.erase(tab);
      }
      this->m_tabControl->RemoveTab(this->m_currentTab);
      this->m_tabWidth = this->m_tabControl->geometry.width / names.size();

      RECT rectangle;
      rectangle.left = 3;
      rectangle.top = 0;
      rectangle.right = this->m_tabWidth + this->m_tabControl->geometry.width + 3;
      rectangle.bottom = this->m_tabControl->geometry.height;
      this->FillSurface(0xFFFF00FF, &rectangle);
      if (this->m_currentTab > 0) {
        --this->m_currentTab;
        this->m_tabControl->activeTabIndex = this->m_currentTab;
      }
      this->RefreshTabs(true);
      this->ApplyHeaderLayout();
      if (UIWindow* window = g_windowMgr.LookupWindow(WID_BATTLEMSGOPTIONWND)) {
        window->SendMsg(this, UM_COMMAND, ID_OPTION, this->m_currentTab, 1, 1);
      }
      return 0;
    }
    default:
      return 0;
    }
    break;
  case UM_RESIZE:
    switch (a) {
    case 2:
      if (g_windowMgr.chatWndStickOn != 0) {
        const int top = this->m_inputOffsetY + 56;
        if (c >= top) {
          int rows = (c - top) / 14 + 1;
          if (rows > 15) {
            rows = 15;
          }
          if (this->geometry.state != rows) {
            this->ResizeRows(rows);
          }
        } else if (this->geometry.state != 0) {
          this->ResizeRows(0);
        }
      }
      break;
    }
    return 0;
  case UM_TOGGLEPUSH:
    if (g_windowMgr.chatWndStickOn != 0) {
      int rows = a == 0 ? 1 : -1;
      if (this->geometry.state != 0) {
        rows = this->geometry.state + rows * 3;
      }
      if (rows > 0) {
        rows = rows / 3 * 3 + 1;
      } else if (this->geometry.state != 0) {
        rows = 0;
      }
      this->ResizeRows(rows);
    }
    return 0;
  case UM_PAGEDOWNPUSH: {
    UIListBox* tab = static_cast<UIListBox*>(this->m_tabs[this->m_currentTab]);
    if (tab != nullptr && tab->verticalOverflow != 0) {
      if (HIBYTE(GetKeyState(VK_CONTROL))) {
        int linesArr[1] = {tab->LineCount()};
        const int& lines = linesArr[0];
        tab->SendMsg(nullptr, UM_SCROLLVERT, lines, 0, 0, 0);
      } else {
        tab->SendMsg(nullptr, UM_SCROLLVERTPAGEDOWN, 0, 0, 0, 0);
      }
    }
    return 0;
  }
  case UM_PAGEUPPUSH: {
    UIListBox* tab = static_cast<UIListBox*>(this->m_tabs[this->m_currentTab]);
    if (tab != nullptr && tab->verticalOverflow != 0) {
      if (HIBYTE(GetKeyState(VK_CONTROL))) {
        int linesArr[1] = {tab->LineCount()};
        const int& lines = linesArr[0];
        tab->SendMsg(nullptr, UM_SCROLLVERT, -lines, 0, 0, 0);
      } else {
        tab->SendMsg(nullptr, UM_SCROLLVERTPAGEUP, 0, 0, 0, 0);
      }
    }
    return 0;
  }
  case UM_CHANGESTATUS:
    this->ResizeRows(a);
    return 0;
  case UM_OPENCHATWND:
    if (g_windowMgr.chatWndStickOn != 0 && this->geometry.state == 0) {
      this->ResizeRows(1);
    }
    return 0;
  default:
    return this->UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
  return 0;
}

template std::_Tree_unchecked_const_iterator<std::map<int, UIWindow*>::_Mybase::_Scary_val>& std::_Tree_unchecked_const_iterator<std::map<int, UIWindow*>::_Mybase::_Scary_val>::operator++() noexcept;

template std::map<int, UIWindow*>::map(const std::map<int, UIWindow*>&);
