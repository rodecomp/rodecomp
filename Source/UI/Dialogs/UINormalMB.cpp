#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Window/UIEnums.h"
#include "Contents/Skin/SkinMgr.h"
#include "UI/Dialogs/UINormalMB.h"
#include "Contents/Tables/MessageTable.h"
#include "Render/Renderer.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Buttons/UIStaticBitmap.h"
#include "UI/Window/UIWindowMgr.h"

#include "Resource/MSGSTRINGID.h"
#include <windows.h>

// OFFSET: 0x00946C00
// FUNCTION: fn_12851
UINormalMB::UINormalMB() : UIFrameWnd(0), m_owner(nullptr), m_viewer(nullptr), m_keepOpen(0) {
}

// OFFSET: 0x0094D840
// FUNCTION: fn_12906
void UINormalMB::Paint() {
  this->DrawTitleBar(true, this->m_title.c_str(), 0);
  this->DrawPanelBackground(17, 0, "");
}

// OFFSET: 0x00950740
// FUNCTION: fn_12943
int UINormalMB::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND: {
    const auto action = this->m_actions.find(a);

    if (action != this->m_actions.end()) {
      action->second();
    } else {
      if (this->m_owner) {
        this->m_owner->SendMsg(this, UM_COMMAND, ID_MESSAGEBOX_RESULT, a, 0, 0);
      }

      if (this->m_keepOpen) {
        g_windowMgr.modalResponse = a;
        return 0;
      }
    }

    g_windowMgr.Schedule(this);
    return 0;
  }

  case UM_CHANGEMSG:
    this->m_viewer->Clear();
    this->m_viewer->SendMsg(nullptr, UM_SETTEXT, a, 38, 0, 0);
    return 0;

  default:
    return this->UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
}


// OFFSET: 0x009487B0
// FUNCTION: fn_12880
void UINormalMB::Create(UIWindow* owner, const char* text, int type, bool defaultAccept, const char* title, int width, int height, const char* icon) {
  this->m_owner = owner;
  this->m_message = text;
  if (!title) {
    this->m_title = LookupMessage(MSI_NORMAL_MESSAGEBOX_CAPTION);
  } else {
    this->m_title = title;
  }

  this->SetSize(width, height);
  this->OnCreate(width, height);
  this->OnSize(width, height);
  this->Move(static_cast<int>((g_renderer->viewport.width - width) * 0.5), static_cast<int>((g_renderer->viewport.height - height) * 0.5));

  int inset = 0;

  if (icon) {
    auto* image = new UIStaticBitmap();
    image->SetBitmap(icon);
    image->SetSize(image->geometry.width, image->geometry.height);
    image->Move(10, 22);
    this->AddChild(image);
    inset = image->geometry.width + image->geometry.x;
  }

  this->m_viewer = new UITextViewer();
  this->m_viewer->Configure(inset + 10, 22, width - inset - 20, height - 55, 0);
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  const COLORREF rgb = RGB(red, green, blue);
  this->m_viewer->SetBackgroundColor(rgb | 0xFF000000u);
  this->AddChild(this->m_viewer);
  this->m_viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(this->m_message.c_str()), static_cast<int>(width / 7.5), 0, 0);

  constexpr const char* cancelPressed = "유저인터페이스\\btn_cancel_b.bmp";
  constexpr const char* cancelHover = "유저인터페이스\\btn_cancel_a.bmp";
  constexpr const char* cancel = "유저인터페이스\\btn_cancel.bmp";
  constexpr const char* okPressed = "유저인터페이스\\btn_ok_b.bmp";
  constexpr const char* okHover = "유저인터페이스\\btn_ok_a.bmp";
  constexpr const char* ok = "유저인터페이스\\btn_ok.bmp";

  switch (type) {
  case MESSAGE_BOX_CANCEL:
    [this](const char* normal, const char* hover, const char* pressed, int x, int y, int id) {
      auto* button = new UIBitmapButton();
      button->SetBitmap(normal, 0, 0);
      button->SetBitmap(hover, 1, 0);
      button->SetBitmap(pressed, 2, 0);
      button->SetSize(button->BitmapWidth(), button->BitmapHeight());
      button->Move(x, y);
      button->SetId(id);
      this->AddChild(button);
    }(cancel, cancelHover, cancelPressed, width - 46, height - 24, ID_CANCEL);
    this->m_message0 = ID_CANCEL;
    break;

  case MESSAGE_BOX_OK:
    [this](const char* normal, const char* hover, const char* pressed, int x, int y, int id) {
      auto* button = new UIBitmapButton();
      button->SetBitmap(normal, 0, 0);
      button->SetBitmap(hover, 1, 0);
      button->SetBitmap(pressed, 2, 0);
      button->SetSize(button->BitmapWidth(), button->BitmapHeight());
      button->Move(x, y);
      button->SetId(id);
      this->AddChild(button);
    }(ok, okHover, okPressed, width - 46, height - 24, ID_OK);
    this->m_message0 = ID_OK;
    break;

  case MESSAGE_BOX_YES_NO:
    [this](const char* normal, const char* hover, const char* pressed, int x, int y, int id) {
      auto* button = new UIBitmapButton();
      button->SetBitmap(normal, 0, 0);
      button->SetBitmap(hover, 1, 0);
      button->SetBitmap(pressed, 2, 0);
      button->SetSize(button->BitmapWidth(), button->BitmapHeight());
      button->Move(x, y);
      button->SetId(id);
      this->AddChild(button);
    }(ok, okHover, okPressed, width - 91, height - 24, ID_YES);
    [this](const char* normal, const char* hover, const char* pressed, int x, int y, int id) {
      auto* button = new UIBitmapButton();
      button->SetBitmap(normal, 0, 0);
      button->SetBitmap(hover, 1, 0);
      button->SetBitmap(pressed, 2, 0);
      button->SetSize(button->BitmapWidth(), button->BitmapHeight());
      button->Move(x, y);
      button->SetId(id);
      this->AddChild(button);
    }(cancel, cancelHover, cancelPressed, width - 46, height - 24, ID_NO);
    this->m_message1 = ID_NO;
    this->m_message0 = defaultAccept ? ID_YES : ID_NO;
    break;

  default:
    break;
  }
}

// OFFSET: 0x00947840
// FUNCTION: fn_51243
UINormalMB::~UINormalMB() = default;
