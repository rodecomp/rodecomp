#include "UI/Window/WindowId.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Chat/UISubChatHisWnd.h"
#include "UI/Window/InputFocus.h"
#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Window/UIResizer.h"
#include "Client/Session/Session.h"
#include "UI/Lists/UIChatHisBox.h"
#include "UI/Lists/UITabControl.h"
#include "UI/Buttons/UIBitmapButton.h"

// OFFSET: 0x0091E7E0
// FUNCTION: fn_12628
bool UINewChatWnd::SuggestionsVisible() const {
  return (this->m_suggestions ? this->m_suggestions->geometry.visible : 0) != 0;
}

// OFFSET: 0x0093D270
// FUNCTION: fn_12767
void UINewChatWnd::ShowSuggestions(std::uint8_t visible) {
  UIWindow* child = this->m_suggestions;
  if (!child) {
    return;
  }

  child->Show(visible);
  if (visible != 0) {
    this->RemoveChild(child, 0);
    if (!this->FindUid(child->Uid())) {
      this->AddChild(child);
    }
  }
}

// OFFSET: 0x009338F0
// FUNCTION: fn_12731
void UISubChatHisWnd::ApplyButtonLayout() {
  if (!g_session.m_canDragWnd) {
    this->m_miniButton->Move(-100, -100);
    this->m_stickButton->Move(-100, -100);
    UIWindow* button = this->m_optionButton;
    button->Move(this->geometry.width - button->geometry.width - 2, 4);
    return;
  }

  UIWindow* button = this->m_miniButton;
  int x = this->geometry.width - button->geometry.width - 2;
  button->Move(x, 4);

  button = this->m_stickButton;
  x -= (button->geometry.width + 2);
  button->Move(x, 4);

  button = this->m_optionButton;
  x -= (button->geometry.width + 2);
  button->Move(x, 4);
}

namespace {
// INLINED
void LayoutInputEdits(UINewChatWnd* wnd, UIWindow& chat) {
  wnd->m_whisperEdit->Move(6, chat.geometry.height - wnd->m_inputAreaHeight + 4);
  wnd->m_chatEdit->Move(110, chat.geometry.height - wnd->m_inputAreaHeight + 4);
  UIWindow* child = wnd->m_inputResizer;
  child->Move(3, chat.geometry.height - child->geometry.height);
}

}

// OFFSET: 0x0093D2C0
// FUNCTION: fn_12768
void UINewChatWnd::ResizeRows(int count) {
  if (g_windowMgr.comboBoxWnd) {
    g_windowMgr.CloseWindow(WID_COMBOBOXWND);
  }

  UIWindow& chat = *this;
  auto& headerButton = this->m_headerButton;
  if (g_windowMgr.Capture() == &chat) {
    return;
  }

  int rowCount = count <= 15 ? count : 0;
  if (rowCount < 0) {
    rowCount = 15;
  }
  chat.geometry.state = rowCount;
  chat.Invalidate();
  const int previousHeight = chat.geometry.height;
  if (rowCount != 0) {
    const int height = this->m_inputAreaHeight + (rowCount + 3) * 14 + this->m_inputOffsetY;
    chat.Resize(chat.geometry.width, height);
    chat.Move(chat.geometry.x, chat.geometry.y - height + previousHeight);

    int index = 0;
    for (std::vector<UIChatHisBox*>::iterator it = this->m_tabs.begin(); it != this->m_tabs.end(); ++it, ++index) {
      (*it)->Resize(chat.geometry.width - 8, height - this->m_inputOffsetY - this->m_inputAreaHeight - 4);
      (*it)->Invalidate();

      if (index == this->m_currentTab) {
        (*it)->Move(5, this->m_inputOffsetY + 2);
      } else {
        (*it)->Move(-100 - chat.geometry.width, -100);
      }
    }

    chat.Invalidate();
    LayoutInputEdits(this, chat);
    headerButton->Move(this->m_tabWidth * 2 + 4, 4);
    this->m_chatModeButton->Move(this->m_tabWidth * 2 + 19, 4);
    this->m_tabControl->Move(3, 0);
    {
      const int base = chat.geometry.height - this->m_inputAreaHeight;
      const POINT positions[] = {{97, base + 3}, {586, base + 7}, {572, base + 7}};
      for (int index = 0; index < 3; ++index) {
        this->m_inputButtons[index]->Move(positions[index].x, positions[index].y);
      }
    }
  } else {
    const int height = this->m_inputAreaHeight;
    chat.Resize(chat.geometry.width, height);
    chat.Move(chat.geometry.x, chat.geometry.y - height + previousHeight);

    for (std::vector<UIChatHisBox*>::iterator it = this->m_tabs.begin(); it != this->m_tabs.end(); ++it) {
      (*it)->Move(-100 - chat.geometry.width, -100);
    }

    LayoutInputEdits(this, chat);
    headerButton->Move(-100, -100);
    this->m_chatModeButton->Move(-100, -100);
    this->m_tabControl->Move(-100, -100);
    {
      const int base = chat.geometry.height - this->m_inputAreaHeight;
      const POINT positions[] = {{97, base + 3}, {586, base + 7}, {572, base + 7}};
      for (int index = 0; index < 3; ++index) {
        this->m_inputButtons[index]->Move(positions[index].x, positions[index].y);
      }
    }
  }

  if (this->m_suggestions) {
    UIWindow* edit = this->m_chatEdit;
    this->m_suggestions->Move(edit->geometry.x, edit->geometry.y - this->m_suggestions->geometry.height);
  }

  this->ApplyHeaderLayout();
  this->ApplyInputLayout();
}
