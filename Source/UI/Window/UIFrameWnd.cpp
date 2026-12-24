#include "Client/Replay/Replay.h"
#include "Client/Mode/CMode.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/ReplayChunkTag.h"
#include "UI/Window/UIWindowMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Tables/MessageTable.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/Window/InputFocus.h"
#include "UI/Shop/UIBank_NewWnd.h"
#include "Render/DX7/RenderSystemDX7.h"
#include "UI/Layout/SnapMgr.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Replay/UIReplayButton.h"
#include "UI/Acceptance/UIJoinPartyAcceptWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Chat/UIChatRoomWnd.h"
#include "UI/Dialogs/UICntWnd.h"
#include "UI/Status/UIHomunInfoWnd.h"
#include "UI/Login/UILoginOTPWnd.h"
#include "UI/Login/UILoginWnd.h"
#include "UI/Login/UIMakeCharWnd.h"
#include "UI/Login/UISelectServerWnd.h"
#include "UI/Dialogs/UIMessageBox.h"
#include "UI/Dialogs/UIMessageBoxAutoreturn.h"
#include "UI/Dialogs/UITalkboxTrapInputWnd.h"
#include "UI/Status/UIPetInfoWnd.h"
#include "UI/Status/UIMerInfoWnd.h"
#include "UI/Dialogs/UINormalMB.h"
#include "UI/Monster/UIMonsterInfoWnd.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeEvents.h"
#include "Client/Input/InputCharset.h"
#include "Client/Input/Mouse.h"
#include "UI/Replay/UIReplayListBox.h"
#include "UI/Replay/UIReplayControlWnd.h"
#include "UI/Replay/UISelectReplayDataWnd.h"
#include "UI/Replay/UIReplayRECControlWnd.h"
#include "UI/Dialogs/UINoticeWnd.h"
#include "UI/Window/UIFrameWnd.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/Tables/TipOfTheDay.h"
#include "Network/TextEncoding.h"
#include "Render/Renderer.h"
#include "UI/Chat/UIChatRoomTitle.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Lists/UIMemberListBox.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Text/TextWrapping.h"
#include "UI/Window/UIResizer.h"
#include "UI/Login/UINewSelectCharWnd.h"

#include "Resource/MSGSTRINGID.h"
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <intrin.h>
#include <mbstring.h>
#include <string>
#include <windows.h>
#include <timeapi.h>

// OFFSET: 0x008A3700
// FUNCTION: fn_11657
UIFrameWnd::UIFrameWnd(unsigned char cached)
    : UIWindow(cached), m_dragX(0), m_dragY(0), m_message0(600), m_message1(600) {
}

// OFFSET: 0x008A4D10
// FUNCTION: fn_45806
UIChatRoomWnd::~UIChatRoomWnd() = default;

// OFFSET: 0x008A4E00
// FUNCTION: fn_11677
UICntWnd::~UICntWnd() = default;

// OFFSET: 0x008A4E90
// FUNCTION: fn_11678
UIFrameWnd::~UIFrameWnd() = default;

// OFFSET: 0x008A5430
// FUNCTION: fn_51351
UINoticeWnd::~UINoticeWnd() = default;

// OFFSET: 0x008A4F10
// FUNCTION: fn_49332
// OFFSET: 0x008A6180
// FUNCTION: fn_11693
UIHomunInfoWnd::~UIHomunInfoWnd() {
  if (this->feedConfirmation) {
    g_windowMgr.Schedule(this->feedConfirmation);
  }
}

// OFFSET: 0x008A5050
// FUNCTION: fn_11679
__declspec(noinline) UILoginWnd::~UILoginWnd() = default;

// OFFSET: 0x008A50F0
// FUNCTION: fn_51358
UIMakeCharWnd::~UIMakeCharWnd() = default;

// OFFSET: 0x008A5190
// FUNCTION: fn_51366
UIMerInfoWnd::~UIMerInfoWnd() = default;

// OFFSET: 0x008A5220
// FUNCTION: fn_11680
__declspec(noinline) UIMessageBox::~UIMessageBox() = default;

// OFFSET: 0x008A52E0
// FUNCTION: fn_51350
UIMessageBoxAutoreturn::~UIMessageBoxAutoreturn() = default;

// OFFSET: 0x008A5390
// FUNCTION: fn_51361
UIMonsterInfoWnd::~UIMonsterInfoWnd() = default;

// OFFSET: 0x008A54C0
// FUNCTION: fn_11681
UIPetInfoWnd::~UIPetInfoWnd() {
  if (this->feedConfirmationWnd) {
    g_windowMgr.Schedule(this->feedConfirmationWnd);
  }
}

// OFFSET: 0x008A5580
// FUNCTION: fn_48546
UIReplayButton::~UIReplayButton() = default;

// OFFSET: 0x008A55D0
// FUNCTION: fn_51363
UIReplayControlWnd::~UIReplayControlWnd() = default;

// OFFSET: 0x008A5660
// FUNCTION: fn_48547
UIReplayListBox::~UIReplayListBox() = default;

// OFFSET: 0x008A56B0
// FUNCTION: fn_46403
__declspec(noinline) UIReplayRECControlWnd::~UIReplayRECControlWnd() {
  this->recordStart = 0;
  this->mode = 0;
}

// OFFSET: 0x008A5760
// FUNCTION: fn_51364
UISelectReplayDataWnd::~UISelectReplayDataWnd() = default;

// OFFSET: 0x008A57F0
// FUNCTION: fn_51360
UISelectServerWnd::~UISelectServerWnd() = default;

// OFFSET: 0x008A5890
// FUNCTION: fn_51353
UITalkboxTrapInputWnd::~UITalkboxTrapInputWnd() = default;

// OFFSET: 0x005C4640
// FUNCTION: fn_03570
bool UIFrameWnd::IsFrameWnd() {
  return true;
}

// OFFSET: 0x008AD150
// FUNCTION: fn_11735
void UIFrameWnd::Move(int x, int y) {
  this->geometry.Move(x, y);
  this->RefreshSnap();
}

// OFFSET: 0x008BB3F0
// FUNCTION: fn_11797
void UIFrameWnd::StoreMoveOrigin() {
  this->m_originX = this->geometry.x;
  this->m_originY = this->geometry.y;
}

// OFFSET: 0x008AD170
// FUNCTION: fn_11736
void UIFrameWnd::MoveFromOrigin(int dx, int dy) {
  this->geometry.x = this->m_originX + dx;
  this->geometry.y = this->m_originY + dy;
}

// INLINED
static __forceinline void RaiseWindow(UIWindow* window) {
  if (g_windowMgr.lastWindowId != window->geometry.id) {
    g_windowMgr.BringToFront(window->geometry.id);
    g_windowMgr.lastWindowId = window->geometry.id;
  }
}

// OFFSET: 0x008BA1E0
// FUNCTION: fn_11779
void UIFrameWnd::OnLBtnDown(int x, int y) {
  if (this == nullptr) {
    return;
  }

  RaiseWindow(this);
  g_windowMgr.SetCapture(this);
  int screen[2];
  screen[1] = x;
  screen[0] = y;
  this->ToScreen(screen[1], screen[0]);
  this->m_dragX = screen[1];
  this->m_dragY = screen[0];
  this->m_originX = this->geometry.x;
  this->m_originY = this->geometry.y;
  this->geometry.targetAlpha = 128;
  this->geometry.alphaStart = timeGetTime();
  g_snapMgr.CaptureOrigins(this);
}

// OFFSET: 0x008BA510
// FUNCTION: fn_11786
void UIFrameWnd::OnMouseMove(int x, int y) {
  if (g_windowMgr.Capture() != this || x <= -g_configuredScreenWidth || y <= -g_configuredScreenHeight) {
    return;
  }

  int screenX = x;
  int screenY = y;
  int ownX, ownY;
  this->ToScreen(screenX, screenY);
  const int dx = screenX - this->m_dragX;
  const int dy = screenY - this->m_dragY;

  if (!g_snapMgr.Contains(this)) {
    this->Move(this->m_originX + dx, this->m_originY + dy);
  } else {
    this->MoveFromOrigin(dx, dy);
    g_windowMgr.ConstrainSnap(this, ownX, ownY, 0);
    int groupX = dx, groupY = dy;
    g_snapMgr.ConstrainGroup(this, groupX, groupY);

    if (std::abs(groupX) < std::abs(ownX)) {
      groupX = ownX;
    }

    if (std::abs(groupY) < std::abs(ownY)) {
      groupY = ownY;
    }

    this->MoveFromOrigin(dx + groupX, dy + groupY);
    g_windowMgr.StoreSnapRectangle(this);
    g_snapMgr.MoveConnected(this, dx + groupX, dy + groupY);
  }
}

// OFFSET: 0x008BA3C0
// FUNCTION: fn_11783
void UIFrameWnd::OnMouseHover(int, int) {
}

// OFFSET: 0x008BA2C0
// FUNCTION: fn_11781
void UIFrameWnd::OnLBtnUp(int, int) {
  if (g_windowMgr.Capture() != this) {
    return;
  }

  g_windowMgr.lastWindowId = -1;
  this->geometry.targetAlpha = 255;
  this->geometry.alphaStart = timeGetTime();
  g_windowMgr.ReleaseCapture();
  g_snapMgr.Refresh(this);
}

// OFFSET: 0x008BB340
// FUNCTION: fn_11796
void UIFrameWnd::RefreshSnap() {
  int x, y;
  g_windowMgr.ConstrainSnap(this, x, y, 0);
  this->geometry.x += x;
  this->geometry.y += y;
  g_windowMgr.StoreSnapRectangle(this);
}

// OFFSET: 0x008BDC90
// FUNCTION: fn_11802
int UIFrameWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_DEFPUSH:
    if (this->m_message0) {
      this->SendMsg(this, UM_COMMAND, this->m_message0, 0, 0, 0);
    }
    break;
  case UM_CANCELPUSH:
    if (this->m_message1) {
      this->SendMsg(this, UM_COMMAND, this->m_message1, 0, 0, 0);
    }
    break;
  case UM_TEXT_LBTN_UP:
    if (c > 0) {
      if (UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND)) {
        window->SendMsg(nullptr, UM_ITEMEXPLANATION, c, 0, 0, 0);
      }
    }
    break;
  default:
    return this->UIWindow::SendMsg(sender, message, a, b, c, d);
  }
  return 0;
}

// OFFSET: 0x005C4420
// FUNCTION: fn_03559
std::vector<unsigned char> UIFrameWnd::GetReplayData() {
  return {};
}

// OFFSET: 0x005C44F0
// FUNCTION: fn_03562
int UIFrameWnd::GetWindowType() {
  return WINDOW_TYPE_FRAME;
}

// OFFSET: 0x008CEF10
// FUNCTION: fn_12074
UIBitmapButton* UIFrameWnd::AddBaseButton() {
  UIBitmapButton* button = new UIBitmapButton();
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_base_off.bmp", BUTTON_STATE_NORMAL, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_base_on.bmp", BUTTON_STATE_HOVER, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_base_on.bmp", BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(3, 3);
  this->AddChild(button);

  return button;
}

// OFFSET: 0x008CEFD0
// FUNCTION: fn_12075
UIBitmapButton* UIFrameWnd::AddBigCloseButton(const char* tooltip, int width) {
  if (width == 0) {
    width = this->geometry.width;
  }

  UIBitmapButton* button = new UIBitmapButton();
  button->SetBitmap("유저인터페이스\\basic_interface\\big_sys_close_off.bmp", BUTTON_STATE_NORMAL, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\big_sys_close_on.bmp", BUTTON_STATE_HOVER, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\big_sys_close_on.bmp", BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(width - button->BitmapWidth(), 0);
  button->SetId(ID_CLOSE);
  button->SetTooltip(tooltip);
  this->AddChild(button);

  return button;
}

// OFFSET: 0x008CF0C0
// FUNCTION: fn_12076
UIBitmapButton* UIFrameWnd::AddCloseButton(const char* tooltip, int width) {
  if (width == 0) {
    width = this->geometry.width;
  }

  UIBitmapButton* button = new UIBitmapButton();
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_close_off.bmp", BUTTON_STATE_NORMAL, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_close_on.bmp", BUTTON_STATE_HOVER, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_close_on.bmp", BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(width - 14, 3);
  button->SetId(ID_CLOSE);
  button->SetTooltip(tooltip);
  this->AddChild(button);

  return button;
}

// OFFSET: 0x008CF1B0
// FUNCTION: fn_45662
UIBitmapButton* UIFrameWnd::AddMaximizeButton(const char* tooltip, int width) {
  if (width == 0) {
    width = this->geometry.width;
  }

  UIBitmapButton* button = new UIBitmapButton();
  button->SetBitmap("유저인터페이스\\renewalparty\\btn_titlebar_maximum_out.bmp", BUTTON_STATE_NORMAL, 0);
  button->SetBitmap("유저인터페이스\\renewalparty\\btn_titlebar_maximum_over.bmp", BUTTON_STATE_HOVER, 0);
  button->SetBitmap("유저인터페이스\\renewalparty\\btn_titlebar_maximum_press.bmp", BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(width - 28, 3);
  button->SetId(ID_RESTORE_PARTY_LIST);
  button->SetTooltip(tooltip);
  this->AddChild(button);
  return button;
}

// OFFSET: 0x008CF2A0
// FUNCTION: fn_12077
UIBitmapButton* UIFrameWnd::AddMinimizeButton(const char* tooltip, int width) {
  if (width == 0) {
    width = this->geometry.width;
  }

  UIBitmapButton* button = new UIBitmapButton();
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_mini_off.bmp", BUTTON_STATE_NORMAL, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_mini_on.bmp", BUTTON_STATE_HOVER, 0);
  button->SetBitmap("유저인터페이스\\basic_interface\\sys_mini_on.bmp", BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(width - 28, 3);
  button->SetId(ID_MINI);
  button->SetTooltip(tooltip);
  this->AddChild(button);

  return button;
}

// OFFSET: 0x008CF390
// FUNCTION: fn_12078
UIBitmapButton* UIFrameWnd::AddBitmapButton(int id, int x, int y, const char* name, const char* tooltip) {
  if (!name) {
    return nullptr;
  }

  UIBitmapButton* button = new UIBitmapButton();
  std::string path = "유저인터페이스\\";
  path += name;
  button->SetBitmap((path + "_out" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
  button->SetBitmap((path + "_over" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
  button->SetBitmap((path + "_press" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(x, y);
  button->SetId(id);
  button->SetTooltip(tooltip);
  this->AddChild(button);

  return button;
}

// OFFSET: 0x008CF870
// FUNCTION: fn_12079
UIBitmapButton* UIFrameWnd::AddNumberedButton(int id, int x, int y, const char* name, const char* tooltip, bool prefix) {
  if (!name) {
    return nullptr;
  }

  UIBitmapButton* button = new UIBitmapButton();
  std::string path;
  if (prefix) {
    path += "유저인터페이스\\";
  }
  path += name;
  button->SetBitmap((path + "_1" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
  button->SetBitmap((path + "_2" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
  button->SetBitmap((path + "_3" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(x, y);
  button->SetId(id);
  button->SetTooltip(tooltip);
  this->AddChild(button);

  return button;
}

// OFFSET: 0x008CFE50
// FUNCTION: fn_12080
UICheckBox* UIFrameWnd::AddStyledCheckBox(int id, int width, int height, const char* text, int x, int y, bool checked, const char* tooltip, int fontHeight,
  std::uint32_t color, const char* checkedImage, const char* uncheckedImage
) {
  UICheckBox* checkBox = new UICheckBox();
  checkBox->SetSize(width, height);
  checkBox->SetImages(
    checkedImage ? checkedImage : "유저인터페이스\\checkbox_1.bmp", uncheckedImage ? uncheckedImage : "유저인터페이스\\checkbox_0.bmp", text
  );
  checkBox->Move(x, y);
  checkBox->SetId(id);
  checkBox->SetChecked(checked);
  checkBox->SetTooltip(tooltip);
  checkBox->m_fontHeight = fontHeight;
  checkBox->m_color = color;
  this->AddChild(checkBox);

  return checkBox;
}

// OFFSET: 0x008CFF40
// FUNCTION: fn_12081
UICheckBox* UIFrameWnd::AddCheckBox(int id, int width, int height, const char* text, int x, int y, int checked, const char* tooltip) {
  UICheckBox* checkBox = new UICheckBox();
  checkBox->SetSize(width, height);
  checkBox->SetImages("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp", text);
  checkBox->Move(x, y);
  checkBox->SetId(id);
  checkBox->SetChecked(checked);
  checkBox->SetTooltip(tooltip);
  this->AddChild(checkBox);

  return checkBox;
}

// OFFSET: 0x008BA280
// FUNCTION: fn_11780
void UIReplayListBox::OnLBtnDown(int x, int y) {
  this->selected = this->LineAt(x, y);
  this->Invalidate();
  this->parent->SendMsg(nullptr, UM_SET_TARGET, 0, 0, 0, 0);
}

// OFFSET: 0x008BA500
// FUNCTION: fn_11785
void UINoticeWnd::OnMouseHover(int, int) {
}

// OFFSET: 0x008BA310
// FUNCTION: fn_11782
void UIReplayButton::OnLBtnUp(int x, int y) {
  if (this->m_disabled != 0 || g_windowMgr.Capture() != this) {
    return;
  }

  if (x < 0 || x >= this->geometry.width || y < 0 || y >= this->geometry.height) {
    this->geometry.state = 0;
  } else {
    this->geometry.state = 1;
    if (this->parent) {
      this->parent->SendMsg(this, UM_COMMAND, this->geometry.id, this->m_argument, 0, 0);
      this->parent->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
    } else {
      g_modeMgr.currentMode->SendMsg(MM_COMMAND, this->geometry.id, this->m_argument, 0, 0);
    }
  }

  this->Invalidate();
  g_windowMgr.ReleaseCapture();
}

// OFFSET: 0x008BA3D0
// FUNCTION: fn_11784
void UIMonsterInfoWnd::OnMouseHover(int x, int y) {
  if (x < 161 || x > 259 || y < 31 || y > 41) {
    return;
  }

  int screen[2] = {0, 0};
  this->ToScreen(screen[0], screen[1]);
  std::string name = g_modeMgr.GetGameMode()->ActorName(g_session.m_monsterInfoActorId);
  const std::size_t mark = name.find("#", 0);
  if (mark != std::string::npos) {
    name.erase(mark, name.size());
  }

  if (this->TextWidth(name.c_str(), 0, 0, 12, 0, 0) > 100) {
    CMode* mode = g_modeMgr.currentMode;
    const int tipX = screen[0] + x;
    y += screen[1];
    mode->ShowTooltip(name.c_str(), tipX, y, -1, false, true);
  }
}

// OFFSET: 0x008BB410
// FUNCTION: fn_11798
int UIAllyGuildAcceptWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    switch (a) {
    case ID_OK:
      g_windowMgr.CloseWindow(WID_ALLYGUILDACCEPTWND);
      g_modeMgr.currentMode->SendMsg(MM_ALLY_GUILD, this->identity, 1, 0, 0);
      break;
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_ALLYGUILDACCEPTWND);
      g_modeMgr.currentMode->SendMsg(MM_ALLY_GUILD, this->identity, 0, 0, 0);
      break;
    }

    return 0;
  case UM_SET_ALLY_GUILD_MSG: {
    this->identity = static_cast<std::uint32_t>(a);
    std::string text = "(";
    text += reinterpret_cast<const char*>(b);
    text += ")";
    text += LookupMessage(MSI_SUGGEST_ALLY_GUILD);
    this->viewer->Clear();
    this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text.c_str()), 38, 0, 0);
    return 0;
  }
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
}

#pragma pack(push, 1)
struct PACKET_CZ_BANK_TRANSACTION {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
  /* 0006 */ int amount;
};
#pragma pack(pop)

// OFFSET: 0x008BB5F0
// FUNCTION: fn_11799
int UIBank_NewWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (message != UM_COMMAND) {
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }

  switch (a) {
  case ID_CLOSE:
    g_windowMgr.CloseWindow(WID_BANK_NEWWND);
    return 0;
  case ID_UP: {
    const long long amount = this->AdjustAmount(1);
    char text[260];
    std::memset(text, 0, sizeof(text));
    _i64toa(amount, text, 10);
    if (this->m_amountEdit) {
      this->m_amountEdit->SetText(text);
      g_windowMgr.SetFocus(this->m_amountEdit);
    }
    return 0;
  }
  case ID_DOWN: {
    const long long amount = this->AdjustAmount(-1);
    char text[260];
    std::memset(text, 0, sizeof(text));
    _i64toa(amount, text, 10);
    if (this->m_amountEdit) {
      this->m_amountEdit->SetText(text);
      g_windowMgr.SetFocus(this->m_amountEdit);
    }
    return 0;
  }
  case ID_BANK_MAX:
    if (!this->m_amountEdit) {
      return 0;
    }
    this->m_amountEdit->SetText(LookupMessage(MSI_BANK_MAX));
    g_windowMgr.SetFocus(this->m_amountEdit);
    return 0;
  case ID_BANK_DEPOSIT: {
    if (g_modeMgr.GetGameMode() && g_modeMgr.GetGameMode()->IsMenuWindowOpen() == true) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BANK_PROHIBIT)), 255, 0, 0, 0);
      return 0;
    }
    const long long amount = this->TransactionAmount(1);
    if (0 == amount) {
      return 0;
    }
    if (g_session.m_zeny < amount) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BANK_DEPOSIT_NO_MONEY)), 255, 0, 0, 0);
      this->m_status = LookupMessage(MSI_BANK_5_MINI);
      return 0;
    }
    if (g_session.m_bankBalance + amount > 0x7FFFFFFFLL) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BANK_7_MINI)), 255, 0, 0, 0);
      this->m_status = LookupMessage(MSI_BANK_3_MINI);
      return 0;
    }
    PACKET_CZ_BANK_TRANSACTION packet{ID_CZ_REQ_BANKING_DEPOSIT, g_session.m_aid, static_cast<int>(amount)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    this->m_status.clear();
    return 0;
  }
  case ID_BANK_WITHDRAW: {
    if (g_modeMgr.GetGameMode() && g_modeMgr.GetGameMode()->IsMenuWindowOpen() == true) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BANK_PROHIBIT)), 255, 0, 0, 0);
      return 0;
    }
    const long long amount = this->TransactionAmount(0);
    if (0 == amount) {
      return 0;
    }
    if (g_session.m_bankBalance < amount) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BANK_WITHDRAW_NO_MONEY)), 255, 0, 0, 0);
      this->m_status = LookupMessage(MSI_BANK_6_MINI);
      return 0;
    }
    if (static_cast<unsigned int>(g_session.m_zeny + static_cast<int>(amount)) > 0x7FFFFFFFu) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BANK_OVER_INT_MAX)), 255, 0, 0, 0);
      this->m_status = LookupMessage(MSI_BANK_7_MINI);
      return 0;
    }
    PACKET_CZ_BANK_TRANSACTION packet{ID_CZ_REQ_BANKING_WITHDRAW, g_session.m_aid, static_cast<int>(amount)};
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    this->m_status.clear();
    return 0;
  }
  case ID_BANK_ADD_10M: {
    const long long amount = this->AdjustAmount(10000000);
    char text[260];
    std::memset(text, 0, sizeof(text));
    _i64toa(amount, text, 10);
    if (this->m_amountEdit) {
      this->m_amountEdit->SetText(text);
      g_windowMgr.SetFocus(this->m_amountEdit);
    }
    return 0;
  }
  case ID_BANK_ADD_1M: {
    const long long amount = this->AdjustAmount(1000000);
    char text[260];
    std::memset(text, 0, sizeof(text));
    _i64toa(amount, text, 10);
    if (this->m_amountEdit) {
      this->m_amountEdit->SetText(text);
      g_windowMgr.SetFocus(this->m_amountEdit);
    }
    return 0;
  }
  case ID_BANK_ADD_100K: {
    const long long amount = this->AdjustAmount(100000);
    char text[260];
    std::memset(text, 0, sizeof(text));
    _i64toa(amount, text, 10);
    if (this->m_amountEdit) {
      this->m_amountEdit->SetText(text);
      g_windowMgr.SetFocus(this->m_amountEdit);
    }
    return 0;
  }
  default:
    return 0;
  }
}

// OFFSET: 0x008BDB00
// FUNCTION: fn_11801
int UICntWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_SETTEXT:
    this->m_text->SetText(reinterpret_cast<const char*>(a), 0);
    return 0;
  case UM_SET_COUNT: {
    char buffer[16];
    this->m_edit->SetText(_itoa(a, buffer, 10));
    return 0;
  }
  case UM_SET_TARGET:
    this->m_event = a;
    return 0;
  case UM_COMMAND:
    if (a == ID_OK) {
      CMode* mode = g_modeMgr.currentMode;
      mode->SendMsg(this->m_event, std::atoi(this->m_edit->Text()), 0, 0, 0);
    }
    g_windowMgr.Schedule(this);
    return 0;
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
}

// OFFSET: 0x008A34B0
// FUNCTION: fn_11653
UIAllyGuildAcceptWnd::UIAllyGuildAcceptWnd()
    : UIExchangeAcceptWnd() {
}

// OFFSET: 0x008A3510
// FUNCTION: fn_11654
UIBank_NewWnd::UIBank_NewWnd()
    : UIFrameWnd(0) {
  this->m_amountEdit = nullptr;
}

// OFFSET: 0x008A4C20
// FUNCTION: fn_51295
UIBank_NewWnd::~UIBank_NewWnd() = default;

// OFFSET: 0x008A4FC0
// FUNCTION: fn_51281
UILoginOTPWnd::~UILoginOTPWnd() = default;

// OFFSET: 0x008A35A0
// FUNCTION: fn_11655
UIChatRoomWnd::UIChatRoomWnd()
    : UIFrameWnd(0), memberRoles(), menuCommands(), saved(nullptr) {
}

// OFFSET: 0x008BB9E0
// FUNCTION: fn_11800
int UIChatRoomWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_SETINFO2:
    this->saved = reinterpret_cast<ChatRoomWndInfo*>(a);
    if (this->saved->IsValid() == 0) {
      this->saved->Reset();
    }
    this->SendMsg(nullptr, UM_RESIZE, RESIZE_BOTTOM_RIGHT, this->saved->width, this->saved->height, 0);
    this->Move(this->saved->x, this->saved->y);
    break;
  case UM_COMMAND:
    switch (a) {
    case ID_OK: {
      if (this->edit->Length() == 0) {
        break;
      }
      NavigationLinkParser* parser = g_navigationLinkParser;
      if (parser->HasLink(std::string(this->edit->Text()))) {
        this->edit->SetText("");
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MSG_IS_ILLEGAL_MSG)), 255, 0, 0, 0);
        break;
      }

      std::string text = this->edit->Text();
      if (!this->edit->links.empty()) {
        text = static_cast<const std::string&>(this->edit->LinkedText());
      } else if (const char* editText = this->edit->Text();
                 _mbsstr(reinterpret_cast<const unsigned char*>(editText), reinterpret_cast<const unsigned char*>("<"))) {
        UIItemTagOnChat* tags = this->edit->itemTags;
        if (tags != nullptr && !tags->linkedText.empty()) {
          text = tags->linkedText;
        }
      }

      char buffer[256];
      if (!text.empty()) {
        std::strcpy(buffer, text.c_str());
      } else {
        std::strcpy(buffer, this->edit->Text());
      }

      if (g_serviceType == ServiceAmerica && !g_session.ValidateCharacterName(buffer)) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ENGLISHONLY)), 255, 0, 0, 0);
        break;
      }

      bool self = false;
      if (this->memberList->selected != -1) {
        const std::string name = this->memberList->lines[this->memberList->selected];
        self = name == g_session.DecodePlayerName();
      }

      if (this->memberList->selected != -1 && buffer[0] != '/' && !self) {
        g_windowMgr.SetChatInputText(buffer);
        const std::string name = this->memberList->lines[this->memberList->selected];
        g_modeMgr.currentMode->SendMsg(MM_WHISPERMSG, reinterpret_cast<int>(name.c_str()), 0, 0, 0);
      } else {
        if (g_session.ProcessEmotionShortcut(buffer) == 0) {
          std::string parts[3];
          int talkType;
          const int offset = g_session.GetTalkType(buffer, &talkType, parts);
          if (offset != -1) {
            g_windowMgr.SetChatInputText(buffer + offset);
          }
          if (talkType == TT_NORMAL) {
            talkType = TT_NORMAL_FROM_CHATROOM;
          } else if (talkType == TT_EX_SAVE_CHAT) {
            talkType = TT_REQ_SAVE_CHAT_FROM_CHATROOM;
          }
          g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, talkType, reinterpret_cast<int>(parts), 0, 0);
        }
      }

      this->edit->PushHistory();
      this->edit->SetText("");
      g_windowMgr.SetFocus(this->edit);
      break;
    }
    case ID_CLOSE:
      g_modeMgr.currentMode->SendMsg(MM_REQ_EXIT_ROOM, 0, 0, 0, 0);
      break;
    case ID_NAME:
      g_windowMgr.SelectWhisperName(reinterpret_cast<const char*>(b));
      break;
    default:
      break;
    }
    break;
  case UM_MENU_SELECTED: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    switch (this->menuCommands[a].value) {
    case MENUID_EXPEL: {
      if (this->memberList->selected == -1) {
        break;
      }
      const std::string name = this->memberList->lines[this->memberList->selected];
      mode->SendMsg(MM_REQ_EXPEL_MEMBER, reinterpret_cast<int>(name.c_str()), 0, 0, 0);
      break;
    }
    case MENUID_GIVE_ROOM_POWER: {
      if (this->memberList->selected == -1) {
        break;
      }
      const std::string name = this->memberList->lines[this->memberList->selected];
      mode->SendMsg(MM_REQ_ROLE_CHANGE, reinterpret_cast<int>(name.c_str()), 0, 0, 0);
      break;
    }
    case MENUID_CHANGE_ROOM_SETTING:
      g_windowMgr.EnsureWindow(WID_CHATROOMCHANGEWND)->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&mode->chatRoom), 0, 0, 0);
      break;
    case MENUID_QUERYINFO:
      g_windowMgr.Confirm(LookupMessage(MSI_NOTSUPPORTEDYET), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      break;
    case MENUID_WRITE_CHAT_TO_FILE:
      this->WriteChatToFile();
      break;
    case MENUID_ADD_TO_FRIEND_CHAR_LIST_FROM_WINDOW: {
      if (this->memberList->selected == -1) {
        break;
      }
      const std::string name = this->memberList->lines[this->memberList->selected];
      g_windowMgr.RequestAddFriend(name.c_str());
      break;
    }
    default:
      break;
    }
  }
  break;
  case UM_MAKEMENU: {
    this->menuCommands.erase(this->menuCommands.begin(), this->menuCommands.end());
    if (g_windowMgr.menuWnd != nullptr) {
      g_windowMgr.CloseWindow(WID_MENUWND);
    }

    const std::string self = g_session.DecodePlayerName();
    std::map<std::string, int>::iterator found = this->memberRoles.find(self);
    if (found == this->memberRoles.end()) {
      break;
    }
    const int rank = this->memberRoles[self];
    if (rank == CHAT_ROOM_ROLE_UNKNOWN_MINUS_1) {
      break;
    }

    if (this->memberList->selected != -1) {
      const std::string target = this->memberList->lines[this->memberList->selected];
      found = this->memberRoles.find(target);
      if (found == this->memberRoles.end() || this->memberRoles[target] == CHAT_ROOM_ROLE_UNKNOWN_MINUS_1) {
        break;
      }
      switch (rank) {
      case CHAT_ROOM_ROLE_OWNER:
        if (!(target == self)) {
          this->menuCommands.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_BAN)).c_str(), MENUID_EXPEL));
          this->menuCommands.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_GIVE_GIVE_ROOM_POWER)).c_str(), MENUID_GIVE_ROOM_POWER));
        }
        this->menuCommands.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_SEE_INFORMATION_OF_CHARACTER)).c_str(), MENUID_QUERYINFO));
        if (g_serviceMode != ServerInstantEvent && !g_windowMgr.IsFriend(target.c_str()) && !(target == self)) {
          this->menuCommands.push_back(
            MiniPartyInfoEntry(std::string(LookupMessage(MSI_ADD_TO_FRIEND_CHAR_LIST)).c_str(), MENUID_ADD_TO_FRIEND_CHAR_LIST_FROM_WINDOW)
          );
        }
        this->menuCommands.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_CHANGE_ROOM_SETTING)).c_str(), MENUID_CHANGE_ROOM_SETTING));
        break;
      case CHAT_ROOM_ROLE_MEMBER:
        this->menuCommands.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_SEE_INFORMATION_OF_CHARACTER)).c_str(), MENUID_QUERYINFO));
        if (!g_windowMgr.IsFriend(target.c_str()) && !(target == self) && g_serviceMode != ServerInstantEvent) {
          this->menuCommands.push_back(
            MiniPartyInfoEntry(std::string(LookupMessage(MSI_ADD_TO_FRIEND_CHAR_LIST)).c_str(), MENUID_ADD_TO_FRIEND_CHAR_LIST_FROM_WINDOW)
          );
        }
        break;
      }
    } else {
      if (rank == CHAT_ROOM_ROLE_OWNER) {
        this->menuCommands.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_CHANGE_ROOM_SETTING)).c_str(), MENUID_CHANGE_ROOM_SETTING));
      }
      this->menuCommands.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_WRITE_CHAT_TO_FILE)).c_str(), MENUID_WRITE_CHAT_TO_FILE));
    }

    if (this->menuCommands.size() != 0) {
      UIWindow* menu = g_windowMgr.EnsureWindow(WID_MENUWND);
      for (unsigned index = 0; index < this->menuCommands.size(); ++index) {
        menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(this->menuCommands[index].text.c_str()), 0, 0, 0);
      }
      menu->SendMsg(nullptr, UM_SET_CALLER_WID, WID_CHATROOMWND, 0, 0, 0);
      menu->SendMsg(nullptr, UM_ADJUSTSIZE, 0, 0, 0, 0);

      int x = g_mouse.x + 1;
      int y = g_mouse.y + 1;
      if (x < 1) {
        x = 1;
      }
      if (x > g_renderer->viewport.width - menu->geometry.width) {
        x = g_renderer->viewport.width - menu->geometry.width;
      }
      if (y < 1) {
        y = 1;
      }
      if (y > g_renderer->viewport.height - menu->geometry.height) {
        y = g_renderer->viewport.height - menu->geometry.height;
      }
      menu->Move(x, y);
    }
    break;
  }
  case UM_SETINFO: {
    const ChatRoomTitleInfo* settings = reinterpret_cast<const ChatRoomTitleInfo*>(a);
    this->info = *settings;

    const std::size_t end = this->info.title.find('\r');
    if (end != std::string::npos) {
      this->info.title = this->info.title.substr(0, end);
    }

    std::string prefix;
    prefix = LookupMessage((this->info.type != CHAT_ROOM_TYPE_PRIVATE) + 89);
    char text[256];
    std::sprintf(text, "%s%s (%d/%d)", prefix.c_str(), this->info.title.c_str(), this->info.memberCount, this->info.memberLimit);
    if (g_forbiddenWords.Contains(text) == true) {
      std::string masked("");
      g_forbiddenWords.Mask(text, &masked);
    }
    this->titleText->SetTextFitted(text);
    this->Invalidate();
    break;
  }
  case UM_ROLE_CHANGE: {
    std::map<std::string, int>::iterator it = this->memberRoles.find(reinterpret_cast<const char*>(a));
    if (it != this->memberRoles.end()) {
      this->memberRoles[reinterpret_cast<const char*>(a)] = b;
    }
    this->memberList->Clear();
    for (it = this->memberRoles.begin(); it != this->memberRoles.end(); ++it) {
      const int color = it->second != CHAT_ROOM_ROLE_OWNER ? 0 : 0x808000;
      this->memberList->AddText(it->first.c_str(), color, nullptr);
    }
    break;
  }
  case UM_MEMBER_EXIT: {
    const std::map<std::string, int>::iterator found = this->memberRoles.find(reinterpret_cast<const char*>(a));
    if (found == this->memberRoles.end()) {
      break;
    }
    this->memberRoles.erase(found);
    this->memberList->Clear();
    for (std::map<std::string, int>::iterator it = this->memberRoles.begin(); it != this->memberRoles.end(); ++it) {
      const int color = it->second != CHAT_ROOM_ROLE_OWNER ? 0 : 0x808000;
      this->memberList->AddText(it->first.c_str(), color, nullptr);
    }
    break;
  }
  case UM_CLEARMEMBER:
    this->memberList->Clear();
    this->memberRoles.erase(this->memberRoles.begin(), this->memberRoles.end());
    break;
  case UM_ADDMEMBER: {
    this->memberRoles[reinterpret_cast<const char*>(a)] = b;
    int color = 0;
    if (b == CHAT_ROOM_ROLE_OWNER) {
      color = 0x808000;
    } else {
      if (g_serviceOptions.Get(TT_EFFECT_SOUND_ON_OFF) && g_soundMgr->tingOnly != 0) {
        g_soundMgr->PlayWave("버튼소리.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      }
    }
    this->memberList->AddText(reinterpret_cast<const char*>(a), color, nullptr);
    break;
  }
  case UM_ADDCHAT: {
    char* text = reinterpret_cast<char*>(a);
    if (g_forbiddenWords.Contains(text) == true) {
      g_forbiddenWords.Mask(text, &const_cast<std::string&>(static_cast<const std::string&>(std::string(""))));
    }

    std::vector<std::string> lines;
    char name[25] = {};
    const int wrapWidth = this->geometry.width * 80 / 640;
    {
      const std::string message(text);
      const int length = static_cast<int>(std::strlen(text));
      const int enter = static_cast<int>(message.find(")님이 입장 하였습니다.", 0));
      const int leave = static_cast<int>(message.find(")님이 퇴장 하였습니다.", 0));
      const int colon = static_cast<int>(message.find(" :", 0));
      if (enter > 0 && enter < length) {
        if (g_serviceType == ServiceUae && g_windowMgr.tipOfTheDayEnglish) {
          std::memcpy(name, text + enter + 1, length - enter);
          name[length - enter] = '\0';
        } else {
          std::memcpy(name, text + 1, enter - 1);
          name[enter - 1] = '\0';
        }
      } else if (leave > 0 && leave < length) {
        if (g_serviceType == ServiceUae && g_windowMgr.tipOfTheDayEnglish) {
          std::memcpy(name, text + leave + 1, length - leave);
          name[length - leave] = '\0';
        } else {
          std::memcpy(name, text + 1, leave - 1);
          name[leave - 1] = '\0';
        }
      } else if (colon > 0 && colon < length && colon < 24) {
        if (g_serviceType == ServiceUae && g_windowMgr.tipOfTheDayEnglish) {
          std::memcpy(name, text + colon, length - colon);
          name[length - colon] = '\0';
        } else {
          std::memcpy(name, text, colon);
          name[colon] = '\0';
        }
      }
      if (std::strcmp(name, g_session.DecodePlayerName()) == 0) {
        name[0] = '\0';
      }
    }

    if (_mbsstr(reinterpret_cast<const unsigned char*>(text), reinterpret_cast<const unsigned char*>(s_messageBoxItemLinkOpening.c_str())) ||
        _mbsstr(reinterpret_cast<const unsigned char*>(text), reinterpret_cast<const unsigned char*>(s_messageBoxItemLinkClosing.c_str()))) {
      std::string line(text);
      lines.push_back(std::move(line));
    } else {
      WrapPlainText(text, lines, wrapWidth);
    }

    for (unsigned index = 0; index < lines.size(); ++index) {
      this->history->AddText(lines[index].c_str(), b, name);
    }
    break;
  }
  case UM_PAGEUPPUSH:
    if (this->history->verticalOverflow != 0) {
      this->history->SendMsg(nullptr, UM_SCROLLVERTPAGEUP, 0, 0, 0, 0);
    }
    break;
  case UM_PAGEDOWNPUSH:
    if (this->history->verticalOverflow != 0) {
      this->history->SendMsg(nullptr, UM_SCROLLVERTPAGEDOWN, 0, 0, 0, 0);
    }
    break;
  case UM_RESIZE: {
    if (a != 7) {
      break;
    }
    const bool widthFits = b <= 512;
    int width = widthFits ? b : 512;
    int height = c <= 384 ? c : 384;
    if (width < 280) {
      width = 280;
    }
    if (height < 120) {
      height = 120;
    }
    width = (width - 280) / 32 * 32 + 280;
    height = (height - 120) / 32 * 32 + 120;
    if (width != this->geometry.width || height != this->geometry.height) {
      this->Resize(width, height);
      this->resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
      this->edit->Resize(this->geometry.width - 30, 16);
      this->edit->Move(3, this->geometry.height - 18);
      this->history->Resize(this->geometry.width - this->geometry.width * 56 / 280 - 3, this->geometry.height - 38);
      this->history->Move(1, 17);
      this->memberList->Resize(this->geometry.width * 56 / 280, this->geometry.height - 38, false);
      this->memberList->Move(this->geometry.width - this->geometry.width * 56 / 280 - 1, 17);
      this->closeButton->Move(this->geometry.width - 14, 3);
      const std::string title(this->titleText->tooltip.c_str());
      this->titleText->Resize(this->geometry.width - 30, 12);
      this->titleText->SetTextFitted(title.c_str());
    }
    g_windowMgr.StoreSnapRectangle(this);
    break;
  }
  case UM_REPLAY_FRAMED_DATA: {
    const unsigned char* data = reinterpret_cast<const unsigned char*>(a);
    const unsigned size = static_cast<unsigned>(b);
    ReplayTaggedRecordHeader header;
    std::memcpy(&header, data, sizeof(header));
    unsigned offset = sizeof(header);
    if (REPLAY_CHUNK_CHAT_ROOM_BEGIN != header.id) {
      break;
    }
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ROOM_IS_MADE)), 0xFFFF00, 0, 0, 0);
    ChatRoomTitleInfo* settings = &g_modeMgr.GetGameMode()->chatRoom;
    bool scanning = true;
    while (scanning && size > offset) {
      std::memcpy(&header, data + offset, sizeof(header));
      offset += sizeof(header);
      switch (header.id) {
      case REPLAY_CHUNK_CHAT_ROOM_END:
        scanning = false;
        break;
      case REPLAY_CHUNK_CHAT_ROOM_SAVED:
        std::memcpy(this->saved, data + offset, header.bytes);
        offset += header.bytes;
        break;
      case REPLAY_CHUNK_CHAT_ROOM_TITLE: {
        char value[260];
        std::memset(value, 0, sizeof(value));
        std::memcpy(value, data + offset, header.bytes);
        offset += header.bytes;
        settings->title = this->info.title = value;
        break;
      }
      case REPLAY_CHUNK_CHAT_ROOM_PASSWORD: {
        char value[260];
        std::memset(value, 0, sizeof(value));
        std::memcpy(value, data + offset, header.bytes);
        offset += header.bytes;
        settings->password = this->info.password = value;
        break;
      }
      case REPLAY_CHUNK_CHAT_ROOM_TYPE:
      std::memcpy(&this->info.type, data + offset, header.bytes);
        offset += header.bytes;
      settings->type = this->info.type;
        break;
      case REPLAY_CHUNK_CHAT_ROOM_MEMBER_COUNT:
        std::memcpy(&this->info.memberCount, data + offset, header.bytes);
        offset += header.bytes;
        settings->memberCount = this->info.memberCount;
        break;
      case REPLAY_CHUNK_CHAT_ROOM_MEMBER_LIMIT:
        std::memcpy(&this->info.memberLimit, data + offset, header.bytes);
        offset += header.bytes;
        settings->memberLimit = this->info.memberLimit;
        break;
      case REPLAY_CHUNK_CHAT_ROOM_ID:
        std::memcpy(&this->info.id, data + offset, header.bytes);
        offset += header.bytes;
        settings->id = this->info.id;
        this->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(settings), 0, 0, 0);
        break;
      case REPLAY_CHUNK_CHAT_ROOM_OWNER: {
        char value[260];
        std::memset(value, 0, sizeof(value));
        std::memcpy(value, data + offset, header.bytes);
        offset += header.bytes;
        this->SendMsg(nullptr, UM_CLEARMEMBER, 0, 0, 0, 0);
        this->SendMsg(nullptr, UM_ADDMEMBER, reinterpret_cast<std::intptr_t>(value), CHAT_ROOM_ROLE_OWNER, 0, 0);
        break;
      }
      case REPLAY_CHUNK_CHAT_ROOM_MEMBER: {
        char value[260];
        std::memset(value, 0, sizeof(value));
        std::memcpy(value, data + offset, header.bytes);
        offset += header.bytes;
        this->SendMsg(nullptr, UM_ADDMEMBER, reinterpret_cast<std::intptr_t>(value), CHAT_ROOM_ROLE_MEMBER, 0, 0);
        break;
      }
      default:
        offset += header.bytes;
        break;
      }
    }
    break;
  }
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
  return 0;
}

// OFFSET: 0x008A36A0
// FUNCTION: fn_11656
UICntWnd::UICntWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x008A37F0
// FUNCTION: fn_11658
UIHomunInfoWnd::UIHomunInfoWnd() : UIFrameWnd(0) {
  this->autoFeedCheckBox = nullptr;
  this->feedConfirmation = nullptr;
}

// OFFSET: 0x008A3860
// FUNCTION: fn_11659
UILoginOTPWnd::UILoginOTPWnd()
    : UIFrameWnd(0), authCodeEdit(0), inputState(0), timerText(nullptr), timerState(0) {
}

// OFFSET: 0x008A38E0
// FUNCTION: fn_11660
UILoginWnd::UILoginWnd() : UIFrameWnd(0), savedAccounts(), loginTypeCombo(0), loginExtra("G000") {
  this->idEdit = nullptr;
  this->passwordEdit = nullptr;
  this->unknown_00C4 = 0;
  this->saveId = 0;
  this->unknown_00CC = 1;
  this->unknown_00D0 = 0;
  this->unknown_00D4 = 0;
  this->backgroundWindow = nullptr;
}

