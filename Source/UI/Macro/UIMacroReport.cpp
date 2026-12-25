#include "UI/Macro/UIMacroReport.h"
#include "UI/Window/WindowId.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/PacketLengths.h"
#include "Render/Renderer.h"
#include "UI/Buttons/UIRadioButton.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Text/UIStaticTextControl.h"
#include "UI/Window/UIControl.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Utility/Cipher/XorBytes.h"
#include "UI/Window/UIRegisterMgr.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <string>

// INLINED
inline std::string EditBoxText(CUIEditBox* editBox) {
  return editBox->edit->Text();
}

#pragma pack(push, 1)
struct ReportUserPacket {
  /* 0000 */ short id;
  /* 0002 */ std::uint32_t accountId;
  /* 0006 */ int targetId;
  /* 000A */ char targetName[24];
  /* 0022 */ std::uint16_t type;
  /* 0024 */ char message[101];
};
#pragma pack(pop)

static_assert(sizeof(ReportUserPacket) == 0x89);
static_assert(offsetof(ReportUserPacket, type) == 0x22);
static_assert(offsetof(ReportUserPacket, message) == 0x24);

// OFFSET: 0x00A477F0
// FUNCTION: fn_16096
CUIMacroReport::CUIMacroReport()
    : m_background(nullptr), m_titleBar(nullptr), m_messageEdit(nullptr), firstTypeText(nullptr), secondTypeText(nullptr), cancelButton(nullptr),
      reportButton(nullptr), m_firstTypeButton(nullptr), m_secondTypeButton(nullptr), warningText(nullptr), targetId(0), m_reportType(0) {
}

// OFFSET: 0x00A47950
// FUNCTION: fn_49363
// OFFSET: 0x00A479B0
// FUNCTION: fn_16097
CUIMacroReport::~CUIMacroReport() = default;

// OFFSET: 0x00A47A30
// FUNCTION: fn_16098
void CUIMacroReport::OnButtonClick() {
}

// OFFSET: 0x00A47A50
// FUNCTION: fn_16099
void CUIMacroReport::SendReport() {
  ReportUserPacket packet;
  packet.id = ID_CZ_REQ_REPORT_USER;
  packet.targetId = this->targetId;
  packet.accountId = g_session.m_aid;
  packet.type = static_cast<std::uint16_t>(this->m_reportType);
  strncpy_s(packet.targetName, sizeof(packet.targetName), this->targetName.c_str(), _TRUNCATE);
  strncpy_s(packet.message, sizeof(packet.message), EditBoxText(this->m_messageEdit).c_str(), _TRUNCATE);
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
  g_windowMgr.CloseWindow(WID_MACROREPORT);
}

// OFFSET: 0x00A47C30
// FUNCTION: fn_16100
void CUIMacroReport::OnEditSubmit() {
}

// OFFSET: 0x00A47C40
// FUNCTION: fn_16101
void CUIMacroReport::OnInit() {
  this->m_resolveSkin = true;
  this->Move((g_renderer->viewport.width - this->geometry.width) / 2, (g_renderer->viewport.height - this->geometry.height) / 2);

  if (g_modeMgr.GetGameMode()) {
    this->targetId = g_modeMgr.GetGameMode()->menuTargetAid;
    this->targetName = g_modeMgr.GetGameMode()->menuTargetName;
  }
}

// OFFSET: 0x00A47CD0
// FUNCTION: fn_16102
void CUIMacroReport::OnReportTypeSelect(CUIRadioButton* button) {
  if (m_firstTypeButton == button) {
    m_reportType = 0;
  } else if (m_secondTypeButton == button) {
    m_reportType = 1;
  }
}

// OFFSET: 0x00A441F0
// FUNCTION: fn_16052
void CUIMacroReport::Initialize() {
  this->m_ownsBackgroundColor = false;
  this->m_ownsBorderColor = false;
  this->m_resolveSkin = false;
  this->Resize(231, 189);
  this->Move(0, 0);
  this->OnCreate(this->geometry.width, this->geometry.height);
  this->OnInit();
}

// OFFSET: 0x00A44170
// FUNCTION: fn_16051
CUIFrameWnd* CreateMacroReport() {
  return new CUIMacroReport();
}

struct UIRegistration {
  // INLINED
  __forceinline UIRegistration(int id, std::function<CUIFrameWnd*()> factory) {
    Singleton<CUIRegisterMgr>::GetInstance()->Register(id, factory);
  }
};

// OFFSET: 0x004955B0
// FUNCTION: fn_45550
static UIRegistration registered(10005, CreateMacroReport);

// INLINED
static void SetClickHandler(CUIImageButton* button, std::function<void()> handler) {
  button->onClick = handler;
}

// INLINED
static void SetSubmitHandler(CUIEditBox* edit, std::function<void()> handler) {
  edit->onSubmit = handler;
}

// OFFSET: 0x00A44240
// FUNCTION: fn_16053
void CUIMacroReport::OnCreate(int width, int height) {
  this->m_background = new CUIStaticImage();
  this->m_background->SetSize(231, 172);
  this->m_background->Move(0, 17);
  this->m_background->SetImage(OBFUSCATE_KEY("유저인터페이스\\MacroReport\\bg_macroreport.bmp", 0x2BAD156DE3E1F9D9ULL).Text());
  this->AddChild(this->m_background);

  this->m_titleBar = new CUITitleBar();
  this->m_titleBar->SetSize(231, 17);
  this->m_titleBar->Move(0, 0);
  this->m_titleBar->SetImages(
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\titlebar_left.bmp", 0x23BBD58F8B5FF5C9ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\titlebar_mid.bmp", 0xC517FB932D95BB6DULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\titlebar_right.bmp", 0x03772763F96D9DA5ULL).Text()
  );
  this->AddChild(this->m_titleBar);

  CUIStaticText* title = new CUIStaticText();
  title->SetSize(100, 17);
  title->Move(18, 0);
  title->SetText(OBFUSCATE_KEY("유저 신고", 0x0B7109397F6B1387ULL).Text());
  title->SetFitText(0);
  title->SetAlign(0, 6);
  title->SetFont(OBFUSCATE_KEY("Gulim", 0x13E33FA1A591AB67ULL).Text());
  title->SetFontHeight(12);
  title->SetBold(0);
  title->SetColor(0);
  title->SetShadow(1, 0xFFFFFF);
  title->SetOutline(1, 0xFFFFFF);
  CUITitleBar* titleBar = this->m_titleBar;
  titleBar->titleText = title;
  titleBar->AddChild(title);

  CUIImageButton* menuButton = new CUIImageButton();
  menuButton->SetSize(11, 11);
  menuButton->Move(3, 3);
  SetClickHandler(menuButton, [this]() { this->OnButtonClick(); });
  menuButton->disabled = 0;
  menuButton->Invalidate();
  menuButton->SetImages(
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_base_off.bmp", 0x17A9E5BF39AD4737ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_base_on.bmp", 0x9949BFD527532943ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_base_on.bmp", 0xCD8F077123FB7D6FULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_base_off.bmp", 0xD97D5DBDBB2F2709ULL).Text()
  );
  this->m_titleBar->AddChild(menuButton);

  CUIImageButton* closeButton = new CUIImageButton();
  closeButton->SetSize(11, 11);
  closeButton->Move(217, 3);
  closeButton->SetOnClick([this]() { g_windowMgr.CloseWindow(WID_MACROREPORT); });
  closeButton->disabled = 0;
  closeButton->Invalidate();
  closeButton->SetImages(
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_close_off.bmp", 0xED796785D1DF137FULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_close_on.bmp", 0xF14F79170939C7F1ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_close_on.bmp", 0xA5FD29D7AB6DC59FULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\basic_interface\\sys_close_off.bmp", 0xDD3913D5D7F97BE1ULL).Text()
  );
  this->m_titleBar->SetSecondButton(closeButton);

  this->m_messageEdit = new CUIEditBox();
  this->m_messageEdit->SetSize(215, 58);
  this->m_messageEdit->Move(8, 80);
  this->m_messageEdit->SetText(OBFUSCATE_KEY("신고 내용을 입력하세요.", 0x050505679903579BULL).Text());
  this->m_messageEdit->SetTextColor(0x808080);
  this->m_messageEdit->SetBackgroundColor(0xFFF3EE);
  this->m_messageEdit->SetBorderColor(0xD6C5BD);
  this->m_messageEdit->SetBorderWidth(1);
  this->m_messageEdit->SetMaximum(100);
  this->m_messageEdit->SetEditBounds(0, 5, 0, 0);
  SetSubmitHandler(this->m_messageEdit, [this]() { this->OnEditSubmit(); });
  this->AddChild(this->m_messageEdit);

  this->firstTypeText = new CUIStaticText();
  this->firstTypeText->SetSize(165, 12);
  this->firstTypeText->Move(28, 25);
  this->firstTypeText->SetText(OBFUSCATE_KEY("불법 프로그램 의심 신고", 0x83EFBFBB37EDBDBDULL).Text());
  this->firstTypeText->SetFitText(0);
  this->firstTypeText->SetAlign(0, 0);
  this->firstTypeText->SetFont(OBFUSCATE_KEY("Gulim", 0xBF2B4B31397FF5A7ULL).Text());
  this->firstTypeText->SetFontHeight(12);
  this->firstTypeText->SetBold(0);
  this->firstTypeText->SetColor(0);
  this->firstTypeText->SetShadow(0, 0xFFFFFF);
  this->firstTypeText->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->firstTypeText);

  this->secondTypeText = new CUIStaticText();
  this->secondTypeText->SetSize(165, 12);
  this->secondTypeText->Move(28, 43);
  this->secondTypeText->SetText(OBFUSCATE_KEY("버그 및 시스템 악용", 0x2FE993D1DDE1F197ULL).Text());
  this->secondTypeText->SetFitText(0);
  this->secondTypeText->SetAlign(0, 0);
  this->secondTypeText->SetFont(OBFUSCATE_KEY("Gulim", 0x39FF7FB50DEB998FULL).Text());
  this->secondTypeText->SetFontHeight(12);
  this->secondTypeText->SetBold(0);
  this->secondTypeText->SetColor(0);
  this->secondTypeText->SetShadow(0, 0xFFFFFF);
  this->secondTypeText->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->secondTypeText);

  this->cancelButton = new CUIImageButton();
  this->cancelButton->SetSize(58, 20);
  this->cancelButton->Move(117, 165);
  this->cancelButton->SetOnClick([this]() { g_windowMgr.CloseWindow(WID_MACROREPORT); });
  {
    auto* control = this->cancelButton;
    control->disabled = 0;
    control->Invalidate();
  }
  this->cancelButton->SetImages(
    OBFUSCATE_KEY("유저인터페이스\\btn_cancel2_normal.bmp", 0x2F8B0F37118D157FULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\btn_cancel2_press.bmp", 0xAD075B8DB599F1CDULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\btn_cancel2_over.bmp", 0x4941FD9F21BBB9FDULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\btn_cancel2_disable.bmp", 0x35E5656B5DEDCD75ULL).Text()
  );
  this->AddChild(this->cancelButton);

  this->reportButton = new CUIImageButton();
  this->reportButton->SetSize(58, 20);
  this->reportButton->Move(55, 165);
  this->reportButton->SetOnClick([this]() { this->SendReport(); });
  {
    auto* control = this->reportButton;
    control->disabled = 0;
    control->Invalidate();
  }
  this->reportButton->SetImages(
    OBFUSCATE_KEY("유저인터페이스\\btn_report_normal.bmp", 0xB7FD8F670FC7B96BULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\btn_report_press.bmp", 0xE7978FB5A94DD7FDULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\btn_report_over.bmp", 0x7115D9F973F913C9ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\btn_report_disable.bmp", 0xCB1D253B7FE1F563ULL).Text()
  );
  this->AddChild(this->reportButton);

  this->m_firstTypeButton = new CUIRadioButton();
  this->m_firstTypeButton->SetSize(12, 12);
  this->m_firstTypeButton->Move(9, 25);
  this->m_firstTypeButton->SetOnSelect([this](CUIRadioButton* button) { this->OnReportTypeSelect(button); });
  {
    auto* control = this->m_firstTypeButton;
    control->disabled = 0;
    control->Invalidate();
  }
  this->m_firstTypeButton->SetImages(
    OBFUSCATE_KEY("유저인터페이스\\radiobtn_off.bmp", 0x793F370985ED674FULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\radiobtn_on.bmp", 0xE55723712993051DULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\radiobtn_off.bmp", 0x7DE349D717D7F123ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\radiobtn_off.bmp", 0x0F15B16B5BAFD57FULL).Text()
  );
  this->m_firstTypeButton->SetChecked(true, false);
  this->AddChild(this->m_firstTypeButton);

  this->m_secondTypeButton = new CUIRadioButton();
  this->m_secondTypeButton->SetSize(12, 12);
  this->m_secondTypeButton->Move(9, 43);
  this->m_secondTypeButton->SetOnSelect([this](CUIRadioButton* button) { this->OnReportTypeSelect(button); });
  {
    auto* control = this->m_secondTypeButton;
    control->disabled = 0;
    control->Invalidate();
  }
  this->m_secondTypeButton->SetImages(
    OBFUSCATE_KEY("유저인터페이스\\radiobtn_off.bmp", 0x7941D76335CFA14FULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\radiobtn_on.bmp", 0x7321C3814F8799E1ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\radiobtn_off.bmp", 0x839B27DF8F5967B3ULL).Text(),
    OBFUSCATE_KEY("유저인터페이스\\radiobtn_off.bmp", 0xF3CB6F7711A71B6DULL).Text()
  );
  this->m_secondTypeButton->SetChecked(false, false);
  this->AddChild(this->m_secondTypeButton);

  this->warningText = new CUIStaticText();
  this->warningText->SetSize(210, 13);
  this->warningText->Move(9, 142);
  this->warningText->SetText(OBFUSCATE_KEY("기능 악용 시 제재를 받을 수 있습니다.", 0x452FEF0D7FC95565ULL).Text());
  this->warningText->SetFitText(0);
  this->warningText->SetAlign(0, 0);
  this->warningText->SetFont(OBFUSCATE_KEY("Gulim", 0x9FED7DA189490D5DULL).Text());
  this->warningText->SetFontHeight(12);
  this->warningText->SetBold(0);
  this->warningText->SetColor(0x2D35F7);
  this->warningText->SetShadow(0, 0xFFFFFF);
  this->warningText->SetOutline(0, 0xFFFFFF);
  this->AddChild(this->warningText);
}
