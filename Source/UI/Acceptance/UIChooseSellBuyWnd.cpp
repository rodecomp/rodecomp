#include "UI/Acceptance/AcceptanceEnums.h"
#include "UI/Dialogs/TipBoxImageKind.h"
#include "Client/Mode/CMode.h"
#include "Contents/Items/ItemId.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/ModeMessage.h"
#include "Client/Mode/GameModeEnums.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/ReplayChunkTag.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIResizer.h"
#include "Contents/Items/ItemType.h"
#include "Client/Mode/CLoginMode.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "Client/Application/ApplicationWindow.h"
#include "Client/Application/Launcher.h"
#include "Client/Input/InputCharset.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/CombatTypes.h"
#include "File/File.h"
#include "File/ShortcutFilename.h"
#include "Render/DeviceContext/DCSurface.h"
#include "UI/Exchange/UIExchangeUI.h"
#include "UI/Items/UISpellListWnd.h"
#include "Client/Application/Registry.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/NeoPackageItemMgr.h"
#include "Contents/Items/SelectPackageItemMgr.h"
#include "UI/ProbabilityTable/UIProbabilityTable.h"
#include "UI/Buttons/UIBasicButton.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Jobs/JobInheritance.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Guild/GuildInfo.h"
#include "Contents/Tables/TipBoxTitles.h"
#include "Contents/Tables/TipOfTheDay.h"
#include "Contents/Skin/SkinMgr.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Input/Mouse.h"
#include "Contents/Actors/Pc.h"
#include "Contents/World/World.h"
#include "Client/Mode/ModeEvents.h"
#include "Client/Mode/ModeDragState.h"
#include "Client/Replay/Replay.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Renderer.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/SpritePixels.h"
#include "Render/Textures/Texture.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Text/TextWrapping.h"
#include "Render/Textures/TextureCache.h"
#include "UI/Acceptance/UIJoinPartyAcceptWnd.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/CashShop/UICashShopWnd.h"
#include "UI/Buttons/UIRadioBtn.h"
#include "UI/Buttons/UIBmpTextButton.h"
#include "UI/Buttons/UINoneVisibleButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/UISpriteButton.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Chat/UIChatRoomMakeWnd.h"
#include "UI/Chat/UIWhisperWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Edit/UIItemTagCtrl.h"
#include "UI/Dialogs/UIBookWnd.h"
#include "UI/Navigation/UIChooseWarpWnd.h"
#include "UI/Dialogs/UIChooseWnd.h"
#include "UI/Dialogs/UIDisconnectedServerMsgWnd.h"
#include "UI/Login/UIEmailAddressWnd.h"
#include "UI/Skill/UIGraffiStrboxWnd.h"
#include "UI/Dialogs/UILoadingWnd.h"
#include "UI/Dialogs/UIMenuWnd.h"
#include "UI/Navigation/UIMinimapZoomWnd.h"
#include "UI/Dialogs/UINoticeConfirmWnd.h"
#include "UI/Dialogs/UINpcEditDialogWnd.h"
#include "UI/Login/UIPasswordWnd.h"
#include "UI/Dialogs/UINotifyJobLevelUpWnd.h"
#include "UI/Dialogs/UINotifyLevelUpWnd.h"
#include "UI/Quest/UINotifyQuestWnd.h"
#include "UI/Status/UIPetTamingDeceiveWnd.h"
#include "UI/Dialogs/UIProhibitListWnd.h"
#include "UI/Dialogs/UIQuitWnd.h"
#include "UI/Dialogs/UIRestartWnd.h"
#include "UI/Dialogs/UISayDialogWnd.h"
#include "UI/Items/UISelectCartWnd.h"
#include "UI/Dialogs/UITipOfTheDayWnd.h"
#include "UI/Login/UISecondPasswordEditWnd.h"
#include "UI/Acceptance/UIAutoMessageWnd.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Dialogs/UITipboxWnd.h"
#include "UI/Dialogs/UIToolTipWnd.h"
#include "UI/Dialogs/UIWaitWnd.h"
#include "UI/Items/UICardItemIllustWnd.h"
#include "UI/Items/UIEquipWnd.h"
#include "UI/Items/UISwapEquipmentWnd.h"
#include "UI/Items/UIExchangeWnd.h"
#include "UI/Items/UIItemCollectionWnd.h"
#include "UI/Items/UIItemIdentifyWnd.h"
#include "UI/Text/UITransBalloonText.h"
#include "UI/Items/UIItemParamChangeDisplayWnd.h"
#include "UI/Items/UINotifyItemObtainWnd.h"
#include "UI/Lists/UIChatHisBox.h"
#include "UI/Lists/UIMemberListBox.h"
#include "UI/Lists/UIComboBox.h"
#include "UI/Lists/UIComboBoxWnd.h"
#include "UI/Lists/UIListBoxID.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Lists/UIListBox.h"
#include "UI/Party/UIPartySettingWnd.h"
#include "UI/Shop/ItemDrawing.h"
#include "UI/Shop/PriceColor.h"
#include "UI/Shop/UInCash_CallWnd.h"
#include "UI/Skill/UISkillDescribeWnd.h"
#include "UI/Skill/UISkillNameChangeWnd.h"
#include "UI/Status/UIStatusWnd.h"
#include "UI/Text/ColoredText.h"
#include "UI/Text/PixelTextWrapping.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Text/UITagTextViewer.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Login/UIChangeNameWnd.h"
#include "UI/Window/InputFocus.h"
#include "UI/Monster/UIMonsterDisplayWnd.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Layout/SnapMgr.h"
#include "UI/Login/FuncDrawWNDChar.h"
#include "UI/Lists/UITabControl.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/TextTokens.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Network/TextEncoding.h"
#include "Render/Text/FontCache.h"
#include "Render/Text/TextContext.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/NoticeEnums.h"
#include "Network/Packets/PacketLengths.h"
#include "Contents/Map/TownInfoMgr.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Navigation/NavigationManager.h"
#include "UI/Navigation/NavigationLink.h"
#include "Utility/Text/GroupedInteger.h"
#include "Script/LuaScript.h"
#include "Utility/Text/StringUtil.h"
#include "UI/SkillDelayInfo/SkillDelayInfo.h"
#include "Contents/Skills/ClientSkills.h"
#include <algorithm>
#include <random>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include <direct.h>
#include <io.h>
#include <mbctype.h>
#include <mbstring.h>
#include <string>
#include <vector>
#include <windows.h>
#include <timeapi.h>
#include "UI/Dialogs/UICntWnd.h"

#include "Resource/MSGSTRINGID.h"
#include "UI/Edit/ItemDropCountMode.h"

// STRING: st_03510
static const char g_slotMachineAct[] = "SlotMachine.act";

// STRING: st_03511
static const char g_slotMachineSpr[] = "SlotMachine.spr";

namespace {
  constexpr char prefix[] = "유저인터페이스\\";
  enum TipBoxAnimationKind : int {
    TIP_BOX_ANIMATION_DOT_TRAIL = 6,
  };

  enum StorePasswordMode : int {
    STORE_PASSWORD_MODE_CHANGE = 2,
  };

  enum UninstallationType : int {
    UNINSTALLATION_CART = 6,
  };
}

std::string CartTypeName(int type);

enum CartType : int {
  CART_TYPE_NONE = 0,
  CART_TYPE_HANDCART = 1,
  CART_TYPE_HANDCART_1 = 2,
  CART_TYPE_HANDCART_2 = 3,
  CART_TYPE_HANDCART_3 = 4,
  CART_TYPE_HANDCART_4 = 5,
  CART_TYPE_HANDCART_5 = 6,
  CART_TYPE_HANDCART_6 = 7,
  CART_TYPE_HANDCART_7 = 8,
  CART_TYPE_HANDCART_8 = 9,
  CART_TYPE_GIFT_BOX = 10,
  CART_TYPE_PORING_CARGO = 11,
  CART_TYPE_PORING = 12,
  CART_TYPE_MAGIC = 13,
};

enum ChatRoomListKind : int {
  CHAT_ROOM_LIST_MEMBER_LIMIT = 0,
  CHAT_ROOM_LIST_TYPE = 1,
};

// STRING: st_16833
static const char menuSeparatorText[] = "-";
// GLOBAL: gl_24749
const char* g_menuSeparator = menuSeparatorText;
// STRING: st_03412
static const char bookmarkKeySuffixText[] = "\\BookMark";

// GLOBAL: gl_24751
const char* g_bookmarkKeySuffix = bookmarkKeySuffixText;

// OFFSET: 0x008CAE00
// FUNCTION: fn_49265
// OFFSET: 0x008CCCC0
// FUNCTION: fn_12027
UIItemIdentifyWnd::~UIItemIdentifyWnd() = default;

// OFFSET: 0x0047F080
// FUNCTION: fn_49188
// GLOBAL: gl_25459
static const std::string s_partyItemLinkOpen = "<ITEML>";

// OFFSET: 0x0047F020
// FUNCTION: fn_49189
// GLOBAL: gl_25460
static const std::string s_partyItemLinkClose = "</ITEML>";

// GLOBAL: gl_25473
int g_equipAbilityButtonPosition[2] = {167, 167};

// OFFSET: 0x0087B500
// FUNCTION: fn_11241
void UIChatHisBox::Configure(int x, int y, int width, int height, unsigned char) {
  this->transparent = 1;
  UIWindow::Resize(width, height);
  this->Move(x, y);
  this->OnCreate(width, height);
  this->OnSize(width, height);
}

// OFFSET: 0x008C73C0
// FUNCTION: fn_11930
UIChooseSellBuyWnd::UIChooseSellBuyWnd()
    : UIFrameWnd(0), identity(0) {
}

// OFFSET: 0x008C7AA0
// FUNCTION: fn_11941
UIExchangeAcceptWnd::UIExchangeAcceptWnd()
    : UIChooseSellBuyWnd(), saved(nullptr) {
}

// OFFSET: 0x008CAAE0
// FUNCTION: fn_11996
UIExchangeAcceptWnd::~UIExchangeAcceptWnd() = default;

// OFFSET: 0x008C8240
// FUNCTION: fn_11950
UIJoinPartyAcceptWnd::UIJoinPartyAcceptWnd()
    : UIExchangeAcceptWnd() {
}

// OFFSET: 0x008CAFD0
// FUNCTION: fn_48512
UIJoinPartyAcceptWnd::~UIJoinPartyAcceptWnd() = default;

// OFFSET: 0x008C6FA0
// FUNCTION: fn_11926
UIBookWnd::UIBookWnd()
    : UIFrameWnd(0) {
  this->m_lineCount = 0;
  this->m_pageCount = 0;
  this->m_page = 1;
  this->m_autoTick = 0;
  this->m_autoLine = -1;
  this->m_autoRead = 0;
  this->m_balloon = nullptr;
  this->m_bookName[0] = 0;
}

// OFFSET: 0x008CA4D0
// FUNCTION: fn_48606
UIBookWnd::~UIBookWnd() = default;

// INLINED
UIEquipWnd::~UIEquipWnd() {
  this->m_damageSkinNames.clear();
  this->m_damageSkinIcons.clear();
}

// OFFSET: 0x008C7860
// FUNCTION: fn_11940
UIEquipWnd::UIEquipWnd() : UIFrameWnd(0), swapWindow(nullptr), swapState(0), swapButton(0), unequipButton(0) {
  this->abilityButton = 0;
  this->m_placement = nullptr;
  this->m_updateTick = timeGetTime();
  this->contentOffset = 0;
  this->m_page = EQUIPMENT_PAGE_NORMAL;
  this->m_contentTop = 20;
  this->displayJob = 0;
  this->displaySex = 0;
  this->displayHead = 0;
  this->lowerHeadgear = 0;
  this->upperHeadgear = 0;
  this->middleHeadgear = 0;
  this->bodyStyle = 0;
  this->headPalette = 0;
  this->costumeJob = 0;
  this->swapButton = 0;
  this->m_scrollBar = nullptr;
  constexpr int damageSkinButtonCount = sizeof(this->damageSkinButtons) / sizeof(this->damageSkinButtons[0]);
  for (int index = 0; index < damageSkinButtonCount; ++index) {
    this->damageSkinButtons[index] = nullptr;
  }
  constexpr int damageSkinRadioCount = sizeof(this->damageSkinRadios) / sizeof(this->damageSkinRadios[0]);
  for (int index = 0; index < damageSkinRadioCount; ++index) {
    this->damageSkinRadios[index] = nullptr;
  }
  this->m_firstSlot = 0;
  this->damageSkinMode = g_session.m_damageSkinMode;
  this->m_selectedSlot = g_session.m_damageSkinIndex;
  this->m_damageSkinNames.reserve(g_session.damageSkinCount);
  this->m_damageSkinIcons.reserve(g_session.damageSkinCount);
}

// OFFSET: 0x008C7B20
// FUNCTION: fn_45661
UIExchangeWnd::UIExchangeWnd()
    : UIFrameWnd(0), m_myItems(), m_otherItems(), partnerName(), m_rowHeight(30), takeScreenshot(0), m_moneyText() {
  this->m_moneyLength = 0;
  this->m_moneyText = "";
}

// OFFSET: 0x008CAB40
// FUNCTION: fn_51205
UIExchangeWnd::~UIExchangeWnd() = default;

// OFFSET: 0x008CAC40
// FUNCTION: fn_11997
UIItemCollectionWnd::~UIItemCollectionWnd() {
  g_windowMgr.CloseWindow(WID_ROUNDBOXTOOLTIPWND);
}

// OFFSET: 0x008C7420
// FUNCTION: fn_11931
UIChooseWarpWnd::UIChooseWarpWnd()
    : UIFrameWnd(0), m_choices() {
  this->m_choices.reserve(6);
}

// OFFSET: 0x008CA6E0
// FUNCTION: fn_48574
UIChooseWarpWnd::~UIChooseWarpWnd() = default;

// OFFSET: 0x008DD290
// FUNCTION: fn_12162
void UIChooseSellBuyWnd::OnCreate(int width, int height) {
  const std::string buttonPrefix("유저인터페이스\\");
  const char* names[3][3] = {{"btn_buy", "btn_buy_a", "btn_buy_b"}, {"btn_sell", "btn_sell_a", "btn_sell_b"}, {"btn_cancel", "btn_cancel_a", "btn_cancel_b"}};
  int ids[3] = {ID_BUY, ID_SELL, ID_CANCEL};
  int positions[3][2] = {{144, 96}, {189, 96}, {234, 96}};

  constexpr int buttonCount = sizeof(names) / sizeof(names[0]);
  for (int i = 0; i < buttonCount; ++i) {
    auto* button = new UIBitmapButton();
    button->SetBitmap((buttonPrefix + names[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((buttonPrefix + names[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((buttonPrefix + names[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(positions[i][0], positions[i][1]);
    button->SetId(ids[i]);
    this->AddChild(button);
  }

  this->m_message0 = ID_BUY;
  this->viewer = new UITextViewer();
  this->viewer->Configure(10, 22, width - 20, height - 55, 0);
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  const COLORREF rgb = RGB(red, green, blue);
  this->viewer->SetBackgroundColor(rgb | 0xFF000000u);
  this->AddChild(this->viewer);
  const char* text = LookupMessage(MSI_SELECT_DEAL_TYPE);
  this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text), 38, 0, 0);
}

// OFFSET: 0x008DD9A0
// FUNCTION: fn_12163
void UIChooseWarpWnd::OnCreate(int width, int height) {
  auto* title = new UIStaticText();
  title->SetSize(this->geometry.width - 30, 15);
  title->Move(12, 9);
  title->SetText(LookupMessage(MSI_SELECTWHERETOWARP), 0);
  title->SetFont(0, 12, 0, 0);
  this->AddChild(title);

  this->m_list = new UIListBox();
  int listWidth = width - 24;
  int listHeight = height - 55;
  if (listWidth < 20) {
    listWidth = 20;
  }
  if (listHeight < 30) {
    listHeight = 30;
  }
  this->m_list->Configure(12, 26, listWidth, listHeight, 0);
  this->m_list->backgroundRed = 240;
  this->m_list->backgroundGreen = 240;
  this->m_list->backgroundBlue = 240;
  this->m_list->SetId(ID_OK);
  this->AddChild(this->m_list);

  const std::string prefix("유저인터페이스\\");
  int positions[2][2] = {{this->geometry.width - 92, this->geometry.height - 24}, {this->geometry.width - 46, this->geometry.height - 24}};
  const char* names[2][3] = {{"btn_ok", "btn_ok_a", "btn_ok_b"}, {"btn_cancel", "btn_cancel_a", "btn_cancel_b"}};
  int ids[2] = {ID_OK, ID_CANCEL};

  constexpr int buttonCount = sizeof(names) / sizeof(names[0]);
  for (int i = 0; i < buttonCount; ++i) {
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + names[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + names[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + names[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(positions[i][0], positions[i][1]);
    button->SetId(ids[i]);
    this->AddChild(button);
  }

  this->m_message0 = ID_OK;
}

// OFFSET: 0x008DE0E0
// FUNCTION: fn_12164
void UIChooseWnd::OnCreate(int width, int height) {
  this->m_list = new UIListBox();
  this->m_list->Configure(12, 26, (std::max)(width - 24, 20), (std::max)(height - 55, 30), 0);
  this->m_list->backgroundRed = 240;
  this->m_list->backgroundGreen = 240;
  this->m_list->backgroundBlue = 240;
  this->m_list->SetId(ID_OK);
  this->AddChild(this->m_list);
  this->m_message0 = ID_OK;

  this->m_okButton = new UIBitmapButton();
  this->m_okButton->SetBitmap("유저인터페이스\\btn_ok.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_okButton->SetBitmap("유저인터페이스\\btn_ok_a.bmp", BUTTON_STATE_HOVER, 0);
  this->m_okButton->SetBitmap("유저인터페이스\\btn_ok_b.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_okButton->SetSize(this->m_okButton->BitmapWidth(), this->m_okButton->BitmapHeight());
  this->m_okButton->Move(this->geometry.width - 92, this->geometry.height - 24);
  this->m_okButton->SetId(ID_OK);
  this->AddChild(this->m_okButton);

  this->m_cancelButton = new UIBitmapButton();
  this->m_cancelButton->SetBitmap("유저인터페이스\\btn_cancel.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_cancelButton->SetBitmap("유저인터페이스\\btn_cancel_a.bmp", BUTTON_STATE_HOVER, 0);
  this->m_cancelButton->SetBitmap("유저인터페이스\\btn_cancel_b.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_cancelButton->SetSize(this->m_cancelButton->BitmapWidth(), this->m_cancelButton->BitmapHeight());
  this->m_cancelButton->Move(this->geometry.width - 46, this->geometry.height - 24);
  this->m_cancelButton->SetId(ID_CANCEL);
  this->AddChild(this->m_cancelButton);
}

// OFFSET: 0x008DE520
// FUNCTION: fn_12169
void UIDisconnectedServerMsgWnd::OnCreate(int width, int height) {
  auto* button = new UIBitmapButton();
  button->SetBitmap("유저인터페이스\\btn_ok.bmp", BUTTON_STATE_NORMAL, 0);
  button->SetBitmap("유저인터페이스\\btn_ok_a.bmp", BUTTON_STATE_HOVER, 0);
  button->SetBitmap("유저인터페이스\\btn_ok_b.bmp", BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(234, 96);
  button->SetId(ID_OK);
  this->AddChild(button);
  this->m_message0 = ID_OK;

  this->m_viewer = new UITextViewer();
  this->m_viewer->Configure(10, 22, width - 20, height - 55, 0);
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  this->m_viewer->SetBackgroundColor(0xFF000000u | RGB(red, green, blue));
  this->AddChild(this->m_viewer);
  this->m_viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_UNABLE_TO_CONNECT_SERVER)), 38, 0, 0);
}

// OFFSET: 0x008DE6D0
// FUNCTION: fn_12170
void UIEmailAddressWnd::OnCreate(int, int) {
  g_modeMgr.currentMode->SendMsg(LMM_GET_EMAIL_ADDRESS, 0, 0, 0, 0);
  this->m_edit = new UIEditCtrl();
  this->m_edit->SetSize(this->geometry.width - 77, 16);
  this->m_edit->Move(15, 22);
  this->m_edit->maximum = 49;
  this->m_edit->Background(232, 232, 232);
  this->m_edit->SetText("");
  this->m_edit->mask = 42;
  this->AddChild(this->m_edit);
  g_windowMgr.SetFocus(this->m_edit);
  this->m_edit->SelectAll();

  {
    const std::string prefix("유저인터페이스\\");
    const int x = this->geometry.width - 55;
    const int y = this->geometry.height - 28;
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + "btn_ok" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + "btn_ok_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + "btn_ok_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(x, y);
    button->SetId(ID_OK);
    this->AddChild(button);
  }
  this->m_message0 = ID_OK;
}

// OFFSET: 0x008E9360
// FUNCTION: fn_12202
void UIStorePasswordInputWnd::OnCreate(int, int) {
}

// OFFSET: 0x008ED130
// FUNCTION: fn_12214
void UIChooseSellBuyWnd::Paint() {
  auto* bitmap = static_cast<CBitmapRes*>(
    ResourceMgr::Instance().Load(Resolve("유저인터페이스\\win_msgbox.bmp")));
  this->DrawBitmap(0, 0, bitmap, false);
}

// OFFSET: 0x008ED170
// FUNCTION: fn_12215
void UIChooseWarpWnd::Paint() {
  this->DrawBorder(0, 0, 0, 0);
}

// OFFSET: 0x008ED180
// FUNCTION: fn_12216
void UIChooseWnd::Paint() {
  this->DrawBorder(0, 0, 0, 0);
}

// OFFSET: 0x008ED190
// FUNCTION: fn_12217
void UIComboBoxIDWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
}

// OFFSET: 0x008ED1A0
// FUNCTION: fn_12218
void UIComboBoxWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
}

// OFFSET: 0x008ED1B0
// FUNCTION: fn_12219
void UIDisconnectedServerMsgWnd::Paint() {
  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\win_msgbox.bmp")));
  this->DrawBitmap(0, 0, bitmap, false);
}

// OFFSET: 0x008ED1F0
// FUNCTION: fn_12220
void UIEmailAddressWnd::Paint() {
  this->DrawBorder(0, 0, 0, 0);
  const char* text = LookupMessage(g_serviceType == ServiceKorea ? MSI_ENTER_PEOPLE_BIRTH : MSI_ENTER_EMAIL);
  this->DrawTextAt(15, 6, text, 0, 0, 12, 0, 0, 0);
}

// OFFSET: 0x008ED240
// FUNCTION: fn_12221
void UIEquipWnd::Paint() {
  if (CBitmapRes* titleBar = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\titlebar_fix.bmp")))) {
    this->DrawBitmap(0, 0, titleBar, false);
  }
  this->DrawPanelBackground(17, 0, "");
  this->FillRegion(this->m_tabs->geometry.width, 34, this->geometry.width - this->m_tabs->geometry.width, 1, 0xC3C3C3);

  if (this->m_viewOther == 1) {
    char title[100];
    std::sprintf(title, LookupMessage(MSI_OTHERUSER_EQUIPED_ITEM), g_session.m_equipViewName);
    this->DrawTextAt(17, 4, title, 0, 0, 12, 0xFFFFFF, 0, 0);
    this->DrawTextAt(16, 3, title, 0, 0, 12, 0, 0, 0);
  } else {
    this->DrawTextAt(17, 4, LookupMessage(MSI_EQUIPED_ITEM), 0, 0, 12, 0xFFFFFF, 0, 0);
    this->DrawTextAt(16, 3, LookupMessage(MSI_EQUIPED_ITEM), 0, 0, 12, 0, 0, 0);
  }

  if (this->geometry.height == 17) {
    return;
  }

  const int viewOther = this->m_viewOther;
  if (
    CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(
      Resolve(viewOther != 0 ? "유저인터페이스\\basic_interface\\equipwin_bg.bmp" : "유저인터페이스\\basic_interface\\equipwin_bg2.bmp")
    ))
  ) {
    this->DrawBitmap(0, this->m_contentTop + 17, bitmap, false);
  }

  if (this->m_page == EQUIPMENT_PAGE_TITLE) {
    this->FillRegion(1, this->m_contentTop + 15, this->geometry.width - 2, 131, 0xFFFFFF);
    this->DrawRectOutline(2, this->m_contentTop + 38, this->geometry.width - 4, 107, 0x646464);
    const std::string jobTitle = g_session.GetJobTitleString(g_session.jobTitle);
    this->DrawCenteredText(1, this->m_contentTop + 20, jobTitle.c_str(), this->geometry.width - 2, 0, 13, 0, 1);
  }
  if (this->m_page == EQUIPMENT_PAGE_DAMAGE_SKIN) {
    this->DrawDamageSkinPage();
  }

  if (this->m_page == EQUIPMENT_PAGE_NORMAL || this->m_page == EQUIPMENT_PAGE_COSTUME) {
    if (CBitmapRes* invert = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\item_invert.bmp")))) {
      int columns[2] = {4, 248};
      constexpr int highlightCount = sizeof(this->m_highlight) / sizeof(this->m_highlight[0]);
      for (int i = 0; i < highlightCount; ++i) {
        const int slot = this->m_highlight[i];
        if (slot >= 0 && slot <= 7) {
          this->DrawBitmap(columns[slot / 4], this->m_contentTop + 51 + 26 * (slot % 4), invert, true);
        } else if (slot == 8 || slot == 9) {
          this->DrawBitmap(columns[slot % 4], this->m_contentTop + 25, invert, true);
        }
      }
    }

    this->DrawEquipSlots();
    this->RefreshLook();
    FuncDrawWNDChar(
      this,
      this->geometry.width / 2 + 1,
      149,
      static_cast<unsigned char>(this->GetSex()),
      static_cast<short>(this->GetJob()),
      this->GetJob(),
      static_cast<short>(this->GetCostumeJob()),
      static_cast<short>(this->GetHead()),
      static_cast<short>(this->GetLowerHeadgear()),
      static_cast<short>(this->GetUpperHeadgear()),
      static_cast<short>(this->GetMiddleHeadgear()),
      this->robeId,
      0,
      g_session.madogearType,
      this->bodyStyle,
      this->headPalette,
      0,
      0,
      this->m_updateTick
    ).Draw(false);

    if (this->m_viewOther == 0) {
      if (this->m_page == EQUIPMENT_PAGE_NORMAL) {
        ITEM_INFO dragItem = g_session.LookupClientItemByIdentity(g_session.equippedArrowIndex);
        if (dragItem.itemIndex > 0) {
          this->DrawItemIcon(this->geometry.width / 2 - 25, this->m_contentTop + 44, dragItem, 0);
          this->DrawItemName(this->geometry.width / 2 - 25, this->m_contentTop + 68, 40, &dragItem, 0, 0, 12);
        }
        this->m_otherButton->Enable(1);
        this->m_viewButton->Enable(1);
      } else {
        this->m_otherButton->Enable(0);
        this->m_viewButton->Enable(0);
      }
    }
  }

  if (this->swapWindow) {
    this->swapWindow->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x008EE230
// FUNCTION: fn_12223
void UIGraffiStrboxWnd::Paint() {
  const int titleHeight = this->DrawTitleBar(false, "", 0);
  this->DrawPanelBackground(titleHeight, 0, "");
  this->DrawButtonBar(2, 0, 1);
  this->DrawTextAt(17, 23, LookupMessage(MSI_TALKBOX_WINDOW_MSG), 0, 0, 12, 0xFFFFFF, 0, 0);
  this->DrawTextAt(16, 22, LookupMessage(MSI_TALKBOX_WINDOW_MSG), 0, 0, 12, 0, 0, 0);
}

// OFFSET: 0x008EE9D0
// FUNCTION: fn_12227
void UIItemParamChangeDisplayWnd::Paint() {
  char text[128];
  this->DrawBorder(0, 0, 0, 0);
  std::sprintf(text, LookupMessage(MSI_ATK));
  this->DrawTextAt(20, 10, text, 0, 0, 12, 0, 0, 0);
  std::sprintf(text, "%d", this->m_before);
  this->DrawTextAt(70, 10, text, 0, 0, 12, 0, 0, 0);
  if (this->m_before < this->m_after) {
    this->FillTriangleRegion(90 + 4, 11, 90, 19, 90 + 8, 19, 0xFF);
  } else if (this->m_before == this->m_after) {
    this->FillTriangleRegion(90, 13, 90 + 8, 13, 90, 17, 0x505050);
    this->FillTriangleRegion(90 + 8, 13, 90, 17, 90 + 8, 17, 0x505050);
  } else {
    this->FillTriangleRegion(90, 11, 90 + 8, 11, 90 + 4, 19, 0xFF0000);
  }
  std::sprintf(text, "%d", this->m_after);
  this->DrawTextAt(110, 10, text, 0, 0, 12, 0, 0, 0);

  std::sprintf(text, LookupMessage(MSI_DEF));
  this->DrawTextAt(152, 10, text, 0, 0, 12, 0, 0, 0);
  std::sprintf(text, "%d", this->m_beforeSecond);
  this->DrawTextAt(202, 10, text, 0, 0, 12, 0, 0, 0);
  if (this->m_beforeSecond < this->m_afterSecond) {
    this->FillTriangleRegion(222 + 4, 11, 222, 19, 222 + 8, 19, 0xFF);
  } else if (this->m_beforeSecond == this->m_afterSecond) {
    this->FillTriangleRegion(222, 13, 222 + 8, 13, 222, 17, 0x505050);
    this->FillTriangleRegion(222 + 8, 13, 222, 17, 222 + 8, 17, 0x505050);
  } else {
    this->FillTriangleRegion(222, 11, 222 + 8, 11, 222 + 4, 19, 0xFF0000);
  }
  std::sprintf(text, "%d", this->m_afterSecond);
  this->DrawTextAt(242, 10, text, 0, 0, 12, 0, 0, 0);
}

// OFFSET: 0x008EECD0
// FUNCTION: fn_12228
void UILoadingWnd::Paint() {
}

// OFFSET: 0x008EED00
// FUNCTION: fn_12230
void UIMenuWnd::Paint() {
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(6, 6, red, green, blue);
  this->ClearSurface(RGB(red, green, blue));
  {
    unsigned fillRed, fillGreen, fillBlue;
    g_skinInfo.PaletteChannels(2, 2, fillRed, fillGreen, fillBlue);
    this->FillRegion(1, 1, this->geometry.width - 2, this->geometry.height - 2, RGB(fillRed, fillGreen, fillBlue));
  }

  auto* leftUp = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\sysboxs_lu.bmp")));
  this->DrawBitmap(0, 0, leftUp, false);
  auto* leftDown = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\sysboxs_ld.bmp")));
  this->DrawBitmap(0, this->geometry.height - leftDown->image.height, leftDown, false);
  auto* rightUp = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\sysboxs_ru.bmp")));
  this->DrawBitmap(this->geometry.width - rightUp->image.width, 0, rightUp, false);
  auto* rightDown = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\sysboxs_rd.bmp")));
  this->DrawBitmap(this->geometry.width - rightDown->image.width, this->geometry.height - rightDown->image.height, rightDown, false);

  g_skinInfo.PaletteChannels(6, 2, red, green, blue);
  const int count = static_cast<int>(this->m_items.size());
  for (int index = 0; index < count; ++index) {
    int separator;
    if (this->m_items[index] == g_menuSeparator) {
      separator = 1;
    } else {
      separator = 0;
    }
    int unique = 1;
    if (index > 0 && this->m_items[index - 1] == this->m_items[index]) {
      unique = 0;
    }
    if (index == this->m_selected) {
      if (!separator) {
        if (unique) {
          this->FillRegion(3, this->m_itemHeight / 2 * index + 1, this->geometry.width - 6, this->m_itemHeight - 2, RGB(red, green, blue));
        } else {
          this->FillRegion(3, this->m_itemHeight / 2 * (index - 1) + 1, this->geometry.width - 6, this->m_itemHeight - 2, RGB(red, green, blue));
        }
      }
    }
    if (!separator) {
      if (unique) {
        this->DrawTextAt(3, this->m_itemHeight * index / 2 + 1, this->m_items[index].c_str(), 0, 0, 12, this->m_colors[index], 0, 0);
      } else {
        this->DrawTextAt(3, this->m_itemHeight * (index - 1) / 2 + 1, this->m_items[index].c_str(), 0, 0, 12, this->m_colors[index], 0, 0);
      }
    } else {
      unsigned lineRed, lineGreen, lineBlue;
      g_skinInfo.PaletteChannels(14, 6, lineRed, lineGreen, lineBlue);
      this->FillRegion(0, this->m_itemHeight * index / 2 + 2, this->geometry.width, 1, RGB(lineRed, lineGreen, lineBlue));
    }
  }
}

// OFFSET: 0x008EF0A0
// FUNCTION: fn_12231
void UIMinimapZoomWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
  int column = 0;
  int row = 0;
  g_modeMgr.GetGameMode()->PlayerCell(&column, &row);
  const std::string text = FormatOwnedString(" %d  %d", column, row);
  this->DrawTextAt(19, 128, text.c_str(), 0, 0, 12, 0, 0, 0);
  this->DrawTextAt(20, 128, text.c_str(), 0, 0, 12, 0xFFFFFF, 0, 0);
}

// OFFSET: 0x008CF870
// FUNCTION: fn_12079
__forceinline UIBitmapButton* UIFrameWnd::AddNumberedButton(int id, int x, int y, const char* name, const char* tooltip, bool prefix) {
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

// OFFSET: 0x008E3340
// FUNCTION: fn_12182
void UIMinimapZoomWnd::OnCreate(int, int) {
  const int xs[5] = {1, this->geometry.width - 55, this->geometry.width - 41, this->geometry.width - 27, this->geometry.width - 13};
  const int ys[5] = {128, 128, 128, 128, 128};
  const int ids[5] = {ID_TOGGLE_MINIMAP_MARKERS, ID_PLUS, ID_MINUS, ID_BUTTON1, ID_OPEN_WORLD_MAP};
  const char* tooltips[5] = {
    LookupMessage(MSI_MINIMAP_TIP_POS_ON), LookupMessage(MSI_MINIMAP_TIP_ZOOM_IN), LookupMessage(MSI_MINIMAP_TIP_ZOOM_OUT),
    LookupMessage(MSI_MINIMAP_TIP_MAP_VIEW), LookupMessage(MSI_MINIMAP_TIP_WORLD_VIEW)
  };
  const char* names[5] = {"object", "plus", "minus", "mini", "viewon"};
  const std::string prefix("minimap\\i_");

  this->m_buttons.clear();
  constexpr int buttonCount = sizeof(names) / sizeof(names[0]);
  for (int i = 0; i < buttonCount; ++i) {
    const char* tooltip = tooltips[i];
    const std::string name = prefix + names[i];
    UIBitmapButton* button = this->AddNumberedButton(ids[i], xs[i], ys[i], name.c_str(), tooltip, true);
    this->m_buttons.push_back(button);
  }

  this->SendMsg(this, UM_COMMAND, ID_REFRESH_MINIMAP_BUTTONS, 0, 0, 0);

  for (int index = 0;; ++index) {
    CTownInfoMgr* townInfoMgr = g_townInfoMgr;
    TownInfo town = townInfoMgr->GetTownInfo(g_modeMgr.GetGameMode()->MapName(), index);
    if (town.image.empty()) {
      break;
    }
    this->AddTownButton(index, town);
  }
}

// OFFSET: 0x008FF130
// FUNCTION: fn_12357
int UIMinimapZoomWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message != UM_COMMAND) {
    return this->UIWindow::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  switch (argument1) {
  case ID_BUTTON1:
    if (!g_session.IsNavigationAllowed()) {
      g_windowMgr.Confirm(LookupMessage(MSI_MINIMAP_MSG_16), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    } else if (!g_windowMgr.CloseWindow(WID_MINIMAPWND)) {
      g_windowMgr.EnsureWindow(WID_MINIMAPWND);
    }
    return 0;
  case ID_PLUS:
    g_windowMgr.minimapZoom += (g_windowMgr.minimapZoom / 3.0f + g_windowMgr.minimapZoom) * 0.25f;
    if (g_windowMgr.minimapZoom > 4.0f) {
      g_windowMgr.minimapZoom = 4.0f;
    }
    return 0;
  case ID_MINUS:
    g_windowMgr.minimapZoom -= g_windowMgr.minimapZoom * 0.25f;
    if (g_windowMgr.minimapZoom < 1.0f) {
      g_windowMgr.minimapZoom = 1.0f;
    }
    return 0;
  case ID_TOGGLE_MINIMAP_MARKERS:
    g_windowMgr.minimapMarkersVisible = g_windowMgr.minimapMarkersVisible == 0;
    for (auto it = this->m_zoom.begin(); it != this->m_zoom.end(); ++it) {
      static_cast<UIButton*>(it->second)->Enable(g_windowMgr.minimapMarkersVisible);
    }
    this->Invalidate();
    return 0;
  case ID_OPEN_WORLD_MAP:
    if (!g_windowMgr.CloseWindow(WID_ROMAPWND)) {
      g_windowMgr.EnsureWindow(WID_ROMAPWND);
    }
    return 0;
  case ID_SHOW_MINIMAP_ZOOM_BUTTON: {
    const auto it = this->m_zoom.find(argument2);
    if (it != this->m_zoom.end()) {
      static_cast<UIButton*>(it->second)->Enable(1);
      it->second->Move(static_cast<int>(argument3) - this->geometry.x, static_cast<int>(argument4) - this->geometry.y);
    }
    this->Invalidate();
    return 0;
  }
  case ID_HIDE_MINIMAP_ZOOM_BUTTON: {
    const auto it = this->m_zoom.find(argument2);
    if (it != this->m_zoom.end()) {
      static_cast<UIButton*>(it->second)->Enable(0);
    }
    this->Invalidate();
    return 0;
  }
  case ID_REFRESH_MINIMAP_BUTTONS: {
    const unsigned char enabled = g_serviceOptions.Get(TT_SHOW_MINIMAP_BUTTON_ONOFF);
    for (UIWindow* button : this->m_buttons) {
      static_cast<UIButton*>(button)->Enable(enabled);
    }
    this->Invalidate();
    [[fallthrough]];
  }
  default: {
    std::string mapName = g_modeMgr.GetGameMode()->MapName();
    CTownInfoMgr* townInfoMgr = g_townInfoMgr;
    TownInfo town = townInfoMgr->GetTownInfo(mapName, static_cast<unsigned int>(argument1 - 1000));
    if (town.image.empty()) {
      break;
    }

    const std::size_t extension = mapName.find_first_of(".");
    if (extension != std::string::npos) {
      mapName = mapName.substr(0, extension);
    }
    g_navigationManager.StartNavigation(mapName.c_str(), NAVIGATION_TARGET_CELL, 5, true, town.x, town.y, 1002);
    return 0;
  }
  }

  return 0;
}

// OFFSET: 0x0090C020
// FUNCTION: fn_12437
void UIMinimapZoomWnd::AddTownButton(int index, TownInfo town) {
  UIBitmapButton* button = new UIBitmapButton();
  button->SetBitmap(town.image.c_str(), BUTTON_STATE_NORMAL, 0);
  button->SetBitmap(town.image.c_str(), BUTTON_STATE_HOVER, 0);
  button->SetBitmap(town.image.c_str(), BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(0, 0);
  button->Enable(0);
  button->SetId(index + 1000);
  button->SetTooltip(town.name.c_str());
  this->AddChild(button);
  this->m_zoom.insert(std::make_pair(index, button));
}

// OFFSET: 0x008EF1A0
// FUNCTION: fn_12232
void UIMonsterDisplayWnd::Paint() {
  this->DrawTitleBar(true, "", 0);
  {
    unsigned red, green, blue;
    g_skinInfo.PaletteChannels(2, 2, red, green, blue);
    this->FillRegion(0, 17, this->geometry.width, this->geometry.height - 38, RGB(red, green, blue));
  }

  char spriteName[128];
  char actionName[128];
  std::sprintf(spriteName, "npc\\%s.spr", this->m_name.c_str());
  std::sprintf(actionName, "npc\\%s.act", this->m_name.c_str());
  if (!ResourceMgr::Instance().Exists(actionName) || !ResourceMgr::Instance().Exists(spriteName)) {
    return;
  }

  const auto* action = static_cast<CActRes*>(ResourceMgr::Instance().Load(actionName));
  const auto* sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(spriteName));
  if (!action || !sprite) {
    return;
  }

  const ActionFrame& frame = action->Frame(0, 0);
  const auto* palette = sprite->palette;
  SpriteAtlasRecord record{};
  int left = 0;
  int top = 0;
  int offsetX = 0;
  int offsetY = 0;
  int index;
  for (index = 0; index < frame.cellCount; ++index) {
    const SpriteFrameCell& cell = frame.Cell(index);
    if (cell.image == -1) {
      continue;
    }

    const SpriteRleImage* image = sprite->images[cell.imageType][cell.image];
    if (left < -cell.x) {
      left = -cell.x;
      offsetX = (75 - image->width) / 2;
    }
    if (top < -cell.y) {
      top = -cell.y;
      offsetY = (125 - image->height) / 2;
    }
  }

  for (index = 0; index < frame.cellCount; ++index) {
    const SpriteFrameCell& cell = frame.Cell(index);
    if (cell.image == -1) {
      continue;
    }

    record.v0 = 0.0f;
    record.u0 = 0.0f;
    const SpriteRleImage* image = sprite->images[cell.imageType][cell.image];
    CTexture* texture;
    if (cell.imageType == 0) {
      texture = g_renderer->atlas.Find(image, palette, record);
      if (!texture) {
        texture = g_renderer->atlas.Insert(image, palette, record);
      }
    } else {
      texture = image->surface;
    }

    int width = image->width;
    int height = image->height;
    int x = cell.x + offsetX + left;
    int y = cell.y + offsetY + top;
    if (x < 0) {
      x = 0;
    }
    if (y < 0) {
      y = 0;
    }
    if (y + height > 125) {
      height = 125 - y;
    }
    if (x + width > 75) {
      width = 75 - x;
    }
    this->geometry.surface->DrawSurface(
      x, y, texture, static_cast<int>(record.u0 * 256.0f), static_cast<int>(record.v0 * 256.0f),
      width, height,
      cell.mirrored, image->doubleWidth + 1, image->doubleHeight + 1, 0
    );
  }
}

// OFFSET: 0x008EF590
// FUNCTION: fn_12233
void UINoticeConfirmWnd::Paint() {
  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\win_msgbox.bmp")));
  this->DrawBitmap(0, 0, bitmap, false);
}

// OFFSET: 0x008EF7F0
// FUNCTION: fn_12235
void UINotifyLevelUpWnd::Paint() {
}

// OFFSET: 0x008EF800
// FUNCTION: fn_12236
void UINotifyQuestWnd::Paint() {
}

// OFFSET: 0x008EF810
// FUNCTION: fn_12237
void UINpcEditDialogWnd::Paint() {
  this->DrawBorder(0, 0, 0, 0);
  this->DrawTextAt(15, 6, g_serviceType == ServiceBrazil ? "Insira o Numero" : "Input number ", 0, 0, 12, 0, 0, 0);
}

// OFFSET: 0x008EF850
// FUNCTION: fn_12238
void UINpcTextEditDialogWnd::Paint() {
  this->DrawBorder(0, 0, 0, 0);
  if (!this->m_tagCtrl) {
    return;
  }

  this->m_tagCtrl->SetTaggedText(std::string(this->edit->Text()), this->edit->geometry.width);
  this->m_tagCtrl->UpdateItemTags();
  if (this->m_tagCtrl->previousTagCount == 0) {
    delete this->m_tagCtrl;
    this->m_tagCtrl = nullptr;
  }
}

// OFFSET: 0x008FFC90
// FUNCTION: fn_12365
int UINpcEditDialogWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (g_windowMgr.rodexComposeWnd) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RODEX_CHOOSEWND_FAILED)), 0x64FFFF, 0, 0, 0);
    return 0;
  }

  switch (message) {
  case UM_COMMAND: {
    this->RecordResponse(static_cast<int>(argument1), argument2, argument3, argument4);
    if (argument1 == ID_OK && this->edit->Length()) {
      CMode* mode = g_modeMgr.currentMode;
      const int number = std::atoi(this->edit->Text());
      mode->SendMsg(MM_SEND_NUMBER_TO_NPC, this->npcId, number, 0, 0);
      g_windowMgr.CloseWindow(WID_NPCEDITDIALOGWND);
    }
    return 0;
  }
  case UM_SETNAID: {
    this->npcId = static_cast<int>(argument1);
    return 0;
  }
  }

  return this->UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x008FFD70
// FUNCTION: fn_12366
int UINpcTextEditDialogWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_COMMAND: {
    this->RecordResponse(static_cast<int>(argument1), argument2, argument3, argument4);
    if (Replay::Instance().state == REPLAY_STATE_PLAYING) {
      this->edit->SetText("임시");
    }

    if (argument1 == ID_OK && this->edit->Length()) {
      std::string text(this->edit->Text());
      const std::size_t newline = text.find('\n');
      if (newline != std::string::npos) {
        text = text.substr(0, newline);
        this->edit->SetText(text.c_str());
      }

      if (!g_forbiddenWords.Allows(this->edit->Text())) {
        this->edit->TextColor(255, 0, 0, 0xFFFFFFFF);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BAD_SENTANGE)), 0xFF, 0, 0, 0);
        return 0;
      }

      CMode* mode = g_modeMgr.currentMode;
      CTagMgr* parser = g_navigationLinkParser;
      if (parser->HasLink(std::string(this->edit->Text()))) {
        this->edit->SetText("");
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MSG_IS_ILLEGAL_MSG)), 0xFF, 0, 0, 0);
        break;
      }
      if (!this->edit->LinkedText().empty() && this->m_tagCtrl && !this->m_tagCtrl->linkedText.empty()) {
        this->edit->SetText("");
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MSG_IS_ILLEGAL_MSG)), 0xFF, 0, 0, 0);
        break;
      }

      if (!this->edit->LinkedText().empty()) {
        mode->SendMsg(MM_SEND_TEXT_TO_NPC, this->npcId, reinterpret_cast<int>(this->edit->Text()), reinterpret_cast<int>(this->edit->LinkedText().c_str()), 0);
      } else if (this->m_tagCtrl && this->m_tagCtrl->linkedText != "") {
        CTagMgr* linkParser = g_navigationLinkParser;
        if (linkParser->HasUnownedItemLink(std::string(this->m_tagCtrl->linkedText.c_str())) == true) {
          this->edit->SetText("");
          break;
        }
        mode->SendMsg(
          MM_SEND_TEXT_TO_NPC, this->npcId, reinterpret_cast<int>(this->edit->Text()), reinterpret_cast<int>(this->m_tagCtrl->linkedText.c_str()), 0
        );
      } else {
        mode->SendMsg(MM_SEND_TEXT_TO_NPC, this->npcId, reinterpret_cast<int>(this->edit->Text()), 0, 0);
      }

      g_windowMgr.CloseWindow(WID_NPCTEXTEDITDIALOGWND);
    }
    break;
  }
  default:
    if (g_windowMgr.rodexComposeWnd) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RODEX_CHOOSEWND_FAILED)), 0x64FFFF, 0, 0, 0);
      return 0;
    }

    if (message != UM_SETNAID) {
      return this->UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
    }

    this->npcId = static_cast<int>(argument1);
    return 0;
  }
  return 0;
}

// OFFSET: 0x008EF9A0
// FUNCTION: fn_12239
void UIPartyInvitationToWnd::Paint() {
  const int titleHeight = this->DrawTitleBar(true, LookupMessage(MSI_INVITE_PARTY), 0);
  this->DrawPanelBackground(titleHeight, 0, "");
  this->DrawButtonBar(2, 0, 1);
  this->DrawTextAt(10, 22, LookupMessage(MSI_PUT_PLAYER_NAME_IN), 0, 0, 12, 0, 0, 0);
}

// OFFSET: 0x008EFA00
// FUNCTION: fn_12240
void UIPartySettingWnd::Paint() {
  const char* title = LookupMessage(this->m_mode != PARTY_SETTING_LAYOUT_CREATE ? MSI_PARTYSETTING : MSI_CREATE_PARTY);
  const int titleHeight = this->DrawTitleBar(true, title, 0);
  this->DrawPanelBackground(titleHeight, 0, "");
  this->DrawButtonBar(2, 0, 1);

  if (this->m_mode == PARTY_SETTING_LAYOUT_EXP_SHARE) {
    this->DrawTextAt(10, 22, LookupMessage(MSI_HOWEXPDIV), 0, 0, 12, 0, 0, 0);
  } else if (this->m_mode == PARTY_SETTING_LAYOUT_CREATE) {
    this->DrawTextAt(10, 22, LookupMessage(MSI_PUT_PARTY_NAME_IN), 0, 0, 12, 0, 0, 0);
  }

  this->DrawTextAt(10, this->m_mode + 82, LookupMessage(MSI_HOWITEMDIV), 0, 0, 12, 0, 0, 0);
  this->DrawTextAt(10, this->m_mode + 17, LookupMessage(MSI_HOWITEMCOLLECT), 0, 0, 12, 0, 0, 0);
}

// OFFSET: 0x008EFAF0
// FUNCTION: fn_12241
void UIPasswordWnd::Paint() {
  this->DrawBorder(0, 0, 0, 0);
}

// OFFSET: 0x009002D0
// FUNCTION: fn_12367
int UIPartyInvitationToWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message != UM_COMMAND) {
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  switch (argument1) {
  case ID_OK: {
    std::string name("");
    name = this->m_edit->Text();
    this->m_edit->SelectAll();
    if (std::strlen(name.c_str()) != 0) {
      g_modeMgr.GetGameMode()->SendMsg(MM_REQ_JOIN_GROUP, reinterpret_cast<int>(name.c_str()), 0, 0, 0);
    } else {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PLEASE_PUT_CHARACTER_NAME_IN)), 0xFF, 0, 0, 0);
    }
    break;
  }
  case ID_CANCEL:
    g_windowMgr.CloseWindow(WID_PARTYINVITATIONTOWND);
    break;
  }

  return 0;
}

// OFFSET: 0x00900490
// FUNCTION: fn_12368
int UIPartySettingWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  constexpr int expShareButtonCount = sizeof(this->m_expShareButtons) / sizeof(this->m_expShareButtons[0]);
  switch (message) {
  case UM_REFRESH:
    if (this->m_mode == PARTY_SETTING_LAYOUT_PARTY_COUNT) {
      g_windowMgr.CloseWindow(WID_PARTYSETTINGWND_PARTYCOUNT);
      break;
    }

    this->Invalidate();
    this->m_expShare = g_session.partyExpShare;
    this->m_itemShare = g_session.partyItemCollect;
    this->m_itemDistribute = g_session.partyItemDistribute;
    for (int i = 0; i < expShareButtonCount; ++i) {
      this->m_expShareButtons[i]->SendMsg(this, UM_SETSTATE, this->m_expShare == i, 0, 0, 0);
      if (this->m_itemShareButtons[i]) {
        this->m_itemShareButtons[i]->SendMsg(this, UM_SETSTATE, this->m_itemShare == i, 0, 0, 0);
      }
    }
    if (this->m_itemDistributeButton) {
      this->m_itemDistributeButton->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
    }
    break;
  case UM_SETINFO:
    this->m_placement = reinterpret_cast<PartySettingWndInfo*>(a);
    if (!this->m_placement->IsValid()) {
      this->m_placement->Reset();
    }
    this->Move(this->m_placement->x, this->m_placement->y);
    break;
  case UM_COMMAND:
    switch (a) {
    case ID_OK: {
      if (this->m_mode != PARTY_SETTING_LAYOUT_CREATE) {
        g_windowMgr.CloseWindow(WID_PARTYSETTINGWND_PARTYCOUNT);
      }
      CGameMode* mode = g_modeMgr.GetGameMode();
      if (g_session.PartyCount() == 0) {
        if (this->m_mode == PARTY_SETTING_LAYOUT_CREATE) {
          std::string name("");
          name = this->m_nameEdit->Text();
          if (name.find("#") != std::string::npos) {
            g_windowMgr.SendNotice(
              UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOT_USING_SPECIALLETTERS_ON_PARTYNAME)), 0xFF, 0, 0, 0
            );
            break;
          }
          if (name.find(s_partyItemLinkOpen) != std::string::npos || name.find(s_partyItemLinkClose) != std::string::npos) {
            g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOT_USING_TAG_TO_NAME)), 0xFF, 0, 0, 0);
            break;
          }
          if (std::strlen(name.c_str()) != 0) {
            mode->SendMsg(MM_WHISPER_FILTER, reinterpret_cast<std::intptr_t>(name.c_str()), 0, 0, 0);
            g_windowMgr.CloseWindow(WID_PARTYSETTINGWND_PARTYCOUNT);
            g_windowMgr.CloseWindow(WID_PARTYSETTINGWND_HEIGHT_220);
            mode->SendMsg(MM_CONFORM_MAKEGROUP, 0, this->m_itemShare, this->m_itemDistribute, 0);
          } else {
            g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PLEASE_PUT_PARTY_NAME_IN)), 0xFF, 0, 0, 0);
          }
        } else {
          mode->SendMsg(MM_CONFORM_MAKEGROUP, 0, this->m_itemShare, this->m_itemDistribute, 0);
        }
        break;
      }

      if (g_session.partyLeader != 0 && (this->m_expShare != g_session.partyExpShare || this->m_itemShare != g_session.partyItemCollect ||
                                         this->m_itemDistribute != g_session.partyItemDistribute)) {
        mode->SendMsg(MM_GROUPINFO_CHANGE_V2, this->m_expShare, this->m_itemShare, this->m_itemDistribute, 0);
      }
      break;
    }
    case ID_CANCEL:
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_PARTYSETTINGWND_PARTYCOUNT);
      g_windowMgr.CloseWindow(WID_PARTYSETTINGWND_HEIGHT_220);
      break;
    case ID_RADIOBTN:
      if (g_session.PartyCount() != 0 && g_session.partyLeader == 0) {
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        const char* notice = LookupMessage(MSI_ONLY_PARTYMASTER);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(notice), 0xFFFF64, CHAT_MESSAGE_PARTY_STATUS_CHANGE, 0, 0);
        break;
      }

      if (sender == this->m_expShareButtons[0] || sender == this->m_expShareButtons[1]) {
        for (int i = 0; i < expShareButtonCount; ++i) {
          if (sender == this->m_expShareButtons[i]) {
            this->m_expShare = i;
            this->m_expShareButtons[i]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
          } else {
            this->m_expShareButtons[i]->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
          }
        }
      }
      if (sender == this->m_itemShareButtons[0] || sender == this->m_itemShareButtons[1]) {
        constexpr int itemShareButtonCount = sizeof(this->m_itemShareButtons) / sizeof(this->m_itemShareButtons[0]);
        for (int i = 0; i < itemShareButtonCount; ++i) {
          if (sender == this->m_itemShareButtons[i]) {
            this->m_itemShare = i;
            this->m_itemShareButtons[i]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
          } else {
            this->m_itemShareButtons[i]->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
          }
        }
      }
      break;
    }
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
  return 0;
}

// OFFSET: 0x00900A80
// FUNCTION: fn_12369
int UIPasswordWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    if (a == ID_OK) {
      CMode* mode = g_modeMgr.currentMode;
      mode->SendMsg(MM_REQ_ENTER_ROOM, this->roomId, reinterpret_cast<int>(this->m_edit->Text()), 0, 0);
      g_windowMgr.CloseWindow(WID_PASSWORDWND);
    }
    return 0;
  case UM_SETROOMID:
    this->roomId = static_cast<int>(a);
    return 0;
  default:
    return this->UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
}

// OFFSET: 0x008EFCF0
// FUNCTION: fn_12244
void UIProhibitListWnd::Paint() {
  char text[256];

  const int titleHeight = this->DrawTitleBar(true, LookupMessage(MSI_PROHIBIT_LIST), 0);
  this->DrawPanelBackground(titleHeight, 0, "");
  const char* cornerNames[3] = {"유저인터페이스\\sysboxs_ld.bmp", "유저인터페이스\\sysboxs_rd.bmp"};
  auto* left = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(cornerNames[0])));
  this->DrawBitmap(0, this->geometry.height - left->image.height, left, false);
  auto* right = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(cornerNames[1])));
  this->DrawBitmap(this->geometry.width - right->image.width, this->geometry.height - right->image.height, right, false);

  int y = 0;
  const int count = static_cast<int>(g_session.m_prohibitionLog.size());
  for (int index = 0; index < count; ++index) {
    const ProhibitionLogEntry& entry = g_session.m_prohibitionLog[index];
    if (std::strcmp(entry.serverName, g_session.m_serverName.c_str()) != 0 || entry.aid != this->m_aid) {
      continue;
    }

    if (y == 0) {
      std::sprintf(text, "AID : %d        CharacterName : %s", entry.aid, entry.name);
      this->DrawTextAt(10, 25, text, 0, 0, 12, 0, 0, 0);
      std::sprintf(text, "ServerName : %s", g_session.m_prohibitionLog[index].serverName);
      this->DrawTextAt(10, 41, text, 0, 0, 12, 0, 0, 0);
    }

    const ProhibitionLogEntry& record = g_session.m_prohibitionLog[index];
    const int date = static_cast<int>(record.date);
    const int time = static_cast<int>(record.time);
    std::sprintf(
      text, "ProhibitTime : %d분   LogTime : %d년 %d월 %d일   %d시 %d분 %d초", record.minutes, date >> 16 & 0xFFFF, date >> 8 & 0xFF, date & 0xFF, time >> 16 & 0xFF,
      time >> 8 & 0xFF, time & 0xFF
    );
    this->DrawTextAt(10, y + 65, text, 0, 0, 12, 0, 0, 0);
    y += 18;
  }
}

// OFFSET: 0x008EFF60
// FUNCTION: fn_12245
void UIQuitWnd::Paint() {
  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\win_msgbox.bmp")));
  this->DrawBitmap(0, 0, bitmap, false);
}

// OFFSET: 0x008EFFA0
// FUNCTION: fn_12246
void UIRestartWnd::Paint() {
  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\win_msgbox.bmp")));
  this->DrawBitmap(0, 0, bitmap, false);
}

// OFFSET: 0x008EFFE0
// FUNCTION: fn_12247
void UISayDialogWnd::Paint() {
  this->DrawBorder(0, 0, 0, 0);
}

// OFFSET: 0x008F0350
// FUNCTION: fn_12249
void UISelectCartWnd::Paint() {
  const int titleHeight = this->DrawTitleBar(true, LookupMessage(MSI_CART_LIST), 0);
  this->DrawPanelBackground(titleHeight, 0, "");
  const char* cornerNames[3] = {"유저인터페이스\\sysboxs_ld.bmp", "유저인터페이스\\sysboxs_rd.bmp"};
  CBitmapRes* left = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(cornerNames[0])));
  this->DrawBitmap(0, this->geometry.height - left->image.height, left, false);
  CBitmapRes* right = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(cornerNames[1])));
  this->DrawBitmap(this->geometry.width - right->image.width, this->geometry.height - right->image.height, right, false);
}

// OFFSET: 0x008F0400
// FUNCTION: fn_12250
void UISkillDescribeWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  const auto& area = this->m_text->geometry;
  this->FillRegion(area.x + area.width, area.y, this->geometry.width - area.x - area.width - 3, area.height, RGB(red, green, blue));
  this->DrawRoundedOutline(0, 0, this->geometry.width, this->geometry.height, 0xC3C3C3);
  this->DrawRoundedOutline(2, 2, this->geometry.width - 4, this->geometry.height - 4, 0xFFFFFF);
}

// OFFSET: 0x008F04B0
// FUNCTION: fn_12251
void UISkillNameChangeWnd::Paint() {
  this->DrawBorder(0, 0, 0, 0);
  this->DrawTextAt(15, 6, this->m_name.c_str(), 0, 0, 12, 0, 0, 0);
}

// OFFSET: 0x00905320
// FUNCTION: fn_12381
int UISpellListWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_ADDITEM: {
    this->m_skills.push_back(argument1);
    ITEM_INFO item;
    this->m_items.push_back(item);
    this->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
    return 0;
  }
  case UM_SETCHOOSE:
    this->m_sourceSkillId = static_cast<short>(argument1);
    return 0;
  case UM_REFRESH:
    this->UpdateScroll();
    this->Invalidate();
    return 0;
  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN: {
    const int previous = this->m_scroll;
    if (message == UM_SCROLLVERTPAGEUP) {
      this->m_scroll = previous - this->m_rows + 1;
    } else if (message == UM_SCROLLVERTPAGEDOWN) {
      this->m_scroll = previous + this->m_rows - 1;
    } else {
      this->m_scroll = previous + static_cast<int>(argument1);
    }
    if (previous != this->m_scroll) {
      this->UpdateScroll();
      this->Invalidate();
    }
    return this->m_scroll - previous;
  }
  case UM_COMMAND: {
    this->RecordResponse(static_cast<int>(argument1), argument2, argument3, argument4);
    switch (argument1) {
    case ID_OK: {
      const int selected = this->m_selected;
      if (selected >= 0 && static_cast<unsigned>(selected) < this->m_skills.size()) {
        if (this->m_sourceSkillId == 0) {
          g_modeMgr.currentMode->SendMsg(MM_SELECT_SPELL, this->m_skills[selected], 0, 0, 0);
        } else {
          g_modeMgr.currentMode->SendMsg(MM_SKILL_SELECT_RESPONSE, this->m_skills[selected], this->m_sourceSkillId, 0, 0);
        }
        g_windowMgr.CloseWindow(WID_SPELLLISTWND);
      }
      break;
    }
    case ID_CANCEL:
      if (this->m_sourceSkillId == 0) {
        g_modeMgr.currentMode->SendMsg(MM_SELECT_SPELL, 0, 0, 0, 0);
      } else {
        g_modeMgr.currentMode->SendMsg(MM_SKILL_SELECT_RESPONSE, 0, this->m_sourceSkillId, 0, 0);
      }
      g_windowMgr.CloseWindow(WID_SPELLLISTWND);
      break;
    }
    return 0;
  }
  default:
    return 0;
  }
}

// OFFSET: 0x008CBA50
// FUNCTION: fn_11998
UISpellListWnd::~UISpellListWnd() {
  this->m_skills.clear();
}

// OFFSET: 0x008F04F0
// FUNCTION: fn_12252
void UISpellListWnd::Paint() {
  const int titleHeight = this->DrawTitleBar(true, LookupMessage(MSI_SPELL_LIST), 0);
  this->DrawPanelBackground(titleHeight, 0, "");
  this->DrawButtonBar(2, 0, 1);

  int row = 0;
  int index = 0;
  unsigned position = 0;
  CSkillInfo skill;
  for (; position < this->m_skills.size(); ++position) {
    char name[64];
    std::strcpy(name, CSkillInfo::DisplayName(static_cast<int>(this->m_skills[position])));
    if (index < this->m_scroll * this->m_columns) {
      ++index;
      continue;
    }

    const int y = row / this->m_columns * 32 + 34;
    if (this->m_selected == index) {
      unsigned red, green, blue;
      g_skinInfo.PaletteChannels(6, 2, red, green, blue);
      this->FillRegion(5, y - 3, this->geometry.width - 24, 30, RGB(red, green, blue));
    }

    skill.id = this->m_skills[position];
    char path[256];
    g_session.ItemBitmapPath(skill.IdName(), path);
    auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path)));
    this->DrawBitmap(8, y, bitmap, 1);
    this->DrawTextAt(40, y + 4, name, 0, 0, 12, 0, 0, 0);

    ++row;
    if (row == this->m_rows * this->m_columns) {
      break;
    }
    ++index;
  }
}

// OFFSET: 0x008F2460
// FUNCTION: fn_12255
void UITipOfTheDayWnd::Paint() {
  this->DrawTitleBar(true, LookupMessage(MSI_TIPOFTHEDAY), 0);

  if (this->geometry.height == 17) {
    return;
  }

  int rows = (this->geometry.height - 38) / 8 + ((this->geometry.height - 38) % 8 != 0);
  for (int i = 0; i < rows; ++i) {
    auto* left = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\itemwin_left.bmp")));
    this->DrawBitmap(0, i * 8 + 17, left, false);
  }

  rows = (this->geometry.height - 38) / 8 + ((this->geometry.height - 38) % 8 != 0);
  for (int i = 0; i < rows; ++i) {
    auto* right = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\itemwin_right.bmp")));
    this->DrawBitmap(this->geometry.width - right->image.width, i * 8 + 17, right, false);
  }

  rows = (this->geometry.width - 60) % 32;
  {
    unsigned blue;
    {
      unsigned red, green;
      g_skinInfo.PaletteChannels(2, 2, red, green, blue);
      this->FillRegion(20, 17, rows, this->geometry.height - 38, RGB(red, green, blue));
      this->FillRegion(20, (this->geometry.height - 38) / 32 * 32 + 17, this->geometry.width - 24, (this->geometry.height - 38) % 32, RGB(red, green, blue));
    }
    this->DrawButtonBar(2, 0, 1);

    const int columns = (this->geometry.width - 40) / 32;
    const int slots = (this->geometry.height - 38) / 32;
    for (int i = 0; i < slots; ++i) {
      this->DrawItemSlotFrame(40, i * 32 + 17);
    }

    unsigned red, green;
    g_skinInfo.PaletteChannels(2, 2, red, green, blue);
    this->FillRegion(72, 17, columns * 32 - 32, slots * 32, RGB(red, green, blue));
  }
}

// OFFSET: 0x008F2A80
// FUNCTION: fn_12257
void UIToolTipWnd::Paint() {
  this->DrawBorder(0, 0, 0, 0);
}

// OFFSET: 0x008F2A90
// FUNCTION: fn_12258
void UIWaitWnd::Paint() {
  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\win_msgbox.bmp")));
  this->DrawBitmap(0, 0, bitmap, false);
}

// OFFSET: 0x008F2AD0
// FUNCTION: fn_12259
void UIWhisperWnd::Paint() {
  char title[128];

  if (!this->m_code.empty()) {
    std::sprintf(title, "With  %s [%s]", this->m_name.c_str(), this->m_code.c_str());
  } else {
    std::sprintf(title, "With  %s", this->m_name.c_str());
  }

  this->DrawRoundedOutline(0, 0, this->geometry.width, this->geometry.height, 0xC0C0C0);
  this->FillRegion(1, this->geometry.height - 20, this->geometry.width - 2, 1, 0xC0C0C0);
  this->DrawTextAt(10, 3, title, 0, 0, 12, 0xFFFFFF, 0, 0);
}

// OFFSET: 0x008F2DE0
// FUNCTION: fn_12261
void UInCash_CallWnd::Paint() {
}

// OFFSET: 0x008F32D0
// FUNCTION: fn_12264
void UIItemIdentifyWnd::OnLBtnDblClk(int x, int y) {
  this->OnLBtnDown(x, y);
  this->SendMsg(nullptr, UM_COMMAND, ID_OK, 0, 0, 0);
}

// OFFSET: 0x008F0750
// FUNCTION: fn_12253
void UIStatusWnd::Paint() {
  this->DrawTitleBar(true, LookupMessage(MSI_STATUS), 0);
  if (this->geometry.height == this->m_titleHeight || this->geometry.state != 0) {
    return;
  }

  if (this->m_extended == 1) {
    this->DrawBitmap(0, this->m_titleHeight, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\statuswnd\\w_ex_statwin_bg.bmp"))), true);
  } else {
    this->DrawBitmap(0, this->m_titleHeight, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\statuswnd\\w_statwin_bg.bmp"))), true);
  }

  const int stats[6][2] = {
    {g_session.m_standardStats[0], g_session.strengthBonus},
    {g_session.m_standardStats[1], g_session.agilityBonus},
    {g_session.m_standardStats[2], g_session.vitalityBonus},
    {g_session.m_standardStats[3], g_session.intelligenceBonus},
    {g_session.m_standardStats[4], g_session.dexterityBonus},
    {g_session.m_standardStats[5], g_session.luckBonus},
  };
  constexpr int statCount = sizeof(stats) / sizeof(stats[0]);
  for (int i = 0; i < statCount; ++i) {
    const int y = i * 16 + 23;
    const int value = stats[i][0];
    this->DrawTextAt(36, y, FormatOwnedString("%d", value).c_str(), 0, 1, 14, 0, 0, 0);
    const int bonus = stats[i][1];
    if (bonus > 0) {
      if (value < 100) {
        this->DrawTextAt(49, y, FormatOwnedString("+%d", bonus).c_str(), 0, 1, 14, 0, 0, 0);
      } else {
        this->DrawTextAt(54, y + 2, FormatOwnedString("+%d", bonus).c_str(), 0, 1, 12, 0, 0, 0);
      }
    } else if (bonus < 0) {
      if (value < 100) {
        this->DrawTextAt(49, y, FormatOwnedString("%d", bonus).c_str(), 0, 1, 14, 0, 0, 0);
      } else {
        this->DrawTextAt(54, y + 2, FormatOwnedString("%d", bonus).c_str(), 0, 1, 12, 0, 0, 0);
      }
    }
  }

  const int required[6] = {g_session.m_statusPointCost[0], g_session.m_statusPointCost[1], g_session.m_statusPointCost[2],
                           g_session.m_statusPointCost[3], g_session.m_statusPointCost[4], g_session.m_statusPointCost[5]};
  const int* cost = required;
  for (int y = 23; y < 119; y += 16, ++cost) {
    this->DrawRightAlignedText(101, y, FormatOwnedString("%d", *cost).c_str(), 0, 1, 14, 0, 0);
  }

  this->DrawRightAlignedText(189, 22, FormatOwnedString("%d + %d", g_session.m_atk1, g_session.m_atk2).c_str(), 0, 1, 14, 0, 0);
  this->DrawRightAlignedText(189, 38, FormatOwnedString("%d + %d", g_session.m_matk2, g_session.m_matk1).c_str(), 0, 1, 14, 0, 0);
  this->DrawRightAlignedText(189, 54, FormatOwnedString("%d", g_session.m_hit).c_str(), 0, 1, 14, 0, 0);
  this->DrawRightAlignedText(189, 70, FormatOwnedString("%d", g_session.m_critical).c_str(), 0, 1, 14, 0, 0);
  this->DrawRightAlignedText(275, 22, FormatOwnedString("%d + %d", g_session.m_def1, g_session.m_def2).c_str(), 0, 1, 14, 0, 0);
  this->DrawRightAlignedText(275, 38, FormatOwnedString("%d + %d", g_session.m_mdef1, g_session.m_mdef2).c_str(), 0, 1, 14, 0, 0);
  this->DrawRightAlignedText(275, 54, FormatOwnedString("%d + %d", g_session.m_flee1, g_session.m_flee2).c_str(), 0, 1, 14, 0, 0);
  this->DrawRightAlignedText(275, 70, FormatOwnedString("%d", (2000 - g_session.m_aspd) / 10).c_str(), 0, 1, 14, 0, 0);
  this->DrawRightAlignedText(275, 86, FormatOwnedString("%d", g_session.m_statusPoint).c_str(), 0, 1, 14, 0, 0);
  if (g_guildInfo.guildName.size() != 0) {
    this->DrawRightAlignedText(275, 102, g_guildInfo.guildName.c_str(), 0, 0, 12, 0, 0);
  }

  if (this->m_extended != 1) {
    return;
  }

  const int* traitBonus = g_session.m_traitBonus;
  const std::int64_t* traitPoints = g_session.m_traitPoints;
  const int types[6] = {219, 220, 221, 222, 223, 224};
  const int bonuses[6] = {traitBonus[0], traitBonus[1], traitBonus[2], traitBonus[3], traitBonus[4], traitBonus[5]};
  const std::int64_t points[6] = {traitPoints[0], traitPoints[1], traitPoints[2], traitPoints[3], traitPoints[4], traitPoints[5]};
  const std::int64_t* point = points;
  int index = 0;
  for (int y = 144; y < 240; point += 1, ++index, y += 16) {
    const int value = g_session.GetTraitStat(types[index]);
    this->DrawTextAt(36, y, FormatOwnedString("%d", value).c_str(), 0, 1, 14, 0, 0, 0);
    this->DrawRightAlignedText(101, y, FormatOwnedString("%lld", *point).c_str(), 0, 1, 14, 0, 0);
    const int bonus = bonuses[index];
    if (bonus > 0) {
      if (value < 100) {
        this->DrawTextAt(49, y, FormatOwnedString("+%d", bonus).c_str(), 0, 1, 14, 0, 0, 0);
      } else {
        this->DrawTextAt(54, y + 2, FormatOwnedString("+%d", bonus).c_str(), 0, 1, 12, 0, 0, 0);
      }
    }
  }

  this->DrawRightAlignedText(189, 143, FormatOwnedString("%d", g_session.GetTraitStat(225)).c_str(), 0, 1, 14, 0, 0);
  this->DrawRightAlignedText(189, 159, FormatOwnedString("%d", g_session.GetTraitStat(226)).c_str(), 0, 1, 14, 0, 0);
  this->DrawRightAlignedText(189, 175, FormatOwnedString("%d", g_session.GetTraitStat(229)).c_str(), 0, 1, 14, 0, 0);
  this->DrawRightAlignedText(189, 191, FormatOwnedString("%d", g_session.GetTraitStat(230)).c_str(), 0, 1, 14, 0, 0);
  int value = g_session.GetTraitStat(227);
  if (value < 0) {
    value = 0;
  }
  this->DrawRightAlignedText(275, 143, FormatOwnedString("%d", value).c_str(), 0, 1, 14, 0, 0);
  value = g_session.GetTraitStat(228);
  if (value < 0) {
    value = 0;
  }
  this->DrawRightAlignedText(275, 159, FormatOwnedString("%d", value).c_str(), 0, 1, 14, 0, 0);
  this->DrawRightAlignedText(275, 207, FormatOwnedString("%d", g_session.GetTraitStat(231)).c_str(), 0, 1, 14, 0, 0);
}

// OFFSET: 0x008F3300
// FUNCTION: fn_12265
void UIStatusWnd::OnLBtnDblClk(int, int y) {
  if (y < 17) {
    this->SendMsg(this, UM_COMMAND, ID_MINI, 0, 0, 0);
  }
}

// OFFSET: 0x008F3330
// FUNCTION: fn_12266
void UIWhisperWnd::OnLBtnDblClk(int, int y) {
  if (y >= 17 || this->m_code.size() == 0) {
    return;
  }

  HGLOBAL memory = GlobalAlloc(GHND, this->m_code.size() + 1);
  void* data = GlobalLock(memory);
  std::memcpy(data, this->m_code.c_str(), this->m_code.size());
  GlobalUnWire(memory);

  if (OpenClipboard(hWnd)) {
    EmptyClipboard();
    SetClipboardData(CF_TEXT, memory);
    CloseClipboard();
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("C-Code copied to clipboard"), 0x64FFFF, 0, 0, 0);
  }
}

// OFFSET: 0x008F3630
// FUNCTION: fn_12268
void UIBookWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    this->UIFrameWnd::OnLBtnDown(x, y);
  }
}

// OFFSET: 0x008F3650
// FUNCTION: fn_12269
void UICombinedCardItemCollection_ComparisonWnd::OnLBtnDown(int, int) {
}

// OFFSET: 0x008F38D0
// FUNCTION: fn_12272
void UIItemCollection_ComparisonWnd::OnLBtnDown(int, int) {
}

// OFFSET: 0x008F38E0
// FUNCTION: fn_12273
void UIItemIdentifyWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    this->UIFrameWnd::OnLBtnDown(x, y);
    return;
  }

  if (g_replayAnimationScaling != 0) {
    return;
  }

  const int previous = this->m_selected;
  const int selected = this->ItemAt(x, y);

  this->m_selected = selected;
  if (previous != selected) {
    this->Invalidate();
  }
}

// OFFSET: 0x008F39B0
// FUNCTION: fn_12274
void UIMinimapZoomWnd::OnLBtnDown(int, int) {
}

// OFFSET: 0x008F39C0
// FUNCTION: fn_12275
void UIPartySettingWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    this->UIFrameWnd::OnLBtnDown(x, y);
  }
}

// OFFSET: 0x008F39E0
// FUNCTION: fn_12276
void UIPetTamingDeceiveWnd::OnLBtnDown(int, int) {
  if (g_replayAnimationScaling != 0 || this->m_started != 0) {
    return;
  }

  this->m_state = 1;
  this->m_frame = 7;
  this->m_started = 1;
  g_modeMgr.GetGameMode()->SendMsg(MM_PETDECEIVE_SHOOT, this->m_target, 0, 0, 0);
}

// OFFSET: 0x008EFB40
// FUNCTION: fn_12243
void UIPetTamingDeceiveWnd::Paint() {
  const auto* action = static_cast<CActRes*>(ResourceMgr::Instance().Load(g_slotMachineAct));
  const auto* sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(g_slotMachineSpr));
  const int frame = this->m_tick / this->m_delay;
  const ActionFrame& current = action->Frame(this->m_state, frame);
  const std::uint32_t* palette = sprite->palette;
  SpriteAtlasRecord record{};

  for (int index = 0; index < current.cellCount; ++index) {
    const SpriteFrameCell& cell = current.Cell(index);
    if (cell.image == -1) {
      continue;
    }

    const SpriteRleImage* image = sprite->images[0][cell.image];
    CTexture* texture = g_renderer->atlas.Find(image, palette, record);
    if (!texture) {
      texture = g_renderer->atlas.Insert(image, palette, record);
    }
    this->geometry.surface->DrawSurface(
      this->geometry.width / 2 + cell.x, this->geometry.height / 2 + cell.y, texture, static_cast<int>(record.u0 * 256.0f),
      static_cast<int>(record.v0 * 256.0f), image->width, image->height, cell.mirrored, image->doubleWidth + 1, image->doubleHeight + 1, 0
    );
  }

  if (this->m_frame != frame || this->m_delay > this->m_maxDelay) {
    ++this->m_tick;
  }
  if (frame >= action->FrameCount(this->m_state)) {
    this->m_tick = 0;
    if (this->m_frame != -1) {
      ++this->m_delay;
    }
  }
}

// OFFSET: 0x008F3A40
// FUNCTION: fn_12277
void UISelectCartWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    this->UIFrameWnd::OnLBtnDown(x, y);
  }
}

// OFFSET: 0x008D9E30
// FUNCTION: fn_52061
void UISelectCartWnd::CartPosition(int index, int type, int* x, int* y) {
  *x = (index % 5) * 70;
  *y = (index / 5) * 82 + 28;
  switch (type) {
  case CART_TYPE_HANDCART:
  case CART_TYPE_HANDCART_1:
    *y -= 13;
    break;
  case CART_TYPE_HANDCART_3:
    *x += 18;
    *y -= 10;
    break;
  case CART_TYPE_HANDCART_4:
    *x += 15;
    *y -= 5;
    break;
  case CART_TYPE_HANDCART_5:
  case CART_TYPE_HANDCART_6:
  case CART_TYPE_HANDCART_7:
  case CART_TYPE_HANDCART_8:
    *x += 13;
    break;
  case CART_TYPE_GIFT_BOX:
    *y = (index / 5) * 82 + 15;
    break;
  case CART_TYPE_PORING_CARGO:
    *x += 16;
    *y -= 13;
    break;
  case CART_TYPE_PORING:
    *y = (index / 5) * 82 + 5;
    break;
  case CART_TYPE_MAGIC:
    *x += 4;
    *y -= 10;
    break;
  }
}

// OFFSET: 0x008F6810
// FUNCTION: fn_52063
void UISelectCartWnd::ResizeForCount(int count) {
  if (count != 0) {
    this->Resize(this->geometry.width, ((count - 1) / 5 + 1) * 98);
  }
}

// OFFSET: 0x008D9CE0
// FUNCTION: fn_52065
const char* UIEquipWnd::CartTooltip() {
  return g_session.cartType > 0 ? LookupMessage(MSI_OPENCARTWINDOW) : "";
}

// OFFSET: 0x008D9FD0
// FUNCTION: fn_52068
bool UIEquipWnd::IsCartHidden() const {
  return g_session.cartType <= 0;
}

// OFFSET: 0x008DA360
// FUNCTION: fn_52072
void UIItemCollectionWnd::HideCloseButton() {
  this->m_closeButton->Enable(0);
}

// OFFSET: 0x008D3A50
// FUNCTION: fn_52074
void UICombinedCardItemCollection_ComparisonWnd::MoveBesideItem() {
  UIWindow* window = g_windowMgr.LookupWindow(WID_COMBINEDCARDITEMCOLLECTIONWND);
  if (window) {
    this->UIFrameWnd::Move(window->geometry.x - window->geometry.width, window->geometry.y);
  }
}

// OFFSET: 0x008D3A80
// FUNCTION: fn_52076
void UIItemCollection_ComparisonWnd::MoveBesideItem() {
  UIWindow* window = g_windowMgr.LookupWindow(WID_ITEMCOLLECTIONWND);
  if (window) {
    UIFrameWnd::Move(window->geometry.x - window->geometry.width, window->geometry.y);
  }
}

// OFFSET: 0x008CE2C0
// FUNCTION: fn_12069
void UISelectCartWnd::AddCart(int index, int type) {
  const std::string name = CartTypeName(type);
  int x = (index % 5) * 70;
  int y = (index / 5) * 82 + 28;
  switch (type) {
  case CART_TYPE_HANDCART:
  case CART_TYPE_HANDCART_1:
  case CART_TYPE_GIFT_BOX:
    y -= 13;
    break;
  case CART_TYPE_HANDCART_3:
    x += 18;
    y -= 10;
    break;
  case CART_TYPE_HANDCART_4:
    x += 15;
    y -= 5;
    break;
  case CART_TYPE_HANDCART_5:
  case CART_TYPE_HANDCART_6:
  case CART_TYPE_HANDCART_7:
  case CART_TYPE_HANDCART_8:
    x += 13;
    break;
  case CART_TYPE_PORING_CARGO:
    x += 16;
    y -= 13;
    break;
  case CART_TYPE_PORING:
    y -= 23;
    break;
  case CART_TYPE_MAGIC:
    x += 4;
    y -= 10;
    break;
  }
  UISpriteButton* button = new UISpriteButton();
  button->SetSprite((std::string("이팩트\\") + name + std::string(".spr")).c_str());
  button->SetActName((std::string("이팩트\\") + name + std::string(".act")).c_str());
  button->SetSize(100, 100);
  button->Move(x, y);
  button->animationIndex = 0;
  button->frameIndex = 0;
  button->SetId(type + 9000);
  this->AddChild(button);
}

// OFFSET: 0x008CE770
// FUNCTION: fn_52373
void UISelectCartWnd::CollectCartTypes(int level) {
  this->cartTypes.clear();
  const int levels[] = {0, 40, 65, 80, 90, 100, 110, 120, 130};
  constexpr int levelCount = sizeof(levels) / sizeof(levels[0]);
  for (int i = 0; i < levelCount; ++i) {
    if (level <= levels[i]) {
      break;
    }
    this->cartTypes.push_back(i + CART_TYPE_HANDCART);
  }
  if (level > 100) {
    this->cartTypes.push_back(CART_TYPE_MAGIC);
  }
}

// OFFSET: 0x008CE860
// FUNCTION: fn_49239
void UISelectCartWnd::RefreshCartTypes() {
  this->CollectCartTypes(g_session.m_level);

  int index = 0;
  for (std::vector<int>::iterator cart = this->cartTypes.begin(); cart != this->cartTypes.end(); ++cart, ++index) {
    this->AddCart(index, *cart);
  }

  const int count = static_cast<int>(this->cartTypes.size());
  this->ResizeForCount(count);
}

// OFFSET: 0x008CE990
// FUNCTION: fn_49240
void UISelectCartWnd::SetCartTypes(const char* types, int count, int identity) {
  this->DeleteChildren();
  this->AddCloseButton("", 0);
  this->cartTypes.clear();
  this->identity = identity;
  for (int i = 0; i < count; ++i) {
    const int type = types[i];
    this->cartTypes.push_back(type);
  }
  int index = 0;
  for (std::vector<int>::iterator cart = this->cartTypes.begin(); cart != this->cartTypes.end(); ++cart, ++index) {
    this->AddCart(index, *cart);
  }
  this->ResizeForCount(count);
}

// OFFSET: 0x008F3860
// FUNCTION: fn_12271
void UIItemCollectionWnd::OnLBtnDown(int x, int y) {
  if (x <= 60 || y >= 17) {
    return;
  }

  this->UIFrameWnd::OnLBtnDown(x, y);
  if (this->m_kind == WID_ITEMCOLLECTIONWND) {
    UIWindow* comparison = g_windowMgr.itemCollectionComparisonWnd;
    if (!comparison) {
      return;
    }
    const int targetAlpha = this->geometry.targetAlpha;
    const int alphaStart = this->geometry.alphaStart;
    comparison->geometry.targetAlpha = targetAlpha;
    comparison->geometry.alphaStart = alphaStart;
  }

  if (this->m_kind == WID_COMBINEDCARDITEMCOLLECTIONWND) {
    UIWindow* comparison = g_windowMgr.combinedCardItemCollectionComparisonWnd;
    if (comparison) {
      const int targetAlpha = this->geometry.targetAlpha;
      const int alphaStart = this->geometry.alphaStart;
      comparison->geometry.targetAlpha = targetAlpha;
      comparison->geometry.alphaStart = alphaStart;
    }
  }
}

// OFFSET: 0x008F3A60
// FUNCTION: fn_12278
void UIStatusWnd::OnLBtnDown(int x, int y) {
  if (y < this->m_titleHeight) {
    this->UIFrameWnd::OnLBtnDown(x, y);
  }
}

// OFFSET: 0x008F3BA0
// FUNCTION: fn_12281
void UICombinedCardItemCollection_ComparisonWnd::OnLBtnUp(int, int) {
}

// OFFSET: 0x008F3B70
// FUNCTION: fn_12280
void UICombinedCardItemCollectionWnd::OnLBtnUp(int x, int y) {
  this->UIFrameWnd::OnLBtnUp(x, y);
  if (UIWindow* comparison = g_windowMgr.combinedCardItemCollectionComparisonWnd) {
    const int targetAlpha = this->geometry.targetAlpha;
    const int alphaStart = this->geometry.alphaStart;
    comparison->geometry.targetAlpha = targetAlpha;
    comparison->geometry.alphaStart = alphaStart;
  }
}

// OFFSET: 0x008D7F90
// FUNCTION: fn_45762
inline int UIEquipWnd::DamageSkinSlotAt(int x, int y) const {
  for (int index = 0; index < 4; ++index) {
    const int left = 6 + index * 68;
    if (left <= x && x <= left + 64 && y >= 58 && y <= 150) {
      return this->m_firstSlot + index;
    }
  }
  return -1;
}

// OFFSET: 0x008F3BB0
// FUNCTION: fn_12282
void UIEquipWnd::OnLBtnUp(int x, int y) {
  this->UIFrameWnd::OnLBtnUp(x, y);

  if (this->m_page != EQUIPMENT_PAGE_DAMAGE_SKIN) {
    return;
  }

  const int slot = this->DamageSkinSlotAt(x, y);
  if (slot >= 0 && this->m_selectedSlot != slot) {
    this->m_selectedSlot = slot;
  }
}

// OFFSET: 0x008F3C20
// FUNCTION: fn_12283
void UIItemCollectionWnd::OnLBtnUp(int x, int y) {
  this->UIFrameWnd::OnLBtnUp(x, y);
  if (UIWindow* comparison = g_windowMgr.itemCollectionComparisonWnd) {
    const int targetAlpha = this->geometry.targetAlpha;
    const int alphaStart = this->geometry.alphaStart;
    comparison->geometry.targetAlpha = targetAlpha;
    comparison->geometry.alphaStart = alphaStart;
  }
}

// OFFSET: 0x008F3C50
// FUNCTION: fn_12284
void UIItemCollection_ComparisonWnd::OnLBtnUp(int, int) {
}

// OFFSET: 0x008F3C60
// FUNCTION: fn_12285
void UIMenuWnd::OnLBtnUp(int x, int y) {
  this->m_selected = this->ItemAt(x, y);
  if (this->m_selected == -1 || this->IsSeparator(this->m_selected)) {
    return;
  }

  const int separators = this->CountSeparators(this->m_selected);
  const int choice = (this->m_selected - separators) / 2;
  UIWindow* target = this->m_menuId == WID_MINIPARTYWND ? g_windowMgr.FindSnapExcludedWindow(static_cast<int>(this->m_targetWindowId))
                                                      : g_windowMgr.LookupWindow(static_cast<WindowId>(this->m_menuId));
  if (target) {
    target->SendMsg(nullptr, UM_MENU_SELECTED, choice, 0, 0, 0);
  } else if (this->m_menuId == 10041) {
    g_modeMgr.currentMode->SendMsg(MM_MENUSELECTED, choice, 0, 0, 0);
  }
  g_windowMgr.CloseWindow(WID_MENUWND);
}

// OFFSET: 0x008F4520
// FUNCTION: fn_12288
void UIItemCollectionWnd::OnMouseHover(int x, int y) {
  int slotX;
  int slotY;
  const int index = this->CardSlotAt(x, y, &slotX, &slotY);
  if (index == -1 || this->m_compare != 1) {
    return;
  }

  ITEM_INFO card;
  int cardId;
  std::memcpy(&cardId, &this->m_item.cards[index], sizeof(cardId));
  card.identified = 1;
  card.itemType = TYPE_CARD;
  card.refiningLevel = 0;
  card.SetItemId(cardId);

  CMode* tooltip = g_modeMgr.currentMode;
  std::uint32_t color = 0xFFFFFFFF;
  if (index >= this->m_item.SlotCount()) {
    color = this->m_item.CardColor();
  }

  tooltip->ShowTooltip(card.DisplayName(0).c_str(), slotX, slotY, color, 0, 1);
}

// OFFSET: 0x008F46C0
// FUNCTION: fn_12290
void UIStatusWnd::OnMouseHover(int x, int y) {
  if (this->geometry.state != 0) {
    return;
  }

  struct Point {
    int x;
    int y;
  };
  const Point stats[16] = {
    {6, 25},   {6, 41},   {6, 57},   {6, 73},    {6, 89},   {6, 105},  {108, 24}, {108, 40},
    {108, 56}, {108, 72}, {108, 88}, {108, 104}, {194, 24}, {194, 40}, {194, 56}, {194, 72},
  };
  const char* statTexts[16] = {
    LookupMessage(MSI_DESC_STR2), LookupMessage(MSI_DESC_AGI2),  LookupMessage(MSI_DESC_VIT2),   LookupMessage(MSI_DESC_INT2),
    LookupMessage(MSI_DESC_DEX2), LookupMessage(MSI_DESC_LUK2),  LookupMessage(MSI_DESC_ATK2),   LookupMessage(MSI_DESC_MATK2),
    LookupMessage(MSI_DESC_HIT2), LookupMessage(MSI_DESC_CRI2),  LookupMessage(MSI_DESC_POINT2), LookupMessage(MSI_DESC_GUILD2),
    LookupMessage(MSI_DESC_DEF2), LookupMessage(MSI_DESC_MDEF2), LookupMessage(MSI_DESC_FLEE2),  LookupMessage(MSI_DESC_ASPD2),
  };

  constexpr int statCount = sizeof(stats) / sizeof(stats[0]);
  for (int index = 0; index < statCount; ++index) {
    const Point& point = stats[index];
    if (point.x <= x && x <= point.x + 80 && point.y <= y && y <= point.y + 12) {
      int tipX = point.x - this->m_offsetX;
      int tipY = this->m_titleHeight - this->m_offsetY - 19 + point.y;
      this->ToScreen(tipX, tipY);
      g_modeMgr.currentMode->ShowTooltip(statTexts[index], tipX, tipY, -1, true, true);
      break;
    }
  }

  if (this->m_extended != 1) {
    return;
  }

  const Point traits[13] = {
    {6, 146}, {6, 162}, {6, 178}, {6, 194}, {6, 210}, {6, 226}, {108, 145}, {108, 161}, {108, 177}, {108, 193}, {108, 209}, {194, 145}, {194, 161},
  };
  const char* traitTexts[13] = {
    LookupMessage(MSI_DESC_POW),
    LookupMessage(MSI_DESC_STA),
    LookupMessage(MSI_DESC_WIS),
    LookupMessage(MSI_DESC_SPL),
    LookupMessage(MSI_DESC_CON),
    LookupMessage(MSI_DESC_CRT),
    LookupMessage(MSI_DESC_ADV_STATUS_POWER_ATK),
    LookupMessage(MSI_DESC_ADV_STATUS_SPELL_MATK),
    LookupMessage(MSI_DESC_ADV_STATUS_CREATIVE_HEALPULS),
    LookupMessage(MSI_DESC_ADV_STATUS_CREATIVE_CRIDAMAGE_RATE),
    LookupMessage(MSI_DESC_ADV_POINT),
    LookupMessage(MSI_DESC_ADV_STATUS_STAMINA_RESIST),
    LookupMessage(MSI_DESC_ADV_STATUS_WISDOM_MRESIST),
  };

  constexpr int traitCount = sizeof(traits) / sizeof(traits[0]);
  for (int index = 0; index < traitCount; ++index) {
    const Point& point = traits[index];
    if (point.x <= x && x <= point.x + 80 && point.y <= y && y <= point.y + 12) {
      int tipX = point.x - 16;
      int tipY = point.y - 13;
      this->ToScreen(tipX, tipY);
      g_modeMgr.currentMode->ShowTooltip(traitTexts[index], tipX, tipY, -1, true, true);
      return;
    }
  }
}

// OFFSET: 0x008F4A80
// FUNCTION: fn_12291
void UIEquipWnd::OnMouseMove(int x, int y) {
  this->UIFrameWnd::OnMouseMove(x, y);
  this->OnMouseHover(x, y);
}

// OFFSET: 0x008F4AB0
// FUNCTION: fn_12292
void UIMenuWnd::OnMouseMove(int x, int y) {
  this->OnMouseHover(x, y);
}

// OFFSET: 0x008F4680
// FUNCTION: fn_12289
void UIMenuWnd::OnMouseHover(int x, int y) {
  const int previous = this->m_selected;
  this->m_selected = this->ItemAt(x, y);
  if (previous != this->m_selected) {
    this->Invalidate();
  }
}

// OFFSET: 0x008D99D0
// FUNCTION: fn_12134
int UIMenuWnd::ItemAt(int x, int y) {
  if (x < 0 || x >= this->geometry.width || y < 0 || y >= this->geometry.height) {
    return -1;
  }

  int index = y / (this->m_itemHeight / 2);
  if (index < 0) {
    index = 0;
  }
  if (static_cast<unsigned>(index) > this->m_items.size() - 1) {
    index = static_cast<int>(this->m_items.size()) - 1;
  }
  return index;
}

// OFFSET: 0x008DA300
// FUNCTION: fn_45674
int UIMenuWnd::IsSeparator(int index) {
  if (this->m_items[index] == g_menuSeparator) {
    return 1;
  }
  return 0;
}

// OFFSET: 0x008D9A40
// FUNCTION: fn_49646
int UIMenuWnd::CountSeparators(int index) {
  const int count = static_cast<int>(this->m_items.size());
  if (count == 0) {
    return 0;
  }
  if (index >= count) {
    index = count - 1;
  }
  int separators = 0;
  for (int i = 0; i < index; ++i) {
    if (this->m_items[i] == g_menuSeparator) {
      ++separators;
    }
  }
  return separators;
}

// OFFSET: 0x008D9AF0
// FUNCTION: fn_51062
const char* UIEquipWnd::OptionOffTooltip() {
  const char* tooltip = nullptr;
  if (HasFalcon(g_session.m_jobFlags)) {
    tooltip = LookupMessage(MSI_BIRDOFF);
  } else if (IsRidingPeco(g_session.m_jobFlags)) {
    switch (g_session.GetDisplayJob()) {
    case JT_ROYAL_CHICKEN:
    case JT_ROYAL_CHICKEN_H:
    case JT_ROYAL_CHICKEN_B:
    case JT_IMPERIAL_GUARD_CHICKEN:
      tooltip = LookupMessage(MSI_ROYAL_CHIKENOFF);
      break;
    default:
      tooltip = LookupMessage(MSI_CHIKENOFF);
      break;
    }
  } else if (IsRidingMadogear(g_session.m_jobFlags)) {
    tooltip = LookupMessage(MSI_MADOOFF);
  } else if (
    IsRidingGreenDragon(g_session.m_jobFlags) || IsRidingBrownDragon(g_session.m_jobFlags) || IsRidingGrayDragon(g_session.m_jobFlags) ||
    IsRidingBlueDragon(g_session.m_jobFlags) || IsRidingRedDragon(g_session.m_jobFlags)
  ) {
    tooltip = LookupMessage(MSI_DRAGONOFF);
  }
  if (g_session.cartType > 0) {
    if (tooltip) {
      tooltip = LookupMessage(MSI_TOOLTIP_OF_OPTIONOFF_BTN);
    } else {
      tooltip = LookupMessage(MSI_CARTOFF);
    }
  }
  return tooltip;
}

// OFFSET: 0x008D9D00
// FUNCTION: fn_12136
ITEM_INFO UIItemParamChangeDisplayWnd::FindEquippedItem(int location) {
  if (location == -1) {
    return ITEM_INFO(0);
  }

  for (int index = 0; index < 8; ++index) {
    ITEM_INFO item = g_session.GetEquippedItemAt(index);
    if (item.itemIndex > 0 && item.quantity == 1 && (item.location & location) != 0) {
      return item;
    }
  }
  return ITEM_INFO(0);
}

// OFFSET: 0x008CEA60
// FUNCTION: fn_12070
void UIMenuWnd::AddItem(const char* text, const unsigned long& color) {
  this->m_items.push_back(text);
  this->m_colors.push_back(color);
}

// OFFSET: 0x008FEF80
// FUNCTION: fn_12356
int UIMenuWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_ADDBOUNDARY: {
    const unsigned long color = 0;
    this->AddItem(g_menuSeparator, color);
    this->Invalidate();
    return 0;
  }
  case UM_ADDITEM: {
    unsigned long color = static_cast<unsigned long>(b);
    this->AddItem(reinterpret_cast<const char*>(a), color);
    color = static_cast<unsigned long>(b);
    this->AddItem(reinterpret_cast<const char*>(a), color);
    this->Invalidate();
    return 0;
  }
  case UM_SET_CALLER_WID:
    this->m_menuId = static_cast<int>(a);
    this->m_targetWindowId = static_cast<std::uint32_t>(b);
    return 0;
  case UM_ADJUSTSIZE: {
    int width = 20;
    const int count = static_cast<int>(this->m_items.end() - this->m_items.begin());
    for (int index = 0; index < count; ++index) {
      width = std::max(width, this->TextWidth(this->m_items[index].c_str(), 0, 0, 12, 0, 0));
    }
    this->Resize(width + 6, this->m_itemHeight * count / 2);
    this->Invalidate();
    return 0;
  }
  case UM_CLEAR_ITEM:
    this->m_items.clear();
    this->m_colors.clear();
    return 0;
  default:
    return UIWindow::SendMsg(sender, message, a, b, c, d);
  }
}

// OFFSET: 0x008CEEA0
// FUNCTION: fn_52469
void UIStatusWnd::SetState(std::uint32_t state) {
  this->geometry.state = state;
  this->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
  this->Invalidate();
}

// OFFSET: 0x008CEED0
// FUNCTION: fn_12073
void UITipboxWnd::ShowTip(int id) {
  g_itemTagOwner->SelectTip(id);
  this->SendMsg(this, UM_COMMAND, ID_REFRESH_TIP, 0, 0, 0);
  g_windowMgr.Promote(this);
}

// OFFSET: 0x008F5AF0
// FUNCTION: fn_12313
void UITipboxWnd::UpdatePageText() {
  this->m_pageText->SetText(IntToString((g_itemTagOwner->paragraphIndex < 0 ? 0 : g_itemTagOwner->paragraphIndex) + 1, 0).c_str(), 0);
  this->m_pageText->SetFont(0, 12, 1, 0);

  const std::string separator = "/";
  this->m_pageTotalText->SetText((separator + IntToString(static_cast<int>(g_itemTagOwner->m_currentEntry.paragraphs.size()), 0)).c_str(), 0);

  const int pageWidth = this->ColoredTextWidth(
    IntToString((g_itemTagOwner->paragraphIndex < 0 ? 0 : g_itemTagOwner->paragraphIndex) + 1, 0).c_str(),
    std::strlen(IntToString((g_itemTagOwner->paragraphIndex < 0 ? 0 : g_itemTagOwner->paragraphIndex) + 1, 0).c_str()), 0, 12, 1
  );
  const int totalWidth = this->ColoredTextWidth(
    (separator + IntToString(static_cast<int>(g_itemTagOwner->m_currentEntry.paragraphs.size()), 0)).c_str(),
    std::strlen((separator + IntToString(static_cast<int>(g_itemTagOwner->m_currentEntry.paragraphs.size()), 0)).c_str()), 0, 12, 0
  );

  this->m_pageText->Move((36 - totalWidth - pageWidth) / 2 + 426, 320);
  this->m_pageTotalText->Move(pageWidth + 426 + (36 - totalWidth - pageWidth) / 2, 320);
}

// OFFSET: 0x008D0230
// FUNCTION: fn_12083
void UIExchangeWnd::DragAndDrop(int x, int y, std::intptr_t value) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (this->isLocalTrader != 0) {
    mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
    return;
  }

  const ModeDragState* drag = reinterpret_cast<const ModeDragState*>(value);
  if (drag->source == DRAG_ITEM_INVENTORY) {
    if (drag->quantity == 1) {
      this->SendMsg(nullptr, UM_DROP, 0, 0, 0, 0);
      return;
    }

    g_windowMgr.ShowWindowById(WID_ITEMDROPCNTWND, 1);
    g_windowMgr.itemDropCntWnd->SendMsg(nullptr, UM_SETSTATE, ITEM_DROP_COUNT_EXCHANGE, 0, 0, 0);
    return;
  }

  mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
}

// OFFSET: 0x008D0010
// FUNCTION: fn_12082
void UIEquipWnd::DragAndDrop(int x, int y, std::intptr_t value) {
  if (this->m_viewOther != 0) {
    return;
  }

  if (g_windowMgr.LookupWindow(WID_EXCHANGEUI)) {
    UIWindow::DragAndDrop(x, y, value);
    return;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  ITEM_INFO item(0);
  bool fromStorage = false;
  const ModeDragState* drag = reinterpret_cast<const ModeDragState*>(value);
  switch (drag->source) {
  case DRAG_ITEM_INVENTORY:
    item = g_session.LookupClientItemByIdentity(drag->id);
    break;
  case DRAG_SWAP_EQUIP:
    fromStorage = true;
    item = g_session.GetSwapCostumeItem(drag->slot);
    break;
  case DRAG_SWAP_EQUIP_COSTUME:
    fromStorage = true;
    item = g_session.GetSwapEquippedItem(drag->slot);
    break;
  }

  if (item.itemIndex > 0) {
    switch (item.itemType) {
    case TYPE_ARROW:
    case TYPE_AMMO:
    case TYPE_THROWWEAPON:
    case TYPE_CANNONBALL:
      mode->SendMsg(MM_WEAR_EQUIP_ARROW, drag->id, item.location, 0, 0);
      break;
    default:
      if (fromStorage == true) {
        mode->SendMsg(MM_SWAP_EQUIPMENT_BY_INDEX, reinterpret_cast<int>(&item), 0, 0, 0);
      } else if (item.identified && item.location != 0 && item.wearLocation == 0) {
        mode->SendMsg(MM_WEAR_EQUIP, drag->id, item.location, 0, 0);
      }
      break;
    }
  }

  g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
}

// OFFSET: 0x008D02D0
// FUNCTION: fn_12084
void UInCashWnd::DragAndDrop(int x, int y, std::intptr_t value) {
  if (g_windowMgr.LookupWindow(WID_EXCHANGEUI)) {
    UIWindow::DragAndDrop(x, y, value);
    return;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  const ModeDragState* drag = reinterpret_cast<const ModeDragState*>(value);
  switch (drag->source) {
  default:
    mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
    return;
  case DRAG_ITEM_STORAGE:
    if (x > 444) {
      g_windowMgr.ShowWindowById(WID_ITEMDROPCNTWND, 1);
      g_windowMgr.itemDropCntWnd->SendMsg(nullptr, UM_SETSTATE, ITEM_DROP_COUNT_CASH_PURCHASE, 0, 0, 0);
      return;
    }
    break;
  case DRAG_ITEM_PURCHASE_CART:
    if (x < 445) {
      const int quantity = g_session.GetPurchaseItemNumByItemId(drag->name.c_str());
      if (quantity <= 1) {
        this->SendMsg(nullptr, UM_DROP, 0, 0, 0, 0);
        return;
      }

      g_windowMgr.ShowWindowById(WID_ITEMDROPCNTWND, 1);
      g_windowMgr.itemDropCntWnd->SendMsg(nullptr, UM_SETSTATE, ITEM_DROP_COUNT_CASH_SHOP, quantity, 0, 0);
      return;
    }
    break;
  }

  mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
}

// OFFSET: 0x008D9F00
// FUNCTION: fn_12137
bool UISkillDescribeWnd::GetCustomTransBoxInfo(void*) {
  return true;
}

// OFFSET: 0x008D9F10
// FUNCTION: fn_12138
bool UIWhisperWnd::GetCustomTransBoxInfo(void*) {
  return true;
}

// OFFSET: 0x008DA220
// FUNCTION: fn_12141
void UIExchangeWnd::LayoutButtons() {
  const int x[3] = {3, 260, 510};
  int y[3];
  y[0] = this->isLocalTrader * 120;
  y[1] = this->isLocalTrader != 0 && this->localConfirmed != 0 && this->localAccepted == 0 ? 0 : 120;
  y[2] = 0;

  constexpr int buttonCount = sizeof(this->m_buttons) / sizeof(this->m_buttons[0]);
  for (int index = 0; index < buttonCount; ++index) {
    this->m_buttons[index]->Move(x[index], this->geometry.height - 23 + y[index]);
  }
  this->Invalidate();
}

// OFFSET: 0x008DA2E0
// FUNCTION: fn_12142
void UIEquipWnd::NotifyEquipmentChanged() {
  if (this->swapWindow) {
    this->swapWindow->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x008DA410
// FUNCTION: fn_52470
bool UITipboxWnd::IsSearchResultsVisible() const {
  return this->searchResults->geometry.visible == 1;
}

// OFFSET: 0x008DA420
// FUNCTION: fn_12143
bool UIMinimapZoomWnd::IsTransmitMouseInput() {
  return true;
}

// OFFSET: 0x008DA430
// FUNCTION: fn_12144
bool UIEquipWnd::NeedsFrameRefresh() {
  return true;
}

// OFFSET: 0x008DA440
// FUNCTION: fn_12145
bool UIStatusWnd::NeedsFrameRefresh() {
  return true;
}

// OFFSET: 0x008DA460
// FUNCTION: fn_12147
void UINpcTextEditDialogWnd::InsertItemTag(const ITEM_INFO& item) {
  if (!this->m_tagCtrl) {
    this->m_tagCtrl = new UIItemTagOnMegaPhone;
  }

  if (!this->m_tagCtrl) {
    return;
  }

  if (!this->m_tagCtrl->CanInsertTag(item.DisplayName(0), this->edit->geometry.width)) {
    return;
  }

  {
    UIItemTagOnMegaPhone* tagCtrl = this->m_tagCtrl;
    std::string text = this->edit->Text();
    tagCtrl->taggedText = text;
  }
  this->edit->SetText(this->m_tagCtrl->AppendTag(item.DisplayName(0)).c_str());
  this->edit->MoveCursorToEnd();
  this->m_tagCtrl->AddItemTag(item, 0x12B8A4);
}

// OFFSET: 0x008DACF0
// FUNCTION: fn_12149
void UINpcTextEditDialogWnd::InsertSkillTag(int tagId) {
  if (!this->m_tagCtrl) {
    this->m_tagCtrl = new UIItemTagOnMegaPhone;
    if (!this->m_tagCtrl) {
      return;
    }
  }

  if (this->m_tagCtrl->tags.size() >= 3 || this->edit->Length() + this->edit->tagTextLength > this->edit->maximum) {
    return;
  }

  std::string tag = this->m_tagCtrl->AddSkillTag(tagId, 0xD630A9);
  {
    auto* const tagCtrl = this->m_tagCtrl;
    std::string text = this->edit->Text();
    tagCtrl->taggedText = text;
  }
  this->edit->SetText((this->edit->Text() + tag).c_str());
  this->edit->MoveCursorToEnd();
}

// OFFSET: 0x008DAF40
// FUNCTION: fn_12150
void UICombinedCardItemCollectionWnd::Move(int x, int y) {
  UIFrameWnd::Move(x, y);
  if (UIWindow* comparison = g_windowMgr.combinedCardItemCollectionComparisonWnd) {
    if (UIWindow* window = g_windowMgr.LookupWindow(WID_COMBINEDCARDITEMCOLLECTIONWND)) {
      static_cast<UIFrameWnd*>(comparison)->UIFrameWnd::Move(window->geometry.x - window->geometry.width, window->geometry.y);
    }
  }
}

// OFFSET: 0x008DAF80
// FUNCTION: fn_12151
void UIEquipWnd::Move(int x, int y) {
  UIFrameWnd::Move(x, y);
}

// OFFSET: 0x008DAF90
// FUNCTION: fn_12152
void UIItemCollectionWnd::Move(int x, int y) {
  UIFrameWnd::Move(x, y);
  if (UIWindow* comparison = g_windowMgr.itemCollectionComparisonWnd) {
    if (UIWindow* window = g_windowMgr.LookupWindow(WID_ITEMCOLLECTIONWND)) {
      static_cast<UIFrameWnd*>(comparison)->UIFrameWnd::Move(window->geometry.x - window->geometry.width, window->geometry.y);
    }
  }
}

// OFFSET: 0x008DAFD0
// FUNCTION: fn_12153
void UIItemCollection_ComparisonWnd::Move(int, int) {
}

// OFFSET: 0x008DAFE0
// FUNCTION: fn_12154
void UIMenuWnd::Move(int x, int y) {
  if (y > g_renderer->viewport.height - this->geometry.height) {
    y += -2 - this->geometry.height;
  }
  if (x > g_renderer->viewport.width - this->geometry.width) {
    x += -2 - this->geometry.width;
  }
  UIWindow::Move(x, y);
}

// OFFSET: 0x008DB030
// FUNCTION: fn_12155
void UIWhisperWnd::Move(int x, int y) {
  UIFrameWnd::Move(x, y);
}

// OFFSET: 0x008F4D40
// FUNCTION: fn_12294
void UIEquipWnd::OnProcess() {
}

// OFFSET: 0x008F4F80
// FUNCTION: fn_12296
void UIItemCollectionWnd::OnProcess() {
  if (this->m_previewTick != 0 && timeGetTime() > this->m_previewTick + 100) {
    this->m_readButtons[1]->Invalidate();
    this->m_previewTick = timeGetTime();
  }
}

// OFFSET: 0x008F4FC0
// FUNCTION: fn_12297
void UINotifyItemObtainWnd::OnProcess() {
  if (timeGetTime() > this->m_shownTick + 5000) {
    g_windowMgr.CloseWindow(WID_NOTIFYITEMOBTAINWND);
  }
}

// OFFSET: 0x008F4FF0
// FUNCTION: fn_12298
void UIPetTamingDeceiveWnd::OnProcess() {
  this->Invalidate();

  if (this->m_finishTime == 0xFFFFFFFF) {
    if (this->m_frame == this->m_tick / this->m_delay && this->m_delay <= this->m_maxDelay) {
      this->m_finishTime = timeGetTime();
    }
    return;
  }

  if (this->m_frame != this->m_tick / this->m_delay || this->m_delay > this->m_maxDelay || timeGetTime() - this->m_finishTime < 2000) {
    return;
  }

  g_windowMgr.CloseWindow(WID_PETTAMINGDECEIVEWND);
}

// OFFSET: 0x008F5070
// FUNCTION: fn_12299
void UIProhibitListWnd::OnProcess() {
  const int count = static_cast<int>(g_session.m_prohibitionLog.size());
  if (this->m_count != count) {
    this->m_count = count;
    this->Invalidate();
  }
}

// OFFSET: 0x008F50B0
// FUNCTION: fn_12300
void UISayDialogWnd::OnProcess() {
  for (UIWindow* child : this->m_children) {
    child->OnProcess();
  }
}

// OFFSET: 0x008F5990
// FUNCTION: fn_12307
void UIItemIdentifyWnd::OnRBtnUp(int, int) {
}

// OFFSET: 0x008F59A0
// FUNCTION: fn_12308
void UIWhisperWnd::OnRBtnUp(int, int) {
  this->SendMsg(nullptr, UM_MAKEMENU, 0, 0, 0, 0);
}

// OFFSET: 0x008F5A10
// FUNCTION: fn_12310
void UIExchangeWnd::OnWheel(int delta) {
  if (delta < 0) {
    this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, 1, 0, 0, 0);
  } else {
    this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, -1, 0, 0, 0);
  }
}

// OFFSET: 0x008F59C0
// FUNCTION: fn_12309
void UIEquipWnd::OnWheel(int delta) {
  if (g_session.damageSkinCount > 4 && this->m_page == EQUIPMENT_PAGE_DAMAGE_SKIN) {
    if (delta < 0) {
      this->SendMsg(this->m_scrollBar, UM_SCROLLHORZ, 1, 0, 0, 0);
    } else {
      this->SendMsg(this->m_scrollBar, UM_SCROLLHORZ, -1, 0, 0, 0);
    }
  }
}

// OFFSET: 0x008F5A50
// FUNCTION: fn_12311
void UIItemIdentifyWnd::OnWheel(int delta) {
  if (this->m_scrollable == 0) {
    return;
  }

  const int step = (std::min)(this->m_rows - 1, 3);
  if (delta < 0) {
    this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, step, 0, 0, 0);
  } else {
    this->SendMsg(this->m_scrollBar, UM_SCROLLVERT, -step, 0, 0, 0);
  }
}

// OFFSET: 0x008F6370
// FUNCTION: fn_12315
void UIItemParamChangeDisplayWnd::SumEquippedStats() {
  this->m_before = 0;
  this->m_beforeSecond = 0;
  int locations = 0;

  for (int index = 0; index < 8; ++index) {
    ITEM_INFO item = g_session.GetEquippedItemAt(index);
    if (item.itemIndex > 0 && item.quantity == 1) {
      const ITEM_DESC& description = FindItemDescription(std::atoi(item.itemId.c_str()));
      if ((description.descriptionFlags & locations) != 0) {
        locations |= description.descriptionFlags;
        continue;
      }
      locations |= description.descriptionFlags;

      if (description.descriptionValues.size() == 2) {
        this->m_before += description.descriptionValues[0];
        this->m_beforeSecond += description.descriptionValues[1];
      }
    }
  }
}

// OFFSET: 0x008F64A0
// FUNCTION: fn_12316
void __stdcall Nullsub313() {
}

// OFFSET: 0x008F6180
// FUNCTION: fn_12314
int UIBookWnd::LoadBookmark(const char* name) {
  char path[512];
  std::strcpy(path, g_subKey);
  std::strcat(path, g_bookmarkKeySuffix);
  std::strcat(path, "\\");
  std::strcat(path, g_session.m_serverName.c_str());
  std::strcat(path, "\\");
  std::strcat(path, g_session.DecodePlayerName());

  HKEY key;
  const LSTATUS status = RegOpenKeyExA(HKEY_LOCAL_MACHINE, path, 0, KEY_QUERY_VALUE, &key);
  DWORD page = 1;
  if (status == ERROR_SUCCESS) {
    RegCloseKey(key);

    HKEY values;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, path, 0, KEY_QUERY_VALUE, &values) == ERROR_SUCCESS) {
      DWORD type = REG_DWORD;
      DWORD size = sizeof(page);
      if (RegQueryValueExA(values, name, nullptr, &type, reinterpret_cast<BYTE*>(&page), &size) != ERROR_SUCCESS) {
        page = 1;
      }
      RegCloseKey(values);
    }
    return page;
  }
  return 1;
}

// OFFSET: 0x0090AF00
// FUNCTION: fn_45712
void UIBookWnd::SaveBookmark(const char* name, std::uint32_t page) {
  char path[512];
  std::strcpy(path, g_subKey);
  std::strcat(path, g_bookmarkKeySuffix);
  std::strcat(path, "\\");
  std::strcat(path, g_session.m_serverName.c_str());
  std::strcat(path, "\\");
  std::strcat(path, g_session.DecodePlayerName());

  HKEY key;
  DWORD disposition = 0;
  if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, path, 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &key, &disposition) == ERROR_SUCCESS) {
    RegSetValueExA(key, name, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&page), sizeof(page));
    RegCloseKey(key);
  }
}

// OFFSET: 0x008F6640
// FUNCTION: fn_12319
void UIExchangeWnd::CancelInput() {
  if (this->isLocalTrader == 0) {
    return;
  }

  if (this->zenyEdit) {
    g_windowMgr.SetFocus(nullptr);
    this->zenyEdit->Move(129, 500);
    this->zenyEdit = nullptr;
    if (g_windowMgr.chatWnd) {
      g_windowMgr.chatWnd->SendMsg(nullptr, UM_GET_EDIT_FOCUS, 0, 0, 0, 0);
    }
  }
  this->Invalidate();
}

// OFFSET: 0x008F66B0
// FUNCTION: fn_12320
void UIComboBoxIDWnd::Resize(int width, int height) {
  this->UIFrameWnd::Resize(width, height);
  this->m_list->Resize(width, height);
  this->m_list->Refresh();
  this->m_list->Invalidate();
}

// OFFSET: 0x008F6700
// FUNCTION: fn_12321
void UIComboBoxWnd::Resize(int width, int height) {
  this->UIFrameWnd::Resize(width, height);
  this->m_list->Resize(width, height);
  this->m_list->Refresh();
  this->m_list->Invalidate();
}

// OFFSET: 0x008F9520
// FUNCTION: fn_12336
int UICombinedCardItemCollection_ComparisonWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message != UM_SETINFO) {
    return this->UIItemCollectionWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  this->MoveBesideItem();
  return 0;
}

// OFFSET: 0x008F9460
// FUNCTION: fn_12335
int UICombinedCardItemCollectionWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_SETINFO:
    this->m_cardPlacement = reinterpret_cast<CombinedCardItemCollectionWndInfo*>(argument1);
    if (!this->m_cardPlacement->IsValid()) {
      this->m_cardPlacement->Reset();
      this->Move(UIWindowMgr::CenterOnViewportX(this->m_cardPlacement->x), ScaleByScreenHeight(this->m_cardPlacement->y));
      return 0;
    }
    this->Move(this->m_cardPlacement->x, this->m_cardPlacement->y);
    return 0;
  default:
    return this->UIItemCollectionWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
}

// OFFSET: 0x008FD640
// FUNCTION: fn_12348
int UIItemCompositionWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_SETINFO:
    this->m_compositionPlacement = reinterpret_cast<ItemCompositionWndInfo*>(a);
    if (!this->m_compositionPlacement->IsValid()) {
      this->m_compositionPlacement->Reset();
    }
    this->Move(this->m_compositionPlacement->x, this->m_compositionPlacement->y);
    break;
  case UM_SET_CARD_ITEM_INDEX:
    this->m_cardIndex = static_cast<int>(a);
    if (a != 0) {
      ITEM_INFO item = g_session.LookupClientItemByIdentity(static_cast<std::uint32_t>(a));
      if (item.itemIndex > 0) {
        this->m_title = static_cast<const std::string&>(FormatOwnedString("%s (%s)", LookupMessage(MSI_ITEM_COMPOUNDING), item.DisplayName(0).c_str()));
      }
    }
    break;
  case UM_COMMAND: {
    this->RecordResponse(static_cast<int>(a), b, this->m_selected, d);
    if (g_replayAnimationScaling != 0) {
      this->m_selected = static_cast<int>(c);
    }
    switch (a) {
    case ID_OK:
      if (this->m_selected != -1) {
        int found;
        ITEM_INFO item = this->GetItem(this->m_selected, &found);
        if (found != 0) {
          g_modeMgr.currentMode->SendMsg(MM_REQ_ITEMCOMPOSITION, item.itemIndex, this->m_cardIndex, 0, 0);
        } else {
          g_modeMgr.currentMode->SendMsg(MM_REQ_ITEMCOMPOSITION, -1, -1, 0, 0);
        }
        g_windowMgr.CloseWindow(WID_ITEMCOMPOSITIONWND);
      }
      break;
    case ID_CANCEL:
      g_modeMgr.currentMode->SendMsg(MM_REQ_ITEMCOMPOSITION, -1, -1, 0, 0);
      g_windowMgr.CloseWindow(WID_ITEMCOMPOSITIONWND);
      break;
    }
    break;
  }
  case UM_REPLAY_FRAMED_DATA: {
    const unsigned char* records = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    std::memcpy(&header, records, sizeof(header));
    unsigned int position = sizeof(header);
    if (REPLAY_CHUNK_ITEM_COMPOSITION_BEGIN != header.id) {
      break;
    }
    bool scanning = true;
    while (scanning && static_cast<unsigned int>(b) > position) {
      std::memcpy(&header, records + position, sizeof(header));
      position += sizeof(header);
      switch (header.id) {
      case REPLAY_CHUNK_ITEM_COMPOSITION_END:
        scanning = false;
        break;
      case REPLAY_CHUNK_ITEM_COMPOSITION_ITEMS: {
          std::vector<unsigned char> packet(header.bytes, 0);
          std::memcpy(packet.data(), records + position, header.bytes);
          position += header.bytes;
          g_modeMgr.GetGameMode()->ReceiveCardCompositionItemList(packet.data());
        break;
      }
      default:
        position += header.bytes;
        break;
      }
    }
    break;
  }
  default:
    return UIItemIdentifyWnd::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

// OFFSET: 0x008FDA10
// FUNCTION: fn_12349
int UIItemIdentifyWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_SETINFO:
    this->m_placement = reinterpret_cast<ItemIdentifyWndInfo*>(a);
    if (!this->m_placement->IsValid()) {
      this->m_placement->Reset();
    }
    this->Move(this->m_placement->x, this->m_placement->y);
    break;
  case UM_CLEAR_ITEM:
    this->m_items.clear();
    break;
  case UM_REFRESH:
    this->UpdateScroll();
    this->Invalidate();
    break;
  case UM_ADDITEM: {
    const std::uint32_t identity = static_cast<std::uint32_t>(b);
    ITEM_INFO item = g_session.LookupClientItemByIdentity(identity);
    this->m_items.push_back(item);
    this->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
    break;
  }
  case UM_COMMAND: {
    this->RecordResponse(static_cast<int>(a), b, this->m_selected, d);
    if (g_replayAnimationScaling != 0) {
      this->m_selected = static_cast<int>(c);
    }
    switch (a) {
    case ID_OK:
      if (this->m_selected != -1) {
        int found;
        ITEM_INFO item = this->GetItem(this->m_selected, &found);
        if (found != 0) {
          g_modeMgr.currentMode->SendMsg(MM_REQ_ITEMIDENTIFY, item.itemIndex, 0, 0, 0);
        }
        g_windowMgr.CloseWindow(WID_ITEMIDENTIFYWND);
      }
      break;
    case ID_CANCEL:
      g_modeMgr.currentMode->SendMsg(MM_REQ_ITEMIDENTIFY, -1, 0, 0, 0);
      g_windowMgr.CloseWindow(WID_ITEMIDENTIFYWND);
      break;
    }
    break;
  }
  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN: {
    const int previous = this->m_scroll;
    if (message == UM_SCROLLVERTPAGEUP) {
      this->m_scroll = previous - this->m_rows + 1;
    } else if (message == UM_SCROLLVERTPAGEDOWN) {
      this->m_scroll = previous + this->m_rows - 1;
    } else {
      this->m_scroll += static_cast<int>(a);
    }
    if (previous != this->m_scroll) {
      this->UpdateScroll();
      this->Invalidate();
    }
    return this->m_scroll - previous;
  }
  case UM_REPLAY_FRAMED_DATA: {
    const unsigned char* records = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    std::memcpy(&header, records, sizeof(header));
    unsigned int position = sizeof(header);
    if (REPLAY_CHUNK_ITEM_IDENTIFY_BEGIN != header.id) {
      break;
    }
    bool scanning = true;
    while (scanning && static_cast<unsigned int>(b) > position) {
      std::memcpy(&header, records + position, sizeof(header));
      position += sizeof(header);
      switch (header.id) {
      case REPLAY_CHUNK_ITEM_IDENTIFY_END:
        scanning = false;
        break;
      case REPLAY_CHUNK_ITEM_IDENTIFY_ITEMS: {
        std::vector<unsigned char> packet(header.bytes, 0);
        std::memcpy(packet.data(), records + position, header.bytes);
        position += header.bytes;
        g_modeMgr.GetGameMode()->ReceiveItemIdentificationList(packet.data());
        break;
      }
      default:
        position += header.bytes;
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

// OFFSET: 0x008FD5F0
// FUNCTION: fn_12347
int UIItemCollection_ComparisonWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message != UM_SETINFO) {
    return this->UIItemCollectionWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  this->MoveBesideItem();
  return 0;
}

// OFFSET: 0x008F9570
// FUNCTION: fn_12337
int UIComboBoxIDWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (this->m_owner && message == UM_COMBOBOX_SELECTED) {
    return this->m_owner->SendMsg(this, UM_COMBOBOX_SELECTED, argument1, argument2, argument3, argument4);
  }
  return this->m_list->SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x008F95B0
// FUNCTION: fn_12338
int UIComboBoxWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  if (this->m_owner && message == UM_COMBOBOX_SELECTED) {
    return this->m_owner->SendMsg(this, UM_COMBOBOX_SELECTED, argument1, argument2, argument3, argument4);
  }
  return this->m_list->SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x008F97D0
// FUNCTION: fn_12340
int UIDisconnectedServerMsgWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message != UM_COMMAND) {
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
  if (argument1 == ID_OK) {
    g_modeMgr.GetGameMode()->SendMsg(MM_QUIT_TO_IDENTRY, 0, 0, 0, 0);
  }
  return 0;
}

namespace {
#pragma pack(push, 1)
  struct ChangeTitlePacket {
    /* 0000 */ std::int16_t packetType;
    /* 0002 */ std::int32_t titleId;
  };

  struct TakeoffEquipAllPacket {
    /* 0000 */ std::int16_t packetType;
    /* 0002 */ std::uint32_t location;
  };
#pragma pack(pop)
}

// OFFSET: 0x008F9880
// FUNCTION: fn_12342
int UIEquipWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  constexpr int damageSkinRadioCount = sizeof(this->damageSkinRadios) / sizeof(this->damageSkinRadios[0]);
  int index;
  switch (message) {
  case UM_TAB:
    this->m_page = a;
    if (a == 2) {
      this->m_titleList->Show(WINDOW_VISIBLE);
      this->RefreshTitleList();
    } else {
      this->m_titleList->Show(WINDOW_HIDDEN);
    }

    if (this->m_viewOther == 0) {
      if (this->m_page == EQUIPMENT_PAGE_DAMAGE_SKIN) {
        this->damageSkinButtons[0]->Enable(1);
        this->damageSkinButtons[1]->Enable(1);
        if (g_session.damageSkinCount > 4) {
          this->m_scrollBar->Show(WINDOW_VISIBLE);
        }
        for (index = 0; index < damageSkinRadioCount; ++index) {
          UIRadioBtn* radio = this->damageSkinRadios[index];
          radio->Show(WINDOW_VISIBLE);
        }
        this->allowViewCheck->Show(WINDOW_HIDDEN);
        this->unequipButton->Enable(0);
        this->m_viewButton->Enable(0);
        this->m_otherButton->Enable(0);
      } else {
        this->damageSkinButtons[0]->Enable(0);
        this->damageSkinButtons[1]->Enable(0);
        this->m_scrollBar->Show(WINDOW_HIDDEN);
        for (index = 0; index < damageSkinRadioCount; ++index) {
          UIRadioBtn* radio = this->damageSkinRadios[index];
          radio->Show(WINDOW_HIDDEN);
        }
        this->unequipButton->Enable(1);
        this->allowViewCheck->Show(WINDOW_VISIBLE);
      }

      if (this->m_page == EQUIPMENT_PAGE_COSTUME) {
        this->swapModeCheck->Show(WINDOW_VISIBLE);
        this->allowViewCheck->Show(WINDOW_HIDDEN);
      } else {
        this->swapModeCheck->Show(WINDOW_HIDDEN);
        this->allowViewCheck->Show(WINDOW_VISIBLE);
      }
    }

    if (this->m_page == EQUIPMENT_PAGE_TITLE) {
      if (this->swapWindow && this->swapWindow->geometry.state != 0) {
        this->SendMsg(nullptr, UM_COMMAND, ID_SWAP_EQUIPMENT, 0, 0, 0);
      }
      if (this->swapButton) {
        this->swapButton->SetState(BUTTON_STATE_NORMAL);
        this->swapButton->Enable(0);
      }
    } else if (this->m_page == EQUIPMENT_PAGE_DAMAGE_SKIN) {
      if (this->swapWindow && this->swapWindow->geometry.state != 0) {
        this->SendMsg(nullptr, UM_COMMAND, ID_SWAP_EQUIPMENT, 0, 0, 0);
      }
      if (this->swapButton) {
        this->swapButton->SetState(BUTTON_STATE_NORMAL);
        this->swapButton->Enable(0);
      }
    } else if (this->swapButton) {
      this->swapButton->Enable(1);
      if (this->swapWindow) {
        if (g_session.m_swapEquipmentMode == 1) {
          this->swapWindow->geometry.state = 0;
          this->SendMsg(nullptr, UM_COMMAND, ID_SWAP_EQUIPMENT, 0, 0, 0);
        }
        this->swapWindow->equipmentPage = this->m_page + 1;
        this->swapWindow->Invalidate();
      }
    }

    if (this->m_viewOther == 0) {
      switch (this->m_page) {
      case EQUIPMENT_PAGE_NORMAL:
        this->allowViewCheck->Show(WINDOW_VISIBLE);
        this->swapModeCheck->Show(WINDOW_HIDDEN);
        this->swapButton->Enable(1);
        this->unequipButton->Enable(1);
        break;
      case EQUIPMENT_PAGE_COSTUME:
        this->allowViewCheck->Show(WINDOW_HIDDEN);
        this->swapModeCheck->Show(WINDOW_VISIBLE);
        this->swapButton->Enable(1);
        this->unequipButton->Enable(1);
        break;
      case EQUIPMENT_PAGE_TITLE:
      case EQUIPMENT_PAGE_DAMAGE_SKIN:
        this->allowViewCheck->Show(WINDOW_HIDDEN);
        this->swapModeCheck->Show(WINDOW_HIDDEN);
        this->swapButton->Enable(0);
        this->unequipButton->Enable(0);
        break;
      }
    }

    if (this->m_viewOther == 0) {
      switch (this->m_page) {
      case EQUIPMENT_PAGE_NORMAL:
      case EQUIPMENT_PAGE_COSTUME:
        this->abilityButton->Enable(1);
        break;
      case EQUIPMENT_PAGE_TITLE:
      case EQUIPMENT_PAGE_DAMAGE_SKIN:
        this->abilityButton->Enable(0);
        break;
      }
    }

    this->SendMsg(this, UM_SET_DISABLE, ID_TAKEOFF_ALL, 0, 0, 0);
    this->Invalidate();
    break;
  case UM_SETINFO:
    this->m_placement = reinterpret_cast<EquipWndInfo*>(a);
    if (!this->m_placement->IsValid()) {
      this->m_placement->Reset();
    }
    if (this->m_placement->height != this->m_placement->contentHeight && g_session.m_swapEquipmentMode == 0) {
      this->SendMsg(nullptr, UM_COMMAND, ID_MINI, 0, 0, 0);
    } else {
      const int height = this->geometry.height + 20;
      this->m_placement->contentHeight = height;
      this->m_placement->height = height;
    }
    this->Move(this->m_placement->x, this->m_placement->y);
    break;
  case UM_REFRESH: {
    if (this->m_page == EQUIPMENT_PAGE_TITLE) {
      this->RefreshTitleList();
      this->Invalidate();
      break;
    }

    if (this->m_viewOther == 0) {
      UICheckBox* check = this->allowViewCheck;
      check->geometry.state = g_session.m_allowEquipView;
      check->Invalidate();
    }

    const int height = this->contentOffset + 167;
    const int viewButtonY = height - this->contentOffset - 40;
    const int width = this->geometry.width;
    this->m_viewButton->Move(width / 2 - 18, this->IsEquipViewHidden() * 230 + viewButtonY);
    const int& otherX = this->geometry.width / 2 - 14;
    const int bottom = height - this->contentOffset;
    this->m_otherButton->Move(otherX, g_session.cartType > 0 ? bottom - 60 : bottom + 170);
    this->Invalidate();
    break;
  }
  case UM_COMMAND:
    switch (a) {
    case ID_CHECK:
      if (this->m_viewOther != 0) {
        break;
      }
      if (this->m_page == EQUIPMENT_PAGE_COSTUME) {
        g_modeMgr.currentMode->SendMsg(MM_CONFIG_CALL, b, 0, 0, 0);
        break;
      }
      g_modeMgr.currentMode->SendMsg(MM_OPEN_EQUIPEDITEM_CHANGE, b, 0, 0, 0);
      break;
    case ID_EQUIP_OPTION_OFF: {
      if (g_windowMgr.merchantItemMyShopWnd != nullptr) {
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_PLEASE_CLOSE_STORE)), 255, 0, 0, 0);
        break;
      }

      bool enabled = false;
      std::string notice("");
      if (g_session.cartType > 0) {
        enabled = true;
      }
      if (IsRidingPeco(g_session.m_jobFlags)) {
        notice = LookupMessage(
          g_session.GetDisplayJob() == JT_ROYAL_CHICKEN || g_session.GetDisplayJob() == JT_ROYAL_CHICKEN_H || g_session.GetDisplayJob() == JT_ROYAL_CHICKEN_B
            ? MSI_ROYAL_CHIKENOFF
            : MSI_CHIKENOFF
        );
      } else if (IsRidingMadogear(g_session.m_jobFlags)) {
        notice = LookupMessage(MSI_MADOOFF);
      } else if (
        IsRidingGreenDragon(g_session.m_jobFlags) || IsRidingBrownDragon(g_session.m_jobFlags) || IsRidingGrayDragon(g_session.m_jobFlags) ||
        IsRidingBlueDragon(g_session.m_jobFlags) || IsRidingRedDragon(g_session.m_jobFlags)
      ) {
        notice = LookupMessage(MSI_DRAGONOFF);
      } else {
        notice.clear();
      }

      if (enabled && notice.size() != 0) {
        if (g_windowMgr.menuWnd != nullptr) {
          g_windowMgr.CloseWindow(WID_MENUWND);
        }
        UIWindow* menu = g_windowMgr.EnsureWindow(WID_MENUWND);
        if (!menu) {
          return 0;
        }
        menu->SendMsg(nullptr, UM_CLEAR_ITEM, 0, 0, 0, 0);
        menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>("카트 해제"), 0, 0, 0);
        menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(notice.c_str()), 0, 0, 0);
        menu->SendMsg(nullptr, UM_SET_CALLER_WID, WID_EQUIPWND, 0, 0, 0);
        menu->SendMsg(nullptr, UM_ADJUSTSIZE, 0, 0, 0, 0);
        static_cast<UIMenuWnd*>(menu)->m_ignoreRelease = 1;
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
      } else {
        this->UpdateCharacterView(0);
      }

      const int half = this->geometry.width / 2;
      const int bottom = this->geometry.height - this->contentOffset;
      const int otherX = half - 14;
      this->m_viewButton->Move(half - 18, this->IsEquipViewHidden() * 230 + bottom - 40);
      this->m_otherButton->Move(otherX, bottom + (g_session.cartType > 0 ? -60 : 170));
      this->Invalidate();
      break;
    }
    case ID_MINI: {
      const int height = this->geometry.height;
      if (height == 17) {
        this->Resize(this->geometry.width, this->m_restoreHeight);
      } else {
        this->m_restoreHeight = height;
        this->Resize(this->geometry.width, 17);
      }
      g_windowMgr.StoreSnapRectangle(this);
      g_windowMgr.Promote(this);
      const int delta = this->geometry.height - height;
      if (delta != 0) {
        g_snapMgr.MoveEdge(this, 0, delta, 3);
      }
      break;
    }
    case ID_CLOSE:
      g_windowMgr.CloseWindow(this->m_viewOther != 1 ? WID_EQUIPWND : WID_EQUIPWND_VIEWOTHER_1);
      break;
    case ID_RADIOBTN:
      for (index = 0; index < damageSkinRadioCount; ++index) {
        this->damageSkinRadios[index]->Invalidate();
        if (sender == this->damageSkinRadios[index]) {
          this->damageSkinMode = index;
          this->damageSkinRadios[index]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
        } else {
          this->damageSkinRadios[index]->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
        }
      }
      break;
    case ID_EQUIP_OPTION_OPEN:
      if (
        (g_replayAnimationScaling == 0 || Replay::Instance().header.options.Get(ReplayRecordOption::Item) != 0) &&
        !g_windowMgr.LookupWindow(WID_MERGEITEMWND) && !g_windowMgr.CloseWindow(WID_MERCHANTITEMWND) && g_session.cartType > 0
      ) {
        g_windowMgr.EnsureWindow(WID_MERCHANTITEMWND);
      }
      break;
    case ID_SWAP_EQUIPMENT: {
      const int height = this->contentOffset + 167;
      this->Resize(this->geometry.width, height + 158);
      if (!this->swapWindow) {
        UISwapEquipmentWnd* created = new (std::nothrow) UISwapEquipmentWnd();
        this->swapWindow = created;
        created->SetSize(280, 179);
        if (this->m_page == EQUIPMENT_PAGE_NORMAL) {
          this->swapWindow->equipmentPage = 1;
        } else if (this->m_page == EQUIPMENT_PAGE_COSTUME) {
          this->swapWindow->equipmentPage = 2;
        }
        this->AddChild(this->swapWindow);
      }
      UIWindow* swap = this->swapWindow;
      if (swap->geometry.state == 0) {
        swap->Move(0, 167);
        this->swapWindow->geometry.state = 1;
        if (sender == this->swapButton) {
          g_session.m_swapEquipmentMode = 1;
        }
        break;
      }
      swap->Move(-1000, -1000);
      this->swapWindow->geometry.state = 0;
      this->Resize(this->geometry.width, height);
      break;
    }
    case ID_APPLY: {
      if (this->m_selectedSlot >= 0) {
        g_session.m_damageSkinIndex = this->m_selectedSlot;
      }
      g_session.m_damageSkinMode = this->damageSkinMode;
      const char* resourceName = nullptr;
      const char* damageSpriteName = nullptr;
      const char* damageSkinAuxiliaryName = nullptr;
      g_session.m_hotkeyScript->Call("GetDamageResourceName", "d>sss", this->m_selectedSlot, &resourceName, &damageSpriteName, &damageSkinAuxiliaryName);
      g_session.m_damageResourceName = resourceName;
      g_session.damageSpriteName = damageSpriteName;
      g_session.damageSkinAuxiliaryName = damageSkinAuxiliaryName;
      int millionUnit = 0;
      g_session.m_hotkeyScript->Call("GetDamageMillionUnit", "d>d", this->m_selectedSlot, &millionUnit);
      g_session.m_damageMillionUnit = millionUnit;
      break;
    }
    case ID_TITLE_LIST: {
      ChangeTitlePacket packet;
      packet.packetType = ID_CZ_REQ_CHANGE_TITLE;
      packet.titleId = b;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      break;
    }
    case ID_TAKEOFF_ALL: {
      TakeoffEquipAllPacket packet;
      if (this->m_page == EQUIPMENT_PAGE_COSTUME) {
        packet.location = 0x3F7C00;
        packet.packetType = ID_CZ_REQ_TAKEOFF_EQUIP_ALL2;
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
        UIBitmapButton* button = this->unequipButton;
        button->SetDisabled(1);
        button->Invalidate();
      } else if (this->m_page == EQUIPMENT_PAGE_NORMAL) {
        packet.location = 0x83FF;
        packet.packetType = ID_CZ_REQ_TAKEOFF_EQUIP_ALL2;
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
        UIBitmapButton* button = this->unequipButton;
        button->SetDisabled(1);
        button->Invalidate();
      }
      break;
    }
    case ID_EQUIPMENT_PROPERTIES:
      if (!g_windowMgr.CloseWindow(WID_EQUIPMENTPROPERTIESWND)) {
        g_windowMgr.EnsureWindow(WID_EQUIPMENTPROPERTIESWND);
      }
      break;
    }
    break;
  case UM_SET_DISABLE:
    if (a == ID_TAKEOFF_ALL) {
      if (this->m_page == EQUIPMENT_PAGE_COSTUME) {
        UIBitmapButton* button = this->unequipButton;
        button->SetDisabled(g_session.CountDistinctCostumeItems() == 0);
        button->Invalidate();
        return 0;
      }
      if (this->m_page == EQUIPMENT_PAGE_NORMAL) {
        UIBitmapButton* button = this->unequipButton;
        button->SetDisabled(g_session.CountDistinctEquippedItems() == 0);
        button->Invalidate();
        break;
      }
    }
    break;
  case UM_MENU_SELECTED:
    this->UpdateCharacterView(a);
    break;
  case UM_SCROLLHORZ: {
    const int previous = this->m_firstSlot;
    if (a < 0 || a > 0) {
      this->m_firstSlot = previous + a;
    }
    const int last = g_session.damageSkinCount - 4;
    if (this->m_firstSlot < 0) {
      this->m_firstSlot = 0;
    }
    if (this->m_firstSlot > last) {
      this->m_firstSlot = last;
    }
    this->m_scrollBar->SetPosition(this->m_firstSlot);
    this->m_scrollBar->Invalidate();
    this->Invalidate();
    return this->m_firstSlot - previous;
  }
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

// OFFSET: 0x008DEC50
// FUNCTION: fn_12171
void UIEquipWnd::OnCreate(int width, int height) {
  if (this->m_viewOther == 0) {
    this->contentOffset = 20;
  } else {
    this->contentOffset = 0;
  }
  if (height != this->geometry.height + this->contentOffset) {
    this->Resize(this->geometry.width, this->geometry.height + this->contentOffset);
  }

  if (this->m_viewOther == 0) {
    this->allowViewCheck = new UICheckBox();
    this->allowViewCheck->SetSize(80, 12);
    this->allowViewCheck->SetImages("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp", LookupMessage(MSI_OPEN_EQUIPED_ITEM));
    this->allowViewCheck->Move(10, this->geometry.height - 15);
    this->allowViewCheck->SetChecked(g_session.m_allowEquipView);
    this->AddChild(this->allowViewCheck);

    this->swapModeCheck = new UICheckBox();
    this->swapModeCheck->SetSize(80, 12);
    this->swapModeCheck->SetImages("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp", LookupMessage(MSI_VIEW_COSTUME));
    this->swapModeCheck->SetChecked(g_session.m_hideCostumes == 0);
    this->swapModeCheck->Show(WINDOW_HIDDEN);
    this->swapModeCheck->Move(10, this->geometry.height - 15);
    this->AddChild(this->swapModeCheck);
  }

  const std::string closeTooltip("Alt+Q");
  const std::string minimizeTooltip("Ctrl+Q");
  this->AddBaseButton();
  this->AddCloseButton(closeTooltip.c_str(), 0);
  this->AddMinimizeButton(minimizeTooltip.c_str(), 0);

  if (this->m_viewOther == 0) {
    std::string prefix("유저인터페이스\\basic_interface\\");
    const int x = this->geometry.width / 2 - 18;
    const int bottom = this->geometry.height - this->contentOffset;
    this->m_viewButton = new UIBitmapButton();
    this->m_viewButton->SetBitmap((prefix + "btn_off" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_viewButton->SetBitmap((prefix + "btn_off" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_viewButton->SetBitmap((prefix + "btn_off" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_viewButton->SetSize(this->m_viewButton->BitmapWidth(), this->m_viewButton->BitmapHeight());
    this->m_viewButton->Move(x, this->IsEquipViewHidden() * 230 + bottom - 40);
    this->m_viewButton->SetId(ID_EQUIP_OPTION_OFF);

    UIBitmapButton* const viewButton = this->m_viewButton;
    viewButton->SetTooltip(this->OptionOffTooltip());
    this->AddChild(this->m_viewButton);
  }

  if (this->m_viewOther == 0) {
    std::string prefix("유저인터페이스\\basic_interface\\");
    const int x = this->geometry.width / 2 - 14;
    const int bottom = this->geometry.height - this->contentOffset;
    this->m_otherButton = new UIBitmapButton();
    this->m_otherButton->SetBitmap((prefix + "btn_items_off" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_otherButton->SetBitmap((prefix + "btn_items_on" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_otherButton->SetBitmap((prefix + "btn_items_on" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_otherButton->SetSize(this->m_otherButton->BitmapWidth(), this->m_otherButton->BitmapHeight());
    this->m_otherButton->Move(x, g_session.cartType > 0 ? bottom - 60 : bottom + 170);
    this->m_otherButton->SetId(ID_EQUIP_OPTION_OPEN);
    this->m_otherButton->SetTooltip(this->CartTooltip());
    this->AddChild(this->m_otherButton);
  }

  this->m_restoreHeight = this->geometry.height;
  this->m_highlight[0] = -1;
  this->m_highlight[1] = -1;
  this->m_highlight[2] = -1;

  this->m_tabs = new UITabControl();
  this->m_tabs->Configure(1, 17, 15, 1, 0, 0, 0, 0, 0, 0, 0, 0);
  this->m_tabs->Move(0, 17);
  this->AddChild(this->m_tabs);
  this->m_tabs->AddTab(LookupMessage(MSI_GENERAL_EQUIPMENT), LookupMessage(MSI_GENERAL_EQUIPMENT_TOOLTIP));
  this->m_tabs->AddTab(LookupMessage(MSI_SHADOW_EQUIPMENT), LookupMessage(MSI_SHADOW_EQUIPMENT_TOOLTIP));
  if (this->m_viewOther == 0) {
    this->m_tabs->AddTab(LookupMessage(MSI_TITLE_EQUIPMENT), LookupMessage(MSI_TITLE_EQUIPMENT_TOOLTIP));
  }

  this->m_titleList = new UIListBoxTitle();
  this->m_titleList->Configure(3, this->m_contentTop + 39, this->geometry.width - 6, 105, 0);
  int* background = this->m_titleList->backgroundColor;
  background[0] = 225;
  background[1] = 225;
  background[2] = 225;
  this->m_titleList->SetId(ID_TITLE_LIST);
  this->m_titleList->Show(WINDOW_HIDDEN);
  this->AddChild(this->m_titleList);

  if (this->m_viewOther == 0 && this->swapButton == nullptr) {
    this->swapButton = new UIBitmapButton();
    this->swapButton->SetBitmap("유저인터페이스\\basic_interface\\btn_e_change_a.bmp", BUTTON_STATE_NORMAL, 0);
    this->swapButton->SetBitmap("유저인터페이스\\basic_interface\\btn_e_change_b.bmp", BUTTON_STATE_HOVER, 0);
    this->swapButton->SetBitmap("유저인터페이스\\basic_interface\\btn_e_change_b.bmp", BUTTON_STATE_PRESSED, 0);
    this->swapButton->SetSize(this->swapButton->BitmapWidth(), this->swapButton->BitmapHeight());
    this->swapButton->Move(193, 167);
    this->swapButton->SetId(ID_SWAP_EQUIPMENT);
    this->swapButton->SetTooltip(LookupMessage(MSI_SWAP_EQUIPITEM_EQUIPMENTSET));
    this->AddChild(this->swapButton);
  }

  this->unequipButton = new UIBitmapButton();
  this->unequipButton->SetBitmap("유저인터페이스\\basic_interface\\btn_e_off_a.bmp", BUTTON_STATE_NORMAL, 0);
  this->unequipButton->SetBitmap("유저인터페이스\\basic_interface\\btn_e_off_b.bmp", BUTTON_STATE_HOVER, 0);
  this->unequipButton->SetBitmap("유저인터페이스\\basic_interface\\btn_e_off_b.bmp", BUTTON_STATE_PRESSED, 0);
  this->unequipButton->SetBitmap("유저인터페이스\\basic_interface\\btn_e_off_c.bmp", BUTTON_STATE_DISABLED, 0);
  this->unequipButton->SetSize(this->unequipButton->BitmapWidth(), this->unequipButton->BitmapHeight());
  this->unequipButton->Move(235, 167);
  this->unequipButton->SetId(ID_TAKEOFF_ALL);
  this->unequipButton->SetTooltip(LookupMessage(MSI_TAKEOFF_ALL));
  this->AddChild(this->unequipButton);
  this->SendMsg(this, UM_SET_DISABLE, ID_TAKEOFF_ALL, 0, 0, 0);

  if (this->m_viewOther == 0) {
    this->m_tabs->AddTab(LookupMessage(MSI_DAMAGE_EQUIPMENT), LookupMessage(MSI_DAMAGE_EQUIPMENT_TOOLTIP));

    UIBitmapButton*& apply = this->damageSkinButtons[0];
    apply = new UIBitmapButton();
    apply->SetBitmap("유저인터페이스\\btn_apply.bmp", BUTTON_STATE_NORMAL, 0);
    apply->SetBitmap("유저인터페이스\\btn_apply_a.bmp", BUTTON_STATE_HOVER, 0);
    apply->SetBitmap("유저인터페이스\\btn_apply_b.bmp", BUTTON_STATE_PRESSED, 0);
    apply->SetSize(apply->BitmapWidth(), apply->BitmapHeight());
    apply->Move(160, 167);
    apply->SetId(ID_APPLY);
    apply->Enable(0);
    this->AddChild(apply);

    UIBitmapButton*& close = this->damageSkinButtons[1];
    close = new UIBitmapButton();
    close->SetBitmap("유저인터페이스\\btn_close.bmp", BUTTON_STATE_NORMAL, 0);
    close->SetBitmap("유저인터페이스\\btn_close_a.bmp", BUTTON_STATE_HOVER, 0);
    close->SetBitmap("유저인터페이스\\btn_close_b.bmp", BUTTON_STATE_PRESSED, 0);
    close->SetSize(close->BitmapWidth(), close->BitmapHeight());
    close->Move(220, 167);
    close->SetId(ID_CLOSE);
    close->Enable(0);
    this->AddChild(close);

    const int count = g_session.damageSkinCount;
    for (int index = 0; index < count; ++index) {
      const char* name = nullptr;
      const char* icon = nullptr;
      g_session.m_hotkeyScript->Call("GetDamageSkinName", "d>ss", index, &name, &icon);
      if (name) {
        this->m_damageSkinNames.push_back(std::string(name));
      }
      if (icon) {
        this->m_damageSkinIcons.push_back(std::string(icon));
      }
    }

    this->m_scrollBar = new UIScrollBar();
    this->m_scrollBar->Configure(1, 153, SCROLLBAR_HORIZONTAL, width);
    this->m_scrollBar->Show(WINDOW_HIDDEN);
    this->m_scrollBar->SetRange(std::max(0, count - 4), 4, count);
    this->AddChild(this->m_scrollBar);

    const char* labels[4] = {
      LookupMessage(MSI_DAMAGE_DIR_DEFAULT), LookupMessage(MSI_DAMAGE_DIR_RIGHT), LookupMessage(MSI_DAMAGE_DIR_CENTER), LookupMessage(MSI_DAMAGE_DIR_LEFT)
    };
    constexpr int damageSkinRadioCount = sizeof(this->damageSkinRadios) / sizeof(this->damageSkinRadios[0]);
    for (int index = 0; index < damageSkinRadioCount; ++index) {
      this->damageSkinRadios[index] = new UIRadioBtn();
      this->damageSkinRadios[index]->SetSize(60, 12);
      if (index == 0) {
        this->damageSkinRadios[index]->Move(8, this->m_contentTop + 20);
      } else {
        this->damageSkinRadios[index]->Move(index * 60 + 28, this->m_contentTop + 20);
      }
      if (index == this->damageSkinMode) {
        this->damageSkinRadios[index]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
      } else {
        this->damageSkinRadios[index]->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
      }
      this->damageSkinRadios[index]->SetText(labels[index]);
      this->damageSkinRadios[index]->SetBitmaps("유저인터페이스\\tipbox\\checkBox_check.bmp", "유저인터페이스\\tipbox\\checkBox.bmp");
      this->damageSkinRadios[index]->Show(WINDOW_HIDDEN);
      this->AddChild(this->damageSkinRadios[index]);
    }
  }

  if (this->m_viewOther == 0) {
    this->abilityButton = new UIBitmapButton();
    this->abilityButton->SetBitmap("유저인터페이스\\basic_interface\\btn_e_ability_a.bmp", BUTTON_STATE_NORMAL, 0);
    this->abilityButton->SetBitmap("유저인터페이스\\basic_interface\\btn_e_ability_b.bmp", BUTTON_STATE_HOVER, 0);
    this->abilityButton->SetBitmap("유저인터페이스\\basic_interface\\btn_e_ability_b.bmp", BUTTON_STATE_PRESSED, 0);
    this->abilityButton->SetSize(this->abilityButton->BitmapWidth(), this->abilityButton->BitmapHeight());
    this->abilityButton->Move(g_equipAbilityButtonPosition[0], g_equipAbilityButtonPosition[1]);
    this->abilityButton->SetId(ID_EQUIPMENT_PROPERTIES);
    this->abilityButton->SetTooltip(LookupMessage(MSI_EQUIPMENT_PROPERTIES));
    this->AddChild(this->abilityButton);
  }

  if (g_session.m_swapEquipmentMode == 1) {
    this->SendMsg(nullptr, UM_COMMAND, ID_SWAP_EQUIPMENT, 0, 0, 0);
  }
}

// OFFSET: 0x008F6750
// FUNCTION: fn_12322
void UISayDialogWnd::Resize(int width, int height) {
  this->UIFrameWnd::Resize(width, height);
  this->m_viewer->Resize(width - 20, height - 40);

  for (UIBitmapButton* const& button : this->m_buttons) {
    if (button) {
      button->Move(this->ButtonX(button), this->geometry.height - 24);
    }
  }
}

// OFFSET: 0x008F6AC0
// FUNCTION: fn_12325
int UIBabyAcceptWnd2::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND: {
    this->RecordResponse(static_cast<int>(a), b, c, d);
    switch (a) {
    case ID_OK:
      g_windowMgr.CloseWindow(WID_BABYACCEPTWND2);
      g_modeMgr.currentMode->SendMsg(MM_JOIN_BABY, this->identity, 1, 0, 0);
      break;
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_BABYACCEPTWND2);
      g_modeMgr.currentMode->SendMsg(MM_JOIN_BABY, this->identity, 0, 0, 0);
      break;
    }
    return 0;
  }
  case UM_SET_BABY_MSG: {
    this->identity = static_cast<std::uint32_t>(a);
    const std::string text = LookupMessage(MSI_SUGGEST_BABY3);
    this->viewer->Clear();
    this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text.c_str()), 38, 0, 0);
    return 0;
  }
  case UM_REPLAY_FRAMED_DATA: {
    const auto* packet = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    std::memcpy(&header, packet, sizeof(header));
    unsigned offset = 6;
    if (REPLAY_CHUNK_BABY_ACCEPT2_BEGIN == header.id) {
      bool scanning = true;
      while (scanning && static_cast<unsigned>(b) > offset) {
        std::memcpy(&header, packet + offset, sizeof(header));
        offset += 6;
        switch (header.id) {
        case REPLAY_CHUNK_BABY_ACCEPT2_END:
          scanning = false;
          break;
        default:
          offset += header.bytes;
          break;
        }
      }
    }
    return 0;
  }
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
}

// OFFSET: 0x008F6D00
// FUNCTION: fn_12326
int UIBabyAcceptWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND: {
    this->RecordResponse(static_cast<int>(a), b, c, d);
    switch (a) {
    case ID_OK:
      g_windowMgr.CloseWindow(WID_BABYACCEPTWND);
      g_windowMgr.EnsureWindow(WID_BABYACCEPTWND2)->SendMsg(nullptr, UM_SET_BABY_MSG, ID_OK, b, 0, 0);
      break;
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_BABYACCEPTWND);
      g_modeMgr.currentMode->SendMsg(MM_JOIN_BABY, this->identity, 0, 0, 0);
      break;
    }
    break;
  }
  case UM_SET_BABY_MSG: {
    this->identity = static_cast<std::uint32_t>(a);
    std::string text = "(";
    text += reinterpret_cast<const char*>(b);
    text += ")";
    text += LookupMessage(MSI_SUGGEST_BABY);
    this->viewer->Clear();
    this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text.c_str()), 38, 0, 0);
    break;
  }
  case UM_REPLAY_FRAMED_DATA: {
    const auto* packet = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    std::memcpy(&header, packet, sizeof(header));
    unsigned offset = 6;
    if (REPLAY_CHUNK_BABY_ACCEPT_BEGIN != header.id) {
      break;
    }
    bool scanning = true;
    while (scanning && static_cast<unsigned>(b) > offset) {
      std::memcpy(&header, packet + offset, sizeof(header));
      offset += 6;
      switch (header.id) {
      case REPLAY_CHUNK_BABY_ACCEPT_END:
        scanning = false;
        break;
      case REPLAY_CHUNK_BABY_ACCEPT_TEXT: {
        char name[260];
        std::memset(name, 0, sizeof(name));
        std::memcpy(name, packet + offset, header.bytes);
        offset += header.bytes;
        this->SendMsg(nullptr, UM_SET_BABY_MSG, 0, reinterpret_cast<std::intptr_t>(name), 0, 0);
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

// OFFSET: 0x008F7050
// FUNCTION: fn_12327
int UIBookWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_LEFTPUSH:
    this->SendMsg(this, UM_COMMAND, ID_PREVIEW, 0, 0, 0);
    break;

  case UM_RIGHTPUSH:
    this->SendMsg(this, UM_COMMAND, ID_NEXTVIEW, 0, 0, 0);
    break;

  case UM_COMMAND:
    switch (a) {
    case ID_CLOSE:
      this->SendMsg(this, UM_COMMAND, ID_BOOKMARK, 0, 0, 0);
      g_windowMgr.CloseWindow(WID_BOOKWND);
      break;
    case ID_PREVIEW:
      if (this->m_autoRead == 0) {
        this->SendMsg(this, UM_READBOOK, this->m_page != 1 ? this->m_page - 1 : this->m_page, 0, 0, 0);
      }
      break;
    case ID_NEXTVIEW:
      if (this->m_autoRead == 0) {
        this->SendMsg(this, UM_READBOOK, this->m_page != this->m_pageCount ? this->m_page + 1 : this->m_page, 0, 0, 0);
      }
      break;
    case ID_BOOKMARK: {
      DWORD page = this->m_page;
      char path[512];
      std::strcpy(path, g_subKey);
      std::strcat(path, g_bookmarkKeySuffix);
      std::strcat(path, "\\");
      std::strcat(path, g_session.m_serverName.c_str());
      std::strcat(path, "\\");
      std::strcat(path, g_session.DecodePlayerName());

      HKEY key;
      DWORD disposition = 0;
      if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, path, 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &key, &disposition) == ERROR_SUCCESS) {
        RegSetValueExA(key, this->m_bookName, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&page), sizeof(page));
        RegCloseKey(key);
      }
      break;
    }
    }
    break;

  case UM_GETBOOKCONTENTS: {
    const char* name = reinterpret_cast<const char*>(a);
    const char* title = FindItemDescription(std::atoi(name)).identifiedName;
    std::intptr_t page;
    if (std::strcmp(this->m_bookName, title) == 0) {
      if (this->m_autoRead == 0 && b == ID_BOOKITEM) {
        break;
      }
      page = this->m_page;
    } else {
      page = c;
    }
    std::strcpy(this->m_bookName, title);

    char path[260];
    if (g_serviceType == ServiceGermany) {
      std::sprintf(path, "%sbook\\%s.txt", g_serverLanguage->servicePrefix.c_str(), name);
    } else {
      std::sprintf(path, "book\\%s.txt", name);
    }

    CFile file;
    const char* fileName = path;
    if (g_serverLanguage) {
      fileName = g_serverLanguage->ServiceName(fileName);
    }
    if (file.Open(fileName, 0, true, false)) {
      const std::uint32_t size = file.GetSize();
      char* text = new char[size + 1];
      file.Read(text, size);
      text[size] = '\0';
      file.Close();

      this->m_lines.clear();
      this->WrapPixelText(text, this->m_lines, this->m_viewer->geometry.width - 10);
      this->m_lineCount = static_cast<int>(this->m_lines.size());
      if (text[0] == '%') {
        this->m_red = g_hexDigits[text[1]] * 16 + g_hexDigits[text[2]];
        this->m_green = g_hexDigits[text[3]] * 16 + g_hexDigits[text[4]];
        this->m_blue = g_hexDigits[text[5]] * 16 + g_hexDigits[text[6]];
        if (this->m_lineCount > 0) {
          --this->m_lineCount;
          this->m_lines.erase(this->m_lines.begin());
        }
      } else {
        g_skinInfo.PaletteChannels(2, 2, this->m_red, this->m_green, this->m_blue);
      }

      this->m_pageCount = this->m_lineCount / 19;
      if (this->m_lineCount % 19 > 0) {
        ++this->m_pageCount;
      }
      if (b == ID_BOOKITEM) {
        this->SendMsg(this, UM_READBOOK, page, 0, 0, 0);
      } else {
        this->SendMsg(this, UM_AUTOREAD, page, 0, 0, 0);
      }
    }
    break;
  }
  case UM_READBOOK: {
    this->m_autoRead = 0;
    this->Show(WINDOW_VISIBLE);
    if (this->m_balloon) {
      g_windowMgr.Schedule(this->m_balloon);
      this->m_balloon = nullptr;
    }

    if (a == 0) {
      this->m_page = this->LoadBookmark(this->m_bookName);
    } else {
      this->m_page = static_cast<int>(a);
    }
    if (this->m_page > this->m_pageCount) {
      this->m_page = 0;
    }

    this->m_viewer->Clear();
    for (int index = 0; index < 19; ++index) {
      const int line = this->m_page * 19 - 19 + index;
      if (line >= this->m_lineCount) {
        break;
      }

      if (g_inlineCharset) {
        char* text = new char[this->m_lines[line].size() + 17];
        std::sprintf(text, "%s%s", g_serverLanguage->Prefix(true), this->m_lines[line].c_str());
        this->m_viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text), 100, 0, 0);
      } else {
        this->m_viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(this->m_lines[line].c_str()), 100, 0, 0);
      }
    }
    this->Invalidate();
    g_windowMgr.Promote(this);
    break;
  }

  case UM_AUTOREAD:
    this->m_autoRead = this->m_autoRead == 0;
    this->Show(WINDOW_HIDDEN);
    if (this->m_autoRead) {
      this->m_autoTick = timeGetTime() - 4000;
      if (a == 0) {
        this->m_page = this->LoadBookmark(this->m_bookName);
      } else {
        this->m_page = static_cast<int>(a);
      }
      if (this->m_page > this->m_pageCount) {
        this->m_page = 0;
      }
      this->m_autoLine = this->m_page * 19 - 19;
      if (this->m_autoLine > this->m_lineCount) {
        this->m_autoLine = 0;
      }
      break;
    }

  case UM_ENDPUSH:
    if (this->m_balloon) {
      g_windowMgr.Schedule(this->m_balloon);
      this->m_balloon = nullptr;
    }
    g_windowMgr.CloseWindow(WID_BOOKWND);
    break;

  }
  return 0;
}

// OFFSET: 0x008F8860
// FUNCTION: fn_12332
int UIChooseSellBuyWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND: {
    const int response = static_cast<int>(a);
    this->RecordResponse(response, b, c, d);

    if (this->geometry.visible != 0) {
      switch (response) {
      case ID_CANCEL:
        g_modeMgr.currentMode->SendMsg(MM_RELEASE_QUEST, 0, 0, 0, 0);
        g_windowMgr.CloseWindow(WID_CHOOSESELLBUYWND);
        break;
      case ID_BUY:
        g_modeMgr.currentMode->SendMsg(MM_ACK_BUY, this->identity, 0, 0, 0);
        g_windowMgr.LookupWindow(WID_CHOOSESELLBUYWND)->Show(WINDOW_HIDDEN);
        break;
      case ID_SELL:
        g_modeMgr.currentMode->SendMsg(MM_ACK_SELL, this->identity, 0, 0, 0);
        g_windowMgr.LookupWindow(WID_CHOOSESELLBUYWND)->Show(WINDOW_HIDDEN);
        break;
      default:
        return 0;
      }

      g_session.ClearTradeItems();
    }

    return 0;
  }
  case UM_SETNAID: {
    this->identity = static_cast<std::uint32_t>(a);
    return 0;
  }
  case UM_REPLAY_FRAMED_DATA: {
    const auto* bytes = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    std::memcpy(&header, bytes, sizeof(header));
    unsigned offset = 6;

    if (REPLAY_CHUNK_CHOOSE_SELL_BUY_BEGIN == header.id) {
      bool scanning = true;
      while (scanning && static_cast<unsigned>(b) > offset) {
        std::memcpy(&header, bytes + offset, sizeof(header));
        offset += 6;

        if (header.id == REPLAY_CHUNK_CHOOSE_SELL_BUY_END) {
          g_modeMgr.GetGameMode()->isOnQuest = 1;
          this->SendMsg(nullptr, UM_SETNAID, 0, 0, 0, 0);
          g_windowMgr.CloseWindow(WID_ITEMSHOPWND);
          g_windowMgr.CloseWindow(WID_ITEMPURCHASEWND);
          g_windowMgr.CloseWindow(WID_ITEMSELLWND);
          scanning = false;
        } else {
          offset += header.bytes;
        }
      }
    }

    return 0;
  }
  }

  return this->UIFrameWnd::SendMsg(sender, message, a, b, c, d);
}

// OFFSET: 0x008D9AD0
// FUNCTION: fn_12135
__declspec(noinline) int UIListBox::LineCount() const {
  return static_cast<int>(this->lines.size());
}

// OFFSET: 0x008DA450
// FUNCTION: fn_12146
bool UInCashWnd::NeedsFrameRefresh() {
  return true;
}

// OFFSET: 0x008DB750
// FUNCTION: fn_12159
void UIBookWnd::OnCreate(int width, int height) {
  this->m_viewer = new UITextViewer();
  this->m_viewer->Configure(30, 45, width - 60, height - 60, 0);
  this->AddChild(this->m_viewer);

  const std::string prefix = "book\\";
  const char* names[4] = {"책갈피", "책왼쪽", "책오른쪽", "책닫기"};
  const struct {
    int x;
    int y;
  } positions[4] = {{10, 25}, {width - 57, 25}, {width - 35, 25}, {width - 25, height - 25}};
  const int ids[4] = {ID_BOOKMARK, ID_PREVIEW, ID_NEXTVIEW, ID_CLOSE};
  const char* tooltips[4] = {LookupMessage(MSI_BOOK_KEEP), LookupMessage(MSI_BOOK_PREV), LookupMessage(MSI_BOOK_NEXT), LookupMessage(MSI_BOOK_CLOSE)};

  constexpr int buttonCount = sizeof(names) / sizeof(names[0]);
  for (int index = 0; index < buttonCount; ++index) {
    this->m_buttons[index] = new UISpriteButton();
    this->m_buttons[index]->SetSprite((prefix + names[index] + ".spr").c_str());
    this->m_buttons[index]->SetActName((prefix + names[index] + ".act").c_str());
    this->m_buttons[index]->SetSize(this->m_buttons[index]->FrameWidth(0, 0), this->m_buttons[index]->FrameHeight(0, 0));
    this->m_buttons[index]->Move(positions[index].x, positions[index].y);
    this->m_buttons[index]->SetId(ids[index]);
    this->m_buttons[index]->SetTooltip(tooltips[index]);
    this->AddChild(this->m_buttons[index]);
  }
}

// OFFSET: 0x008E1890
// FUNCTION: fn_12175
void UIItemCollectionWnd::OnCreate(int width, int height) {
  this->m_kind = WID_ITEMCOLLECTIONWND;
  this->m_viewer = new UITextViewer();
  this->m_viewer->Configure(91, 31, width - 98, height - 40, 0);
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  {
    UITextViewer* viewer = this->m_viewer;
    const COLORREF rgb = RGB(red, green, blue);
    viewer->backgroundColor = rgb | 0xFF000000u;
    viewer->Invalidate();
  }
  this->AddChild(this->m_viewer);

  this->m_closeButton = this->AddCloseButton("ESC", 0);

  std::string path = "유저인터페이스\\";
  this->m_viewButton = new UIBitmapButton();
  this->m_viewButton->SetBitmap((path + "btn_view" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
  this->m_viewButton->SetBitmap((path + "btn_view_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
  this->m_viewButton->SetBitmap((path + "btn_view_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
  this->m_viewButton->SetSize(this->m_viewButton->BitmapWidth(), this->m_viewButton->BitmapHeight());
  this->m_viewButton->Move(6, 6);
  this->m_viewButton->SetId(ID_CARDITEM);
  this->AddChild(this->m_viewButton);

  const std::string prefix = "book\\";
  const char* names[2] = {"책읽기", "책읽기"};
  const int ids[2] = {ID_BOOKITEM, ID_AUTOBOOKITEM};
  const char* tooltips[2] = {LookupMessage(MSI_BOOK_READ), LookupMessage(MSI_BOOK_AUTOREAD)};
  constexpr int buttonCount = sizeof(names) / sizeof(names[0]);
  for (int index = 0; index < buttonCount; ++index) {
    this->m_readButtons[index] = new UISpriteButton();
    this->m_readButtons[index]->SetSprite((prefix + names[index] + ".spr").c_str());
    this->m_readButtons[index]->SetActName((prefix + names[index] + ".act").c_str());
    this->m_readButtons[index]->SetSize(this->m_readButtons[index]->FrameWidth(0, 0), this->m_readButtons[index]->FrameHeight(0, 0));
    this->m_readButtons[index]->Move(-100, -100);
    this->m_readButtons[index]->SetId(ids[index]);
    this->m_readButtons[index]->SetTooltip(tooltips[index]);
    this->AddChild(this->m_readButtons[index]);
  }

  this->m_resizer = new UIResizer();
  this->m_resizer->SetSize(16, 16);
  this->m_resizer->SetDirection(RESIZE_BOTTOM_RIGHT);
  this->m_resizer->SetBitmapName(
    this->m_kind != WID_ITEMCOLLECTION_COMPARISONWND ? "유저인터페이스\\btn_resize.bmp" : "유저인터페이스\\basic_interface\\btn_comparison_resize.bmp"
  );
  this->m_resizer->SetColors(0xFFFF00FF, 0xFFFF00FF);
  this->m_resizer->Move(width - 17, height - 17);
  this->AddChild(this->m_resizer);

  this->m_previewTick = 0;
  if (!this->m_moveInfo) {
    this->m_moveInfo = new UIItemMoveInfo();
    this->m_moveInfo->Configure(LookupMessage(MSI_ITEMMOVEINFO_BTN), 0, 0, 12, 0, 1);
    this->m_moveInfo->SetId(ID_ITEM_MOVE_INFO);
    UIItemMoveInfo* moveInfo = this->m_moveInfo;
    const int textHeight = this->TextHeight(LookupMessage(MSI_ITEMMOVEINFO_BTN), 0, 0, 12, 0, 0);
    const int textWidth = this->TextWidth(LookupMessage(MSI_ITEMMOVEINFO_BTN), 0, 0, 12, 0, 0) + 1;
    moveInfo->ResizeToTextClipped(textWidth, textHeight);
    this->AddChild(this->m_moveInfo);
  }

  this->m_helpButton = new UIBitmapButton();
  this->m_helpButton->SetBitmap("유저인터페이스\\basic_interface\\btn_help_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_helpButton->SetBitmap("유저인터페이스\\basic_interface\\btn_help_over.bmp", BUTTON_STATE_HOVER, 0);
  this->m_helpButton->SetBitmap("유저인터페이스\\basic_interface\\btn_help_pressed.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_helpButton->SetBitmap("유저인터페이스\\basic_interface\\btn_help_disabled.bmp", BUTTON_STATE_DISABLED, 0);
  this->m_helpButton->SetSize(this->m_helpButton->BitmapWidth(), this->m_helpButton->BitmapHeight());
  this->m_helpButton->Move(10, 10);
  this->m_helpButton->SetId(ID_HELP);
  this->m_helpButton->SetTooltip(LookupMessage(MSI_CHECK_PROBABILITY));
  this->AddChild(this->m_helpButton);
}

// OFFSET: 0x008DE360
// FUNCTION: fn_12165
void UICombinedCardItemCollectionWnd::OnCreate(int width, int height) {
  this->UIItemCollectionWnd::OnCreate(width, height);
  this->m_kind = WID_COMBINEDCARDITEMCOLLECTIONWND;
}

// OFFSET: 0x008DE380
// FUNCTION: fn_12166
void UICombinedCardItemCollection_ComparisonWnd::OnCreate(int width, int height) {
  this->UIItemCollectionWnd::OnCreate(width, height);
  this->m_closeButton->Enable(0);
  this->m_kind = WID_COMBINEDCARDITEMCOLLECTION_COMPARISONWND;
  const SkinPaletteCell cell = {7, 1};
  const unsigned color = g_skinInfo.PaletteColor(cell, g_skinInfo.Selected()) | 0xFF000000u;
  UITextViewer* viewer = this->m_viewer;
  viewer->backgroundColor = color;
  viewer->Invalidate();
}

// OFFSET: 0x008E24C0
// FUNCTION: fn_12176
void UIItemCollection_ComparisonWnd::OnCreate(int width, int height) {
  this->UIItemCollectionWnd::OnCreate(width, height);
  this->m_closeButton->Enable(0);
  this->m_kind = WID_ITEMCOLLECTION_COMPARISONWND;
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(30, 6, red, green, blue);
  this->m_viewer->SetBackgroundColor(0xFF000000u | RGB(red, green, blue));
}

// OFFSET: 0x008DBD00
// FUNCTION: fn_12160
void UICardItemIllustWnd::OnCreate(int, int) {
  this->identified = 0;
  this->m_name = LookupMessage(MSI_ITEM_NAME);
  this->AddCloseButton("", 0);
}

// OFFSET: 0x008E2590
// FUNCTION: fn_12178
void UIItemIdentifyWnd::OnCreate(int, int) {
  this->m_title = LookupMessage(MSI_ITEM_IDENTIFY);
  this->m_scroll = 0;
  this->m_selected = -1;
  this->m_columns = 1;
  this->m_rows = 4;
  this->m_scrollable = 0;
  auto* scrollBar = new UIScrollBar();
  this->m_scrollBar = scrollBar;
  scrollBar->Configure(this->geometry.width - 15, 34, SCROLLBAR_VERTICAL, this->geometry.height - 55);
  this->AddChild(this->m_scrollBar);
  this->UpdateScroll();

  const std::string okPrefix("유저인터페이스\\");
  const char* okNames[1][3] = {{"btn_ok", "btn_ok_a", "btn_ok_b"}};
  int okPositions[1][2] = {{this->geometry.width - 92, this->geometry.height - 24}};
  int okIds[1] = {184};
  constexpr int okButtonCount = sizeof(okNames) / sizeof(okNames[0]);
  for (int i = 0; i < okButtonCount; ++i) {
    auto* button = new UIBitmapButton();
    button->SetBitmap((okPrefix + okNames[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((okPrefix + okNames[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((okPrefix + okNames[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(okPositions[i][0], okPositions[i][1]);
    button->SetId(okIds[i]);
    this->AddChild(button);
  }
  this->m_message0 = ID_OK;

  const std::string cancelPrefix("유저인터페이스\\");
  const char* cancelNames[1][3] = {{"btn_cancel", "btn_cancel_a", "btn_cancel_b"}};
  int cancelPositions[1][2] = {{this->geometry.width - 46, this->geometry.height - 24}};
  int cancelIds[1] = {185};
  constexpr int cancelButtonCount = sizeof(cancelNames) / sizeof(cancelNames[0]);
  for (int i = 0; i < cancelButtonCount; ++i) {
    auto* button = new UIBitmapButton();
    button->SetBitmap((cancelPrefix + cancelNames[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((cancelPrefix + cancelNames[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((cancelPrefix + cancelNames[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(cancelPositions[i][0], cancelPositions[i][1]);
    button->SetId(cancelIds[i]);
    this->AddChild(button);
  }
}

// OFFSET: 0x008E2540
// FUNCTION: fn_12177
void UIItemCompositionWnd::OnCreate(int width, int height) {
  this->UIItemIdentifyWnd::OnCreate(width, height);
  this->m_title = LookupMessage(MSI_ITEM_COMPOUNDING);
  this->m_cardIndex = 0;
}

// OFFSET: 0x008DE490
// FUNCTION: fn_12168
void UIComboBoxWnd::OnCreate(int width, int height) {
  this->m_list = new UIComboBox();
  this->m_list->Configure(0, 0, width, height, 1);
  this->AddChild(this->m_list);
}

// OFFSET: 0x008E85C0
// FUNCTION: fn_12199
void UISkillDescribeWnd::OnCreate(int width, int height) {
  this->skillName = LookupMessage(MSI_SKILL_NAME);
  this->m_skillId = -1;
  this->m_viewer = new UITextViewer();
  this->m_viewer->Configure(3, 3, width - 6, height - 6, 0);
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  const COLORREF rgb = RGB(red, green, blue);
  const std::uint32_t color = 0xFF000000u | rgb;
  this->m_viewer->SetBackgroundColor(color);
  this->AddChild(this->m_viewer);
  this->m_closeButton = this->AddCloseButton("ESC", 0);

  this->m_text = new UITextViewer();
  this->m_text->SetBackgroundColor(color);
  this->m_text->Configure(3, 3, width - 31, height - 6, 0);
  this->AddChild(this->m_text);

  this->m_delayButton = new UIBitmapButton();
  this->m_delayButton->SetBitmap("유저인터페이스\\skilldelayinfo\\btn_sd_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_delayButton->SetBitmap("유저인터페이스\\skilldelayinfo\\btn_sd_over.bmp", BUTTON_STATE_HOVER, 0);
  this->m_delayButton->SetBitmap("유저인터페이스\\skilldelayinfo\\btn_sd_pressed.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_delayButton->SetSize(this->m_delayButton->BitmapWidth(), this->m_delayButton->BitmapHeight());
  this->m_delayButton->Move(this->geometry.width - this->m_delayButton->BitmapWidth() - 4, 18);
  this->m_delayButton->SetId(ID_HELP);
  this->m_delayButton->SetTooltip(LookupMessage(MSI_SKILL_DELAY_INFO));
  this->m_delayButton->Enable(0);
  this->AddChild(this->m_delayButton);
  this->AddCloseButton("", 0);
}

// OFFSET: 0x008E8DC0
// FUNCTION: fn_12201
void UIStatusWnd::OnCreate(int, int) {
  this->AddBaseButton();
  this->AddCloseButton("Alt+A", 0);
  this->AddMinimizeButton("Ctrl+A", 0);

  {
    const int ids[12] = {ID_STR, ID_AGI, ID_VIT, ID_INT, ID_DEX, ID_LUK};
    const std::string arrow = "유저인터페이스\\basic_interface\\arw_right.bmp";
    constexpr int statButtonCount = sizeof(this->m_statButtons) / sizeof(this->m_statButtons[0]);
    for (int i = 0; i < statButtonCount; ++i) {
      this->m_statButtons[i] = new UIBitmapButton();
      this->m_statButtons[i]->SetBitmap(arrow.c_str(), BUTTON_STATE_NORMAL, 0);
      this->m_statButtons[i]->SetBitmap(arrow.c_str(), BUTTON_STATE_HOVER, 0);
      this->m_statButtons[i]->SetBitmap(arrow.c_str(), BUTTON_STATE_PRESSED, 0);
      this->m_statButtons[i]->SetSize(this->m_statButtons[0]->BitmapWidth(), this->m_statButtons[0]->BitmapHeight());
      this->m_statButtons[i]->Move(78, 24 + i * 16);
      this->m_statButtons[i]->SetId(ids[i]);
      this->AddChild(this->m_statButtons[i]);
    }
  }

  {
    const int ids[12] = {ID_POW, ID_STA, ID_WIS, ID_SPL, ID_CON, ID_CRT};
    const std::string arrow = "유저인터페이스\\basic_interface\\arw_right.bmp";
    constexpr int extendedButtonCount = sizeof(this->m_extendedButtons) / sizeof(this->m_extendedButtons[0]);
    for (int i = 0; i < extendedButtonCount; ++i) {
      this->m_extendedButtons[i] = new UIBitmapButton();
      this->m_extendedButtons[i]->SetBitmap(arrow.c_str(), BUTTON_STATE_NORMAL, 0);
      this->m_extendedButtons[i]->SetBitmap(arrow.c_str(), BUTTON_STATE_HOVER, 0);
      this->m_extendedButtons[i]->SetBitmap(arrow.c_str(), BUTTON_STATE_PRESSED, 0);
      this->m_extendedButtons[i]->SetSize(this->m_extendedButtons[0]->BitmapWidth(), this->m_extendedButtons[0]->BitmapHeight());
      this->m_extendedButtons[i]->Move(78, 145 + i * 16);
      this->m_extendedButtons[i]->SetId(ids[i]);
      this->AddChild(this->m_extendedButtons[i]);
    }
  }

  this->m_expandButton = new UIBmpTextButton();
  this->m_expandButton->SetBitmap("유저인터페이스\\statuswnd\\expand_on_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_expandButton->SetBitmap("유저인터페이스\\statuswnd\\expand_on_normal.bmp", BUTTON_STATE_HOVER, 0);
  this->m_expandButton->SetBitmap("유저인터페이스\\statuswnd\\expand_on_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_expandButton->AddTextStyle(BUTTON_STATE_NORMAL, 12, 0, 0, 1, 16, 3);
  this->m_expandButton->AddTextStyle(BUTTON_STATE_HOVER, 12, 0, 0, 1, 16, 3);
  this->m_expandButton->AddTextStyle(BUTTON_STATE_PRESSED, 12, 0, 0, 1, 16, 3);
  this->m_expandButton->SetSize(this->m_expandButton->BitmapWidth(), this->m_expandButton->BitmapHeight());
  this->m_expandButton->SetText(LookupMessage(MSI_ADVANCED_STATUS));
  this->m_expandButton->Move(2, 121);
  this->m_expandButton->SetId(ID_TOGGLE_STATUS_EXPAND);
  this->AddChild(this->m_expandButton);
  this->m_expandedHeight = this->geometry.height;
}

// OFFSET: 0x008E8860
// FUNCTION: fn_12200
void UISkillNameChangeWnd::OnCreate(int, int) {
  this->m_edit = new UIEditCtrl();
  this->m_edit->SetSize(this->geometry.width - 77, 16);
  this->m_edit->Move(15, 22);
  this->m_edit->maximum = 29;
  this->m_edit->Background(232, 232, 232);
  this->m_edit->SetText("");
  this->AddChild(this->m_edit);
  g_windowMgr.SetFocus(this->m_edit);
  this->m_edit->SelectAll();

  {
    const std::string prefix("유저인터페이스\\");
    const int x = this->geometry.width - 55;
    const int y = this->geometry.height - 32;
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + "btn_ok" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + "btn_ok_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + "btn_ok_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(x, y);
    button->SetId(ID_OK);
    this->AddChild(button);
  }
  this->m_skillId = -1;
  this->m_message0 = ID_OK;
}

// OFFSET: 0x008EA780
// FUNCTION: fn_12205
void UIToolTipWnd::OnCreate(int width, int height) {
  this->m_list = new UIListBox();
  int listWidth = width - 24;
  int listHeight = height - 60;
  if (listWidth < 20) {
    listWidth = 20;
  }
  if (listHeight < 30) {
    listHeight = 30;
  }
  this->m_list->Configure(12, 22, listWidth, listHeight, 1);
  this->m_list->SetId(ID_OK);
  this->m_list->AddLine("__________");
  this->m_list->AddLine("**********");
  this->AddChild(this->m_list);

  const std::string prefix("유저인터페이스\\");
  const char* names[2][3] = {{"btn_ok", "btn_ok_a", "btn_ok_b"}, {"btn_cancel", "btn_cancel_a", "btn_cancel_b"}};
  int ids[2] = {ID_OK, ID_CANCEL};
  int positions[2][2] = {{this->geometry.width - 91, this->geometry.height - 24}, {this->geometry.width - 46, this->geometry.height - 24}};

  constexpr int buttonCount = sizeof(names) / sizeof(names[0]);
  for (int i = 0; i < buttonCount; ++i) {
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + names[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + names[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + names[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(positions[i][0], positions[i][1]);
    button->SetId(ids[i]);
    this->AddChild(button);
  }
}

// OFFSET: 0x008E7130
// FUNCTION: fn_12194
void UIProhibitListWnd::OnCreate(int, int) {
  this->AddCloseButton("", 0);
  char tooltip[] = "Command";

  auto* area = new UINoneVisibleButton();
  area->SetSize(120, 18);
  area->Move(350, 59);
  area->SetId(ID_COMMAND_MENU);
  this->AddChild(area);

  const std::string prefix("유저인터페이스\\basic_interface\\");
  auto* button = new UIBitmapButton();
  button->SetBitmap((prefix + "txtbox_btn_a" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
  button->SetBitmap((prefix + "txtbox_btn_b" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
  button->SetBitmap((prefix + "txtbox_btn_c" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
  button->SetSize(button->BitmapWidth(), button->BitmapHeight());
  button->Move(270 - button->BitmapWidth(), 44);
  button->SetTooltip(tooltip);
  button->SetId(ID_COMMAND_MENU);
  this->AddChild(button);
}

// OFFSET: 0x008EE7F0
// FUNCTION: fn_12226
void UIItemIdentifyWnd::Paint() {
  const int titleHeight = this->DrawTitleBar(false, this->m_title.c_str(), 0);
  this->DrawPanelBackground(titleHeight, 0, "");
  this->DrawButtonBar(2, 0, 1);

  int row = 0;
  int index = 0;
  for (auto it = this->m_items.begin(); it != this->m_items.end(); ++it, ++index) {
    if (index < this->m_scroll * this->m_columns) {
      continue;
    }

    const int y = row / this->m_columns * 32 + 34;
    if (this->m_selected == index) {
      unsigned red, green, blue;
      g_skinInfo.PaletteChannels(6, 2, red, green, blue);
      this->FillRegion(5, y - 3, this->geometry.width - 24, 30, RGB(red, green, blue));
    }

    this->DrawItemIcon(8, y, *it, 0);
    this->DrawFittedItemName(40, y, &*it, 0, 0, 12, 0);
    if (0 < it->grade) {
      this->DrawBitmap(
        8, y + 12,
        static_cast<CBitmapRes*>(
          ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\grade_icon%d.bmp", it->grade).c_str()))
        ),
        true
      );
    }

    ++row;
    if (row == this->m_rows * this->m_columns) {
      break;
    }
  }
}

// OFFSET: 0x008EECE0
// FUNCTION: fn_12229
void UIMakingArrowListWnd::Paint() {
  this->m_title = "LIST";
  this->UIItemIdentifyWnd::Paint();
}

// OFFSET: 0x008EFB00
// FUNCTION: fn_12242
void UIPetEggListWnd::Paint() {
  this->m_title = LookupMessage(MSI_PET_EGG_LIST);
  this->UIItemIdentifyWnd::Paint();
}

// OFFSET: 0x008D2370
// FUNCTION: fn_12097
void UInCashWnd::DrawItems() {
  int index = 0;
  int row = 0;
  for (auto it = this->items.begin(); it != this->items.end(); ++it, ++index) {
    if (index < this->m_page * 8 - 8) {
      continue;
    }

    const int x = row >= 4 ? 257 : 71;
    const int y = (row < 4 ? row : row - 4) * this->m_rowHeight + this->m_listTop;
    const std::string path = "유저인터페이스\\collection\\" + std::string(it->ResourcePath()) + ".bmp";
    if (!path.empty()) {
      CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path.c_str())));
      this->DrawBitmap(x, y, bitmap, true);
    }

    char text[64];
    char number[64];
    const int width = this->DrawFittedItemName(x, -30, &*it, 0, 0, 12, 0);
    this->DrawWrappedItemName(x - width / 2 + 90, y + 4, width, &*it, 0, 0, 12);
    int length = std::sprintf(text, LookupMessage(MSI_NC_COST));
    this->DrawTextAt(x + 112, y + 64, text, length, 0, 12, 0, 0, 0);
    length = std::sprintf(text, " %s C", FormatGroupedInteger(it->price, number, 64));
    this->DrawRightAlignedText(x + 152, y + 84, text, length, 0, 12, 0, 0);

    ++row;
    if (row > 7) {
      break;
    }
  }

  index = 0;
  row = 0;
  for (auto it = this->m_otherItems.begin(); it != this->m_otherItems.end(); ++it, ++index) {
    const int y = this->m_rowHeight * row + this->m_listTop;
    if (index < this->m_firstOther || index >= this->m_firstOther + 4) {
      continue;
    }

    const std::string path = "유저인터페이스\\collection\\" + std::string(it->ResourcePath()) + ".bmp";
    if (!path.empty()) {
      CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path.c_str())));
      this->DrawBitmap(453, y, bitmap, true);
    }

    char text[64];
    char number[64];
    std::memset(text, 0, sizeof(text));
    std::memset(number, 0, sizeof(number));
    const int width = this->DrawFittedItemName(453, -30, &*it, 0, 0, 12, 0);
    this->DrawWrappedItemName(535 - width / 2, y + 4, width, &*it, 0, 0, 12);
    int length = std::sprintf(text, LookupMessage(MSI_NC_COST));
    this->DrawTextAt(565, y + 24, text, length, 0, 12, 0, 0, 0);
    length = std::sprintf(text, " %s C", FormatGroupedInteger(it->price, number, 64));
    this->DrawTextAt(550, y + 42, text, length, 0, 12, 0, 0, 0);
    length = std::sprintf(text, LookupMessage(MSI_NC_NUM));
    this->DrawTextAt(565, y + 66, text, length, 0, 12, 0, 0, 0);
    length = std::sprintf(text, " %d %s", it->quantity, LookupMessage(MSI_NC_COUNT));
    this->DrawRightAlignedText(590, y + 84, text, length, 0, 12, 0, 0);

    ++row;
    if (row > 3) {
      break;
    }
  }
}

// OFFSET: 0x008E3C80
// FUNCTION: fn_12183
void UIMonsterDisplayWnd::OnCreate(int, int) {
  this->unknown_00E4 = 0;
  this->titleText = LookupMessage(MSI_ITEM_NAME);
  this->AddCloseButton("", 0);
}

// OFFSET: 0x008E3090
// FUNCTION: fn_12179
void UIItemParamChangeDisplayWnd::OnCreate(int, int) {
  this->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
}

// OFFSET: 0x008E3330
// FUNCTION: fn_12181
void UIMenuWnd::OnCreate(int, int) {
}

// OFFSET: 0x008CED30
// FUNCTION: fn_12072
void UIFrameWnd::FitLastTextLine(int width, unsigned lineCount, int family, int height, FrameTextLines& lines) {
  if (lines.begin() == lines.end() || static_cast<unsigned>(lines.end() - lines.begin()) < lineCount - 1) {
    return;
  }

  auto& last = lines.back();
  if (last.begin() == last.end()) {
    return;
  }

  int total = 0;
  for (auto it = last.begin(); it != last.end(); ++it) {
    int segment = this->TextWidth(it->text.c_str(), it->text.size(), 0, 12, 0, 0);
    total += segment;
    if (total >= width) {
      const std::string fitted = this->FitDisplayText(width - total + segment, it->text.c_str(), family, height, 0);
      it->text = fitted;
      ++it;
      if (last.end() != it) {
        last.erase(it, last.end());
      }
      break;
    }
  }
}

// OFFSET: 0x0090AD60
// FUNCTION: fn_12417
void UIFrameWnd::DrawTextLines(int x, int y, int family, int lineHeight, const FrameTextLines& lines) {
  constexpr int lineFontHeight = 12;
  int lineY = y - (static_cast<int>(lines.end() - lines.begin()) - 1) * (lineHeight / 2);
  for (const auto& line : lines) {
    int left = x;
    for (const auto& segment : line) {
      this->DrawShadowedText(left, lineY, segment.text.c_str(), segment.text.size(), segment.color, 0xE0E0E0, family, lineFontHeight, 0);
      left += this->TextWidth(segment.text.c_str(), segment.text.size(), 0, lineFontHeight, 0, 0);
    }
    lineY += lineHeight;
  }
}

// OFFSET: 0x008D8EE0
// FUNCTION: fn_12132
void UIFrameWnd::SplitHighlightText(
  const char* text, const char* highlight, const int& highlightColor, const int& color, const std::vector<const char*>& breaks,
  std::vector<FrameTextSegment>& segments
) {
  if (!highlight) {
    segments.emplace_back(color, text);
    return;
  }

  std::vector<const char*> points = breaks;
  points.erase(std::unique(points.begin(), points.end()), points.end());
  auto it = std::find(points.begin(), points.end(), highlight);
  if (points.end() == it) {
    segments.emplace_back(color, text);
    return;
  }

  auto next = it + 1;
  if (next == points.end()) {
    segments.emplace_back(highlightColor, text);
    return;
  }

  std::string full(text);
  const int start = *it - text;
  const int wordSize = *next - *it;
  std::string word = full.substr(start, wordSize);
  if (g_inlineCharset) {
    std::string::size_type marker = 0;
    while ((marker = full.find('|', marker)) != std::string::npos) {
      if (marker + 2 < full.size()) {
        full.erase(marker, 3);
      }
    }
  }

  std::string::size_type pos = full.find(word);
  if (pos != std::string::npos) {
    if (pos != 0) {
      segments.push_back({color, full.substr(0, pos)});
    }
    segments.push_back({highlightColor, full.substr(pos, word.size())});
    if (word.size() + pos < full.size()) {
      segments.push_back({color, full.substr(word.size() + pos)});
    }
  }
}

// OFFSET: 0x0090AB10
// FUNCTION: fn_12416
int UIWindow::DrawItemNameSegments(
  int x, int y, int width, const std::vector<const char*>& breaks, const char* text, const char* highlight, std::uint32_t highlightColor,
  std::uint32_t color, int, int lineHeight
) {
  auto it = breaks.begin();
  int offset = 0;
  if (this->TextWidth(text, 0, 0, 12, 0, 0) < width) {
    for (; it != breaks.end(); ++it) {
      const char* end = *it;
      int bytes = static_cast<int>(end - text);
      if (bytes) {
        this->DrawShadowedText(offset + x, y, text, bytes, text != highlight ? color : highlightColor, 0xE0E0E0, 0, 12, 0);
        offset += this->TextWidth(text, bytes, 0, 12, 0, 0);
        text = end;
      }
    }
    return x;
  }

  int line = 1;
  y -= lineHeight / 2;
  for (; it != breaks.end(); ++it) {
    const char* segment = text;
    const char* start = text;
    const char* end = *it;
    while (text < end) {
      const char* next = CharNextExA(static_cast<WORD>(g_textCodePage), text, 0);
      if (g_inlineCharset && !TextContext::Marker(text, static_cast<unsigned>(std::strlen(text)))) {
        text += 3;
        continue;
      }

      int bytes = static_cast<int>(next - text);
      int nextWidth = this->TextWidth(next, static_cast<unsigned>(std::strlen(next)), 0, 12, 0, 0);
      int reach = this->TextWidth(text, bytes, 0, 12, 0, 0) + offset;
      if (line == 2 && reach >= width - 15 && reach + nextWidth > width) {
        if (start == highlight) {
          this->DrawShadowedText(bytes + offset + x, y, "...", 3, highlightColor, 0xE0E0E0, 0, 12, 0);
        } else {
          this->DrawShadowedText(bytes + offset + x, y - 1, "...", 3, color, 0xE0E0E0, 0, 12, 0);
        }
        break;
      }

      this->DrawShadowedText(x + offset, y, text, bytes, segment != highlight ? color : highlightColor, 0xE0E0E0, 0, 12, 0);
      offset += this->TextWidth(text, bytes, 0, 12, 0, 0);
      if (offset > width) {
        offset = 0;
        y += lineHeight + 1;
        ++line;
      }
      text = next;
    }
  }
  return x;
}

// OFFSET: 0x009076C0
// FUNCTION: fn_12389
int UIWhisperWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  CModeMgr& modeMgr = g_modeMgr;
  switch (message) {
  case UM_RESOLVE_PLAYER_TAGS:
    this->m_chatHistory->ResolvePlayerTags(reinterpret_cast<const char*>(a));
    break;
  case UM_SETINFO: {
    WhisperWndInfo* info = reinterpret_cast<WhisperWndInfo*>(a);
    this->placement = info;
    if (info->IsValid() == 0) {
      this->placement->Reset();
    }
    this->SendMsg(nullptr, UM_RESIZE, RESIZE_BOTTOM_RIGHT, this->placement->width, this->placement->height, 0);
    this->Move(this->placement->x, this->placement->y);
    break;
  }
  case UM_COMMAND:
    switch (a) {
    case ID_OK: {
      if (this->m_edit->HasItemLinkTag(this->m_edit->Text()) == 1) {
        this->m_edit->SetText("");
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_MSG_IS_ILLEGAL_MSG)), 0xFF, 0, 0, 0);
        break;
      }

      char text[256];
      std::strcpy(text, this->m_edit->Text());
      this->m_edit->PushHistory();
      g_windowMgr.SetFocus(this->m_edit);
      if (std::strlen(text) == 0) {
        break;
      }

      if (g_serviceType == ServiceAmerica && !g_session.ValidateCharacterName(text)) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ENGLISHONLY)), 0xFF, 0, 0, 0);
        break;
      }

      if (this->m_target.size() != 0 && text[0] != '/') {
        if (this->m_edit->links.size() != 0) {
          g_windowMgr.SetChatInputText(this->m_edit->LinkedText().c_str());
        } else if (this->m_edit->itemTags != nullptr) {
          g_windowMgr.SetChatInputText(this->m_edit->itemTags->linkedText.c_str());
        } else {
          g_windowMgr.SetChatInputText(text);
        }

        modeMgr.currentMode->SendMsg(MM_WHISPERMSG, reinterpret_cast<std::intptr_t>(this->m_target.c_str()), 0, 0, 0);
        break;
      }

      if (g_session.ProcessEmotionShortcut(text) != 0) {
        break;
      }

      std::string parts[3];
      int talkType;
      const int offset = g_session.GetTalkType(text, &talkType, parts);
      if (offset != -1) {
        g_windowMgr.SetChatInputText(&text[offset]);
      }

      if (talkType == TT_EX_EXIT_CHAT_ROOM) {
        g_windowMgr.Schedule(this);
      } else if (talkType == TT_EX_SAVE_CHAT) {
        this->WriteChatToFile();
      } else {
        modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, talkType, reinterpret_cast<std::intptr_t>(parts), 0, 0);
      }
      break;
    }
    case ID_CLOSE:
      g_windowMgr.Schedule(this);
      break;
    }
    break;
  case UM_MENU_SELECTED:
    if (this->m_menuItems[a].value == 11) {
      this->WriteChatToFile();
    }
    break;
  case UM_MAKEMENU: {
    this->m_menuItems.erase(this->m_menuItems.begin(), this->m_menuItems.end());
    if (g_windowMgr.menuWnd != nullptr) {
      g_windowMgr.CloseWindow(WID_MENUWND);
    }

    this->m_menuItems.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_WRITE_CHAT_TO_FILE)).c_str(), 11));
    if (!g_windowMgr.IsFriend(this->m_target.c_str()) && g_serviceMode != ServerInstantEvent) {
      this->m_menuItems.push_back(MiniPartyInfoEntry(std::string(LookupMessage(MSI_ADD_TO_FRIEND_CHAR_LIST)).c_str(), 21));
    }

    modeMgr.currentMode->SendMsg(MM_INITWHISPERMENU, reinterpret_cast<std::intptr_t>(this->m_target.c_str()), 0, 0, 0);
    if (this->m_menuItems.empty()) {
      break;
    }

    UIWindow* menu = g_windowMgr.EnsureWindow(WID_MENUWND);
    for (unsigned index = 0; index < this->m_menuItems.size(); ++index) {
      menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(this->m_menuItems[index].text.c_str()), 0, 0, 0);
    }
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
    break;
  }
  case UM_ADDCHAT: {
    char* line = reinterpret_cast<char*>(a);
    if (g_forbiddenWords.Contains(line) == true) {
      std::string masked("");
      g_forbiddenWords.Mask(line, &masked);
    }

    const int color = b != 0x7800 ? 0xE8DDB6 : 0xFFFF;
    if (_mbsstr(reinterpret_cast<const unsigned char*>(line), reinterpret_cast<const unsigned char*>(s_partyItemLinkOpen.c_str()))) {
      this->m_chatHistory->AddText(line, color, nullptr);
    } else {
      this->m_chatHistory->AddTextWrapped(line, color, nullptr);
    }
    this->m_chatHistory->AddLinkRecord(line, color, "");
    break;
  }
  case UM_PAGEUPPUSH:
    if (this->m_chatHistory->verticalOverflow != 0) {
      this->m_chatHistory->SendMsg(nullptr, UM_SCROLLVERTPAGEUP, 0, 0, 0, 0);
    }
    break;
  case UM_PAGEDOWNPUSH:
    if (this->m_chatHistory->verticalOverflow != 0) {
      this->m_chatHistory->SendMsg(nullptr, UM_SCROLLVERTPAGEDOWN, 0, 0, 0, 0);
    }
    break;
  case UM_RESIZE:
    if (a == 7) {
      int width = b <= 512 ? static_cast<int>(b) : 512;
      int height = c <= 384 ? static_cast<int>(c) : 384;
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
        this->m_resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
        this->m_edit->Resize(this->geometry.width - 30, 16);
        this->m_edit->Move(3, this->geometry.height - 18);
        this->m_chatHistory->Resize(this->geometry.width - 2, this->geometry.height - 38, true);
        this->m_chatHistory->Move(1, 17);
        this->m_closeButton->Move(this->geometry.width - 14, 3);
      }
      g_windowMgr.StoreSnapRectangle(this);
    }
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

// OFFSET: 0x0090B080
// FUNCTION: fn_12419
void UIWhisperWnd::WriteChatToFile() {
  char path[2048];
  int index = 0;
  std::sprintf(path, "%s\\Whisper", g_applicationDirectory);
  if (_access(path, 0) != 0 && _mkdir(path) != 0) {
    return;
  }

  std::string name(this->m_target);
  for (std::size_t i = 0; i < name.size(); ++i) {
    const char c = name[i];
    if (c == '\\' || c == '/' || c == ':' || c == '*' || c == '?' || c == '"' || c == '<' || c == '>' || c == '|') {
      name[i] = '_';
    }
  }

  std::sprintf(path, "%s\\Whisper\\%s.txt", g_applicationDirectory, name.c_str());
  while (_access(path, 0) == 0) {
    ++index;
    std::sprintf(path, "%s\\Whisper\\%s%03d.txt", g_applicationDirectory, name.c_str(), index);
  }

  if (this->m_chatHistory->SaveChatLog(path)) {
    std::string message(path);
    message += " is Saved.";
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message.c_str()), 0xFF00, 0, 0, 0);
  }
}

// OFFSET: 0x0090C350
// FUNCTION: fn_12443
int UISecondPasswordInputWnd::FindKeypadDigit(unsigned int target) {
  constexpr int digitCount = sizeof(this->m_digits) / sizeof(this->m_digits[0]);
  for (int i = 0; i < digitCount; ++i) {
    if (this->m_digits[i] == target) {
      return i;
    }
  }
  return -1;
}

// OFFSET: 0x0090C380
// FUNCTION: fn_12444
void UISecondPasswordInputWnd::DisableButtons() {
  constexpr int keypadButtonCount = sizeof(this->keypadButtons) / sizeof(this->keypadButtons[0]);
  for (int i = 0; i < keypadButtonCount; ++i) {
    UIButton* button = this->keypadButtons[i];
    button->SetDisabled(1);
    button->Invalidate();
  }
  constexpr int actionButtonCount = sizeof(this->actionButtons) / sizeof(this->actionButtons[0]);
  for (int i = 0; i < actionButtonCount; ++i) {
    UIButton* button = this->actionButtons[i];
    button->SetDisabled(1);
    button->Invalidate();
  }
}

// OFFSET: 0x0090C8C0
// FUNCTION: fn_12450
__declspec(noinline) std::vector<unsigned char> MakeFramedMessage(std::uint16_t type, const std::vector<unsigned char>& body) {
  std::vector<unsigned char> message(body.size() + sizeof(ReplayTaggedRecordHeader), 0);
  ReplayTaggedRecordHeader* header = reinterpret_cast<ReplayTaggedRecordHeader*>(message.data());
  header->id = type;
  header->bytes = static_cast<std::uint32_t>(body.size());
  if (body.size() != 0) {
    std::memcpy(message.data() + sizeof(ReplayTaggedRecordHeader), body.data(), body.size());
  }
  return message;
}

// OFFSET: 0x00901370
// FUNCTION: fn_12373
int UIQuitWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (message != UM_COMMAND) {
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  switch (argument1) {
  case ID_RESTART:
    mode->SendMsg(MM_RESTART, 1, 0, 0, 0);
    g_windowMgr.CloseWindow(WID_QUITWND);
    break;
  case ID_EXIT:
    mode->SendMsg(MM_QUIT_GAME, 0, 0, 0, 0);
    g_windowMgr.CloseWindow(WID_QUITWND);
    break;
  case ID_CANCEL:
    g_windowMgr.CloseWindow(WID_QUITWND);
    break;
  }

  return 0;
}

// OFFSET: 0x009013F0
// FUNCTION: fn_12374
int UIRestartWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  switch (message) {
  case UM_COMMAND:
    switch (argument1) {
    case ID_TO_CHARACTER_SELECT:
      mode->SendMsg(MM_RESTART, 1, 0, 0, 0);
      g_windowMgr.CloseWindow(WID_RESTARTWND);
      g_windowMgr.CloseWindow(WID_ROULLETTEWND);
      break;
    case ID_RESTART:
      mode->SendMsg(MM_RESTART, 0, 0, 0, 0);
      g_windowMgr.CloseWindow(WID_RESTARTWND);
      break;
    case ID_QUIT:
      g_windowMgr.CloseWindow(WID_RESTARTWND);
      mode->SendMsg(MM_QUIT_GAME, 0, 0, 0, 0);
      break;
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_RESTARTWND);
      break;
    }
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
  return 0;
}

// OFFSET: 0x00909830
// FUNCTION: fn_12392
int UInCash_CallWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (message != UM_COMMAND) {
    return UIWindow::SendMsg(sender, message, a, b, c, d);
  }

  if (a == ID_STATUS) {
    if (g_session.m_launchPassCommandLine) {
      g_modeMgr.GetGameMode()->SendMsg(MM_STOVE_AUTHENTICATION, STOVE_OPERATION_TERMS_AGREEMENT, 0, 0, 0);
      return 0;
    }
    g_modeMgr.GetGameMode()->SendMsg(MM_REQUEST_CASH_SHOP, 0, 0, 0, 0);
  }
  return 0;
}

// OFFSET: 0x009098A0
// FUNCTION: fn_12393
void UIEquipWnd::UpdateCharacterView(int reset) {
  CMode* mode = g_modeMgr.currentMode;
  if (!reset && g_session.cartType > 0) {
    mode->SendMsg(MM_REQ_CARTOFF, UNINSTALLATION_CART, 0, 0, 0);
    return;
  }

  int view = 0;
  if (HasFalcon(g_session.m_jobFlags)) {
    view = 5;
  } else if (IsRidingPeco(g_session.m_jobFlags)) {
    view = 4;
  } else if (IsRidingMadogear(g_session.m_jobFlags)) {
    view = 3;
  } else if (IsRidingGreenDragon(g_session.m_jobFlags) || IsRidingBrownDragon(g_session.m_jobFlags) || IsRidingGrayDragon(g_session.m_jobFlags) ||
             IsRidingBlueDragon(g_session.m_jobFlags) || IsRidingRedDragon(g_session.m_jobFlags)) {
    view = 1;
  }
  mode->SendMsg(MM_REQ_CARTOFF, view, 0, 0, 0);
}

// OFFSET: 0x009099A0
// FUNCTION: fn_52371
void UIComboBoxIDWnd::SetOwner(UIWindow* owner) {
  if (owner) {
    this->m_owner = owner;
  }
}

// OFFSET: 0x009099C0
// FUNCTION: fn_12394
void UIComboBoxWnd::SetOwner(UIWindow* owner) {
  if (owner) {
    this->m_owner = owner;
  }
}

// OFFSET: 0x00909C80
// FUNCTION: fn_12396
void __stdcall Nullsub314(int, int, int) {
}

// OFFSET: 0x00909C90
// FUNCTION: fn_12397
void UIWaitWnd::SetMessage(const char* text, int, int) {
  this->m_textViewer->Clear();
  this->m_textViewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text), 38, 0, 0);
}

// OFFSET: 0x00909CE0
// FUNCTION: fn_12399
bool UINotifyItemObtainWnd::CanHitTest() {
  return false;
}

// OFFSET: 0x00909CF0
// FUNCTION: fn_12400
int CTipOfTheDay::Size() {
  if (this->m_bTryLoading == false) {
    this->Load();
  }

  return static_cast<int>(this->m_tipList.size());
}

// OFFSET: 0x00909DF0
// FUNCTION: fn_12402
void UIChooseWnd::StoreInfo() {
  if (this->m_placement) {
    this->m_placement->width = this->geometry.width;
    this->m_placement->height = this->geometry.height;
    this->m_placement->x = this->geometry.x;
    this->m_placement->y = this->geometry.y;
  }
}

// OFFSET: 0x00909E30
// FUNCTION: fn_12403
void UICombinedCardItemCollectionWnd::StoreInfo() {
  if (this->m_cardPlacement) {
    this->m_cardPlacement->x = this->geometry.x;
    this->m_cardPlacement->y = this->geometry.y;
    this->m_cardPlacement->width = this->geometry.width;
    this->m_cardPlacement->height = this->geometry.height;
  }
}

// OFFSET: 0x00909E70
// FUNCTION: fn_12404
void UIEquipWnd::StoreInfo() {
  if (this->m_placement) {
    this->m_placement->width = this->geometry.width;
    this->m_placement->height = this->geometry.height;
    this->m_placement->x = this->geometry.x;
    this->m_placement->y = this->geometry.y;
    this->m_placement->contentHeight = this->m_restoreHeight;
  }
}

// OFFSET: 0x00909F00
// FUNCTION: fn_12406
void UIItemCollectionWnd::StoreInfo() {
  if (this->m_placement) {
    this->m_placement->x = this->geometry.x;
    this->m_placement->y = this->geometry.y;
    this->m_placement->width = this->geometry.width;
    this->m_placement->height = this->geometry.height;
  }
}

// OFFSET: 0x00909F40
// FUNCTION: fn_12407
void UIItemCompositionWnd::StoreInfo() {
  if (this->m_compositionPlacement) {
    this->m_compositionPlacement->width = this->geometry.width;
    this->m_compositionPlacement->height = this->geometry.height;
    this->m_compositionPlacement->x = this->geometry.x;
    this->m_compositionPlacement->y = this->geometry.y;
  }
}

// OFFSET: 0x00909F80
// FUNCTION: fn_12408
void UIItemIdentifyWnd::StoreInfo() {
  if (this->m_placement) {
    this->m_placement->width = this->geometry.width;
    this->m_placement->height = this->geometry.height;
    this->m_placement->x = this->geometry.x;
    this->m_placement->y = this->geometry.y;
  }
}

// OFFSET: 0x00909FC0
// FUNCTION: fn_12409
void UIItemParamChangeDisplayWnd::StoreInfo() {
  if (this->m_placement) {
    this->m_placement->x = this->geometry.x;
    this->m_placement->y = this->geometry.y;
    this->m_placement->width = this->geometry.width;
    this->m_placement->height = this->geometry.height;
  }
}

// OFFSET: 0x0090A000
// FUNCTION: fn_12410
void UIPartySettingWnd::StoreInfo() {
  if (this->m_placement) {
    this->m_placement->x = this->geometry.x;
    this->m_placement->y = this->geometry.y;
    this->m_placement->width = this->geometry.width;
    this->m_placement->height = this->geometry.height;
  }
}

// OFFSET: 0x0090A040
// FUNCTION: fn_12411
void UISayDialogWnd::StoreInfo() {
  if (this->m_placement) {
    this->m_placement->width = this->geometry.width;
    this->m_placement->height = this->geometry.height;
    this->m_placement->x = this->geometry.x;
    this->m_placement->y = this->geometry.y;
  }
}

// OFFSET: 0x0090A180
// FUNCTION: fn_12414
void UInCashWnd::StoreInfo() {
  if (this->m_placement) {
    this->m_placement->width = this->geometry.width;
    this->m_placement->height = this->geometry.height;
    this->m_placement->x = this->geometry.x;
    this->m_placement->y = this->geometry.y;
  }
}

// OFFSET: 0x00901520
// FUNCTION: fn_12375
int UISayDialogWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (g_windowMgr.rodexComposeWnd) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RODEX_CHOOSEWND_FAILED)), 0x64FFFF, 0, 0, 0);
    return 0;
  }

  switch (message) {
  case UM_SET_TARGET:
    this->m_responseMessage = static_cast<int>(a);
    break;
  case UM_SETINFO:
    this->m_placement = reinterpret_cast<SayDialogWndInfo*>(a);
    if (!this->m_placement->IsValid()) {
      this->m_placement->Reset();
    }
    this->Move(this->m_placement->x, this->m_placement->y);
    break;
  case UM_UPPUSH:
    this->m_viewer->SendMsg(nullptr, UM_UPPUSH, 0, 0, 0, 0);
    break;
  case UM_DOWNPUSH:
    this->m_viewer->SendMsg(nullptr, UM_DOWNPUSH, 0, 0, 0, 0);
    break;
  case UM_COMMAND: {
    this->RecordResponse(static_cast<int>(a), b, c, this->m_responseMessage);
    if (g_replayAnimationScaling != 0) {
      this->m_responseMessage = static_cast<int>(d);
    }
    switch (a) {
    case ID_NEXT: {
      const DWORD tick = GetTickCount();
      if (tick - g_session.m_itemSendTick < 300) {
        break;
      }
      g_session.m_itemSendTick = tick;
      g_modeMgr.currentMode->SendMsg(this->m_responseMessage, this->m_responseId, 218, 0, 0);
      this->m_responsePending = 1;
      this->SendMsg(nullptr, UM_DISABLENEXTBUTTON, 0, 0, 0, 0);
      break;
    }
    case ID_NO_DEFAULT_PUSH:
      break;
    default:
      g_modeMgr.currentMode->SendMsg(this->m_responseMessage, this->m_responseId, static_cast<int>(a), 0, 0);
      break;
    }
    break;
  }
  case UM_SETSAYDIALOG:
    if (a != 0) {
      if (this->m_responsePending != 0) {
        this->m_viewer->Clear();
        this->m_responsePending = 0;
      }
      this->m_viewer->SendMsg(nullptr, UM_SETTEXT, a, c, 1, 0);
    }
    this->m_responseId = static_cast<int>(b);
    break;
  case UM_ENABLENEXTBUTTON:
    this->m_message0 = ID_NEXT;
    this->m_responseMessage = 22;
    this->SendMsg(nullptr, UM_ADD_BUTTON, ID_NEXT, reinterpret_cast<std::intptr_t>("btn_next"), 0, 0);
    this->Invalidate();
    break;
  case UM_ENABLECLOSEBUTTON:
    this->m_message0 = ID_CLOSE;
    this->m_responseMessage = 89;
    this->SendMsg(nullptr, UM_ADD_BUTTON, ID_NEXT, reinterpret_cast<std::intptr_t>("btn_close"), 0, 0);
    this->Invalidate();
    break;
  case UM_ADD_BUTTON: {
    const std::string prefix("유저인터페이스\\");
    UIBitmapButton* button = new UIBitmapButton();
    const char* name = reinterpret_cast<const char*>(b);
    button->SetBitmap((prefix + name + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + name + "_a.bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + name + "_b.bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(this->ButtonX(button), this->geometry.height - 24);
    button->SetId(static_cast<int>(a));
    this->AddChild(button);
    this->m_buttons.push_back(button);
    break;
  }
  case UM_DISABLENEXTBUTTON:
    this->m_message0 = ID_NO_DEFAULT_PUSH;
    this->SendMsg(nullptr, UM_DELETE_BUTTON, ID_NEXT, 0, 0, 0);
    this->Invalidate();
    break;
  case UM_DELETE_BUTTON:
    for (auto it = this->m_buttons.begin(); it != this->m_buttons.end(); ++it) {
      if ((*it)->geometry.id == a) {
        (*it)->Move(-100, -100);
        g_windowMgr.Schedule(*it);
        this->m_buttons.erase(it);
        break;
      }
    }
    break;
  case UM_REPLAY_FRAMED_DATA: {
    const unsigned char* records = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    std::memcpy(&header, records, sizeof(header));
    unsigned int position = sizeof(header);
    if (REPLAY_CHUNK_SAY_DIALOG_BEGIN != header.id) {
      break;
    }
    bool scanning = true;
    while (scanning && static_cast<unsigned int>(b) > position) {
      std::memcpy(&header, records + position, sizeof(header));
      position += sizeof(header);
      switch (header.id) {
      case REPLAY_CHUNK_SAY_DIALOG_END:
        scanning = false;
        break;
      case REPLAY_CHUNK_SAY_DIALOG_TEXT: {
        char text[260];
        std::memset(text, 0, sizeof(text));
        std::memcpy(text, records + position, header.bytes);
        position += header.bytes;
        this->SendMsg(nullptr, UM_SETSAYDIALOG, reinterpret_cast<std::intptr_t>(text), 0, 0, 0);
        break;
      }
      case REPLAY_CHUNK_SAY_DIALOG_RESPONSE_PENDING:
        std::memcpy(&this->m_responsePending, records + position, header.bytes);
        position += header.bytes;
        break;
      default:
        position += header.bytes;
        break;
      }
    }
    break;
  }
  case UM_CLEAR_ITEM:
    this->m_viewer->Clear();
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

// OFFSET: 0x008C6AE0
// FUNCTION: fn_11919
std::int64_t MaxInt64(const std::int64_t& first, const int& second) {
  return std::max(first, static_cast<std::int64_t>(second));
}

// OFFSET: 0x008FAF50
// FUNCTION: fn_12344
int UIExchangeWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_SET_EXCHANGE_CHAR_NAME:
    this->partnerName = reinterpret_cast<const char*>(a);
    this->partnerId = static_cast<int>(b);
    this->partnerLevel = static_cast<short>(c);
    break;
  case UM_MYDRAGCLOSED:
    this->isLocalTrader = 1;
    this->CancelInput();
    this->LayoutButtons();
    break;
  case UM_OTHERDRAGCLOSED:
    this->localConfirmed = 1;
    this->CancelInput();
    this->LayoutButtons();
    break;
  case UM_COMMAND: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    switch (a) {
    case ID_CHECK:
      this->takeScreenshot = b != 0;
      break;
    case ID_OK:
      if (this->remoteConfirmed != 0) {
        break;
      }
      if (this->zenyEdit) {
        char text[24];
        std::sprintf(text, "%s ", this->zenyEdit->Text());
        if (!g_session.IsNumberWithCommas(text)) {
          g_windowMgr.Confirm(LookupMessage(MSI_CAN_INPUT_NUMBER_ONLY), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
          break;
        }

        std::int64_t zeny = _atoi64(text);
        zeny = std::min<std::int64_t>(zeny, 0x7FFFFFFF);
        zeny = MaxInt64(zeny, 0);
        int amount = static_cast<int>(zeny);
        if (amount < 0) {
          amount = 0;
        }
        if (amount > g_session.m_zeny) {
          amount = g_session.m_zeny;
        }
        mode->SendMsg(MM_ADD_EXCHANGE_ITEM, 0, g_session.exchangeMoney + amount, 0, 0);
        this->CancelInput();
      }
      mode->SendMsg(MM_CONCLUDE_EXCHANGE_ITEM, 0, 0, 0, 0);
      this->remoteConfirmed = 1;
      break;
    case ID_EXCHANGE:
      if (this->localAccepted != 0) {
        break;
      }
      if (this->takeScreenshot) {
        const std::string text = FormatOwnedString(LookupMessage(MSI_SCREENSHOT_FOR_EXCHANGE_CHARNAME), this->partnerName.c_str());
        g_modeMgr.currentMode->SendMsg(MM_SCREENSHOT, reinterpret_cast<int>(text.c_str()), 0, 0, 0);
      }
      mode->SendMsg(MM_EXEC_EXCHANGE_ITEM, 0, 0, 0, 0);
      this->localAccepted = 1;
      this->LayoutButtons();
      break;
    case ID_CANCEL:
      if (this->remoteAccepted != 0) {
        break;
      }
      mode->SendMsg(MM_CANCEL_EXCHANGE_ITEM, 0, 0, 0, 0);
      this->remoteAccepted = 1;
      break;
    case ID_RIGHT: {
      if (!this->zenyEdit) {
        break;
      }
      int amount = std::atoi(this->zenyEdit->Text());
      if (amount < 0) {
        amount = 0;
      }
      if (amount > g_session.m_zeny) {
        amount = g_session.m_zeny;
      }
      mode->SendMsg(MM_ADD_EXCHANGE_ITEM, 0, g_session.exchangeMoney + amount, 0, 0);
      this->CancelInput();
      break;
    }
    }
    break;
  }
  case UM_REFRESHITEM:
    this->m_myItems.erase(this->m_myItems.begin(), this->m_myItems.end());
    this->m_otherItems.erase(this->m_otherItems.begin(), this->m_otherItems.end());
    for (int index = 0; index < 10; ++index) {
      ITEM_INFO item = g_session.GetExchangeItem(index);
      if (item.quantity != 0) {
        this->m_myItems.push_back(item);
      }
      ITEM_INFO slot = g_session.GetItemSlot(index);
      if (slot.quantity != 0) {
        this->m_otherItems.push_back(slot);
      }
    }
    this->Invalidate();
    break;
  case UM_DROP: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    mode->SendMsg(MM_ADD_EXCHANGE_ITEM, mode->drag.id, mode->drag.quantity, 0, 0);
    mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
    break;
  }
  case UM_REPLAY_FRAMED_DATA: {
    const unsigned char* records = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header{};
    std::memcpy(&header, records, sizeof(header));
    unsigned int position = sizeof(header);
    if (REPLAY_CHUNK_EXCHANGE_BEGIN != header.id) {
      break;
    }
    int number = 0;
    short level = 0;
    bool scanning = true;
    while (scanning && static_cast<unsigned int>(b) > position) {
      std::memcpy(&header, records + position, sizeof(header));
      position += sizeof(header);
      switch (header.id) {
      case REPLAY_CHUNK_EXCHANGE_PARTNER_ID:
        std::memcpy(&number, records + position, header.bytes);
        position += header.bytes;
        break;
      case REPLAY_CHUNK_EXCHANGE_PARTNER_LEVEL:
        std::memcpy(&level, records + position, header.bytes);
        position += header.bytes;
        break;
      case REPLAY_CHUNK_EXCHANGE_PARTNER_NAME: {
        char name[260];
        std::memset(name, 0, sizeof(name));
        std::memcpy(name, records + position, header.bytes);
        position += header.bytes;
        this->SendMsg(nullptr, UM_SET_EXCHANGE_CHAR_NAME, reinterpret_cast<std::intptr_t>(name), number, level, 0);
        break;
      }
      case REPLAY_CHUNK_EXCHANGE_IS_LOCAL_TRADER:
        std::memcpy(&this->isLocalTrader, records + position, header.bytes);
        position += header.bytes;
        if (this->isLocalTrader != 0) {
          this->SendMsg(nullptr, UM_MYDRAGCLOSED, 0, 0, 0, 0);
        }
        break;
      case REPLAY_CHUNK_EXCHANGE_LOCAL_CONFIRMED:
        std::memcpy(&this->localConfirmed, records + position, header.bytes);
        position += header.bytes;
        if (this->localConfirmed != 0) {
          this->SendMsg(nullptr, UM_OTHERDRAGCLOSED, 0, 0, 0, 0);
        }
        break;
      case REPLAY_CHUNK_EXCHANGE_REMOTE_CONFIRMED:
        std::memcpy(&this->remoteConfirmed, records + position, header.bytes);
        position += header.bytes;
        if (this->remoteConfirmed != 0) {
          this->SendMsg(nullptr, UM_COMMAND, ID_OK, 0, 0, 0);
        }
        break;
      case REPLAY_CHUNK_EXCHANGE_LOCAL_ACCEPTED:
        std::memcpy(&this->localAccepted, records + position, header.bytes);
        position += header.bytes;
        if (this->localAccepted != 0) {
          this->SendMsg(nullptr, UM_COMMAND, ID_EXCHANGE, 0, 0, 0);
        }
        break;
      case REPLAY_CHUNK_EXCHANGE_REMOTE_ACCEPTED:
        std::memcpy(&this->remoteAccepted, records + position, header.bytes);
        position += header.bytes;
        if (this->remoteAccepted != 0) {
          this->SendMsg(nullptr, UM_COMMAND, ID_CANCEL, 0, 0, 0);
        }
        break;
      case REPLAY_CHUNK_EXCHANGE_END:
        this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
        scanning = false;
        break;
      default:
        position += header.bytes;
        break;
      }
    }
    break;
  }
  case UM_SCROLLVERT:
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }

  return 0;
}

// OFFSET: 0x008FB850
// FUNCTION: fn_12345
int UIGraffiStrboxWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    switch (a) {
    case ID_OK: {
      TalkboxTrapRequest request;
      request.target.skillId = this->target.skillId;
      request.target.cellX = this->target.cellX;
      request.target.cellY = this->target.cellY;
      request.target.skillLevel = this->target.skillLevel;
      request.text = this->edit->Text();
      g_modeMgr.GetGameMode()->SendMsg(MM_USE_SKILL_TOGROUND_WITH_TALKBOX, reinterpret_cast<int>(&request), 0, 0, 0);
    }
      [[fallthrough]];
    case ID_CANCEL:
      g_windowMgr.Schedule(this);
      break;
    }
    return 0;
  case UM_SET_SKILL_INFO: {
    const auto* target = reinterpret_cast<const TalkboxTrapTarget*>(a);
    this->target.skillId = target->skillId;
    this->target.cellX = target->cellX;
    this->target.cellY = target->cellY;
    this->target.skillLevel = target->skillLevel;
    return 0;
  }
  }

  return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
}

// OFFSET: 0x008E4380
// FUNCTION: fn_12185
void UINotifyItemObtainWnd::OnCreate(int, int) {
}

// OFFSET: 0x008E7120
// FUNCTION: fn_12193
void UIPetTamingDeceiveWnd::OnCreate(int, int) {
}

// OFFSET: 0x0090AE30
// FUNCTION: fn_45763
inline void UITipboxWnd::UpdateBlinkingAnimations() {
  for (unsigned int i = 0; i < this->m_animations.size(); ++i) {
    if (this->m_animations[i].blink != 0 && this->m_frameTime - this->m_animations[i].blinkStart >= 500) {
      this->m_animations[i].visible = true;
      if (this->m_frameTime - this->m_animations[i].blinkStart >= 1000) {
        this->m_animations[i].visible = false;
        this->m_animations[i].blinkStart = this->m_frameTime;
      }
    }
  }
}

// OFFSET: 0x008DB040
// FUNCTION: fn_45764
inline void UITipboxWnd::UpdateMovingAnimations() {
  for (unsigned int i = 0; i < this->m_animations.size(); ++i) {
    if (this->m_animations[i].fromX != this->m_animations[i].toX || this->m_animations[i].fromY != this->m_animations[i].toY) {
      const std::uint32_t frameTime = this->m_frameTime;
      const std::uint32_t elapsed = timeGetTime() - frameTime;
      const std::uint32_t running = frameTime - this->m_animations[i].moveStart;
      const float duration = this->m_animations[i].duration;
      const float step = static_cast<float>(elapsed) * 0.001f;
      if (static_cast<float>(running) >= duration * 1000.0f) {
        this->m_animations[i].x = static_cast<float>(this->m_animations[i].fromX);
        this->m_animations[i].y = static_cast<float>(this->m_animations[i].fromY);
        this->m_animations[i].moveStart = this->m_frameTime;
      } else {
        this->m_animations[i].x += static_cast<float>(this->m_animations[i].toX - this->m_animations[i].fromX) * step / duration;
        this->m_animations[i].y += static_cast<float>(this->m_animations[i].toY - this->m_animations[i].fromY) * step / duration;
      }
    }
  }
}

// OFFSET: 0x008D3230
// FUNCTION: fn_12100
void UITipboxWnd::UpdateAnimations() {
  this->UpdateBlinkingAnimations();
  this->UpdateMovingAnimations();
}

// OFFSET: 0x008D3430
// FUNCTION: fn_12101
bool UITipboxWnd::BuildAnimations() {
  CTipBoxMgr* manager = g_itemTagOwner;
  this->m_animations.clear();
  this->m_dots.clear();
  if (manager->m_currentEntry.images.empty()) {
    return false;
  }

  for (unsigned int i = 0; i < manager->m_currentEntry.images.size(); ++i) {
    if (manager->m_currentEntry.images[i].kind == TIP_BOX_ANIMATION_DOT_TRAIL) {
      const TipBoxImage& image = manager->m_currentEntry.images[i];
      const float dx = static_cast<float>(image.toX - image.fromX);
      const float dy = static_cast<float>(image.toY - image.fromY);
      int count = 5;
      if (image.duration != 0.0f) {
        count = static_cast<int>(image.duration);
      }

      for (int step = 0; step < count; ++step) {
        TipBoxDot dot;
        const float position = static_cast<float>(step);
        dot.x = position * dx / static_cast<float>(count) + static_cast<float>(manager->m_currentEntry.images[i].fromX);
        dot.y = position * dy / static_cast<float>(count) + static_cast<float>(manager->m_currentEntry.images[i].fromY);
        dot.visible = false;
        this->m_dots.push_back(dot);
      }
    } else {
      TipBoxAnimation animation;
      animation.kind = manager->m_currentEntry.images[i].kind;
      animation.x = static_cast<float>(manager->m_currentEntry.images[i].fromX);
      animation.y = static_cast<float>(manager->m_currentEntry.images[i].fromY);
      animation.moveStart = timeGetTime();
      animation.blink = manager->m_currentEntry.images[i].blink;
      animation.blinkStart = timeGetTime();
      animation.fromX = manager->m_currentEntry.images[i].fromX;
      animation.fromY = manager->m_currentEntry.images[i].fromY;
      animation.toX = manager->m_currentEntry.images[i].toX;
      animation.toY = manager->m_currentEntry.images[i].toY;
      animation.duration = manager->m_currentEntry.images[i].duration;
      animation.visible = true;
      this->m_animations.push_back(animation);
    }
  }

  this->m_buildTime = timeGetTime();
  return true;
}

// OFFSET: 0x008D36C0
// FUNCTION: fn_12102
void UIStatusWnd::ValidatePlacement() {
  if (!this->m_info->IsValid()) {
    this->m_info->Reset();
    this->m_expandedHeight = this->m_info->expandedHeight;
    if (this->geometry.height != 17) {
      this->Resize(this->geometry.width, this->m_expandedHeight);
    }
  }

  this->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
}

// OFFSET: 0x008FEAA0
// FUNCTION: fn_12354
int UILoadingWnd::SendMsg(UIWindow*, int message, std::intptr_t argument1, std::intptr_t, std::intptr_t, std::intptr_t) {
  if (message == UM_LOADINGPERCENT) {
    char text[100];
    std::sprintf(text, "Loading %d %s", static_cast<int>(argument1), "%");
    this->m_progressBar->SetValue(static_cast<float>(argument1));
  }
  return 0;
}

// OFFSET: 0x008CED00
// FUNCTION: fn_12071
int UINpcTextEditDialogWnd::MeasureText(const std::string& text, const unsigned& bytes) {
  return this->TextWidth(text.c_str(), bytes, 0, 12, 0, 0);
}

// OFFSET: 0x008E8390
// FUNCTION: fn_12197
void UISayDialogWnd::OnCreate(int width, int height) {
  this->m_viewer = new UITagTextViewer();
  this->m_viewer->SetSize(width - 20, height - 40);
  UITagTextViewer* viewer = this->m_viewer;
  viewer->m_backgroundColor = 0xFFF2F2F2;
  viewer->Invalidate();
  this->m_viewer->m_textWidth = width - 65;
  this->m_viewer->Move(10, 10);
  this->AddChild(this->m_viewer);
  this->m_responseId = 0;
  this->m_message0 = ID_NO_DEFAULT_PUSH;
  this->m_responsePending = 0;
}

// OFFSET: 0x008FF810
// FUNCTION: fn_12359
int UIMonsterDisplayWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_COMMAND: {
    if (argument1 == ID_CLOSE) {
      g_windowMgr.CloseWindow(WID_MONSTERDISPLAYWND);
    }
    return 0;
  }
  case UM_CARDITEMILLUSTRATE: {
    this->m_name = reinterpret_cast<const char*>(argument1);
    this->Invalidate();
    g_windowMgr.Promote(this);
    return 0;
  }
  }

  return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x008FFBA0
// FUNCTION: fn_12362
int UINotifyJobLevelUpWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (message != UM_COMMAND) {
    return UIWindow::SendMsg(sender, message, a, b, c, d);
  }
  if (a == ID_STATUS) {
    g_windowMgr.Promote(g_windowMgr.EnsureWindow(WID_SKILLLISTWND));
  }
  return 0;
}

// OFFSET: 0x008E0A20
// FUNCTION: fn_12173
void UIExchangeWnd::OnCreate(int, int) {
  this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  this->isLocalTrader = 0;
  this->localConfirmed = 0;
  this->remoteConfirmed = 0;
  this->localAccepted = 0;
  this->remoteAccepted = 0;

  const int ids[3] = {ID_OK, ID_EXCHANGE, ID_CANCEL};
  const char* const names[3] = {"ok", "exchange", "cancel"};
  const std::string path("유저인터페이스\\btn_");
  int x[3] = {3, 260, 510};
  int y[3];
  y[0] = this->isLocalTrader * 120;
  y[1] = this->isLocalTrader != 0 && this->localConfirmed != 0 && this->localAccepted == 0 ? 0 : 120;
  y[2] = 0;

  constexpr int buttonCount = sizeof(names) / sizeof(names[0]);
  for (int index = 0; index < buttonCount; ++index) {
    this->m_buttons[index] = new UIBitmapButton();
    this->m_buttons[index]->SetBitmap((path + names[index] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    this->m_buttons[index]->SetBitmap((path + names[index] + "_a.bmp").c_str(), BUTTON_STATE_HOVER, 0);
    this->m_buttons[index]->SetBitmap((path + names[index] + "_b.bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    this->m_buttons[index]->SetSize(this->m_buttons[index]->BitmapWidth(), this->m_buttons[index]->BitmapHeight());
    this->m_buttons[index]->Move(x[index], this->geometry.height - 23 + y[index]);
    this->m_buttons[index]->SetId(ids[index]);
    this->AddChild(this->m_buttons[index]);
  }

  this->zenyEdit = new UIEditCtrl();
  this->zenyEdit->SetSize(88, 16);
  this->zenyEdit->Move(145, 330);
  this->zenyEdit->maximum = 13;
  this->zenyEdit->Background(0xE8, 0xE8, 0xE8);
  this->zenyEdit->SetText("0");
  this->AddChild(this->zenyEdit);
  g_windowMgr.SetFocus(this->zenyEdit);
  this->zenyEdit->SelectAll();

  this->screenshotCheckBox = new UICheckBox();
  this->screenshotCheckBox->SetSize(48, 12);
  this->screenshotCheckBox->SetBitmaps("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp");
  this->screenshotCheckBox->Move(105, this->geometry.height - 19);
  this->screenshotCheckBox->SetChecked(this->takeScreenshot);
  this->AddChild(this->screenshotCheckBox);

  this->m_message0 = ID_NO_DEFAULT_PUSH;
}

// OFFSET: 0x008DE400
// FUNCTION: fn_12167
void UIComboBoxIDWnd::OnCreate(int width, int height) {
  this->m_list = new UIComboBoxID();
  this->m_list->Configure(0, 0, width, height, 1);
  this->AddChild(this->m_list);
}

// OFFSET: 0x008D9F20
// FUNCTION: fn_12139
bool UIEquipWnd::IsEquipViewHidden() const {
  if (g_session.cartType > 0 || HasFalcon(g_session.m_jobFlags) || IsRidingPeco(g_session.m_jobFlags) || IsRidingGreenDragon(g_session.m_jobFlags) ||
    IsRidingBrownDragon(g_session.m_jobFlags) || IsRidingGrayDragon(g_session.m_jobFlags) || IsRidingBlueDragon(g_session.m_jobFlags) ||
    IsRidingRedDragon(g_session.m_jobFlags) || IsRidingMadogear(g_session.m_jobFlags)) {
    return false;
  }

  return true;
}

// OFFSET: 0x008ED080
// FUNCTION: fn_12213
void UIChatRoomMakeWnd::Paint() {
  auto* titleBar = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\titlebar_fix.bmp")));
  this->DrawBitmap(0, 0, titleBar, false);
  auto* background = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\chatwin0_bg.bmp")));
  this->DrawBitmap(0, 17, background, false);
  this->DrawTextAt(9, 4, this->m_title.c_str(), 0, 0, 12, 0xFFFFFF, 0, 0);
  this->DrawTextAt(8, 3, this->m_title.c_str(), 0, 0, 12, 0, 0, 0);
}

// OFFSET: 0x008DBD50
// FUNCTION: fn_12161
void UIChatRoomMakeWnd::OnCreate(int width, int height) {
  if (g_session.IsTrickDeadActive()) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANT_MAKE_CHAT_ROOM)), 0xFF, 0, 0, 0);
    g_windowMgr.CloseWindow(WID_CHATROOMMAKEWND);
  }

  this->m_limit = 20;
  this->m_type = 0;
  this->m_typeLabels.push_back(std::string(LookupMessage(MSI_CHAT_ROOM)));
  this->m_types.push_back(0);

  this->m_limitLabels.push_back("2 " + std::string(LookupMessage(MSI_COUNT_UNIT_OF_PEOPLE)));
  this->m_limits.push_back(2);
  this->m_limitLabels.push_back("3 " + std::string(LookupMessage(MSI_COUNT_UNIT_OF_PEOPLE)));
  this->m_limits.push_back(3);
  this->m_limitLabels.push_back("5 " + std::string(LookupMessage(MSI_COUNT_UNIT_OF_PEOPLE)));
  this->m_limits.push_back(5);
  this->m_limitLabels.push_back("10 " + std::string(LookupMessage(MSI_COUNT_UNIT_OF_PEOPLE)));
  this->m_limits.push_back(10);
  this->m_limitLabels.push_back("15 " + std::string(LookupMessage(MSI_COUNT_UNIT_OF_PEOPLE)));
  this->m_limits.push_back(15);
  this->m_limitLabels.push_back("20 " + std::string(LookupMessage(MSI_COUNT_UNIT_OF_PEOPLE)));
  this->m_limits.push_back(20);

  this->m_closeButton = this->AddCloseButton("Alt+C", 0);

  {
    const std::string prefix("유저인터페이스\\");
    const char* names[2][3] = {{"btn_ok", "btn_ok_a", "btn_ok_b"}, {"btn_cancel", "btn_cancel_a", "btn_cancel_b"}};
    int ids[2] = {ID_OK, ID_CANCEL};
    int positions[2][2] = {{189, 96}, {234, 96}};
    constexpr int buttonCount = sizeof(names) / sizeof(names[0]);
    for (int index = 0; index < buttonCount; ++index) {
      UIBitmapButton* button = new UIBitmapButton();
      button->SetBitmap((prefix + names[index][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
      button->SetBitmap((prefix + names[index][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
      button->SetBitmap((prefix + names[index][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
      button->SetSize(button->BitmapWidth(), button->BitmapHeight());
      button->Move(positions[index][0], positions[index][1]);
      button->SetId(ids[index]);
      this->AddChild(button);
    }
    this->m_message0 = ID_OK;
  }

  {
    const std::string prefix("유저인터페이스\\basic_interface\\");
    const char* names[2][3] = {{"txtbox_btn_a", "txtbox_btn_b", "txtbox_btn_c"}, {"txtbox_btn_a", "txtbox_btn_b", "txtbox_btn_c"}};
    int ids[2] = {ID_NUMCOMBO, ID_CLASSCOMBO};
    int positions[2][2] = {{119, 46}, {256, 46}};
    constexpr int buttonCount = sizeof(names) / sizeof(names[0]);
    for (int index = 0; index < buttonCount; ++index) {
      UIBitmapButton* button = new UIBitmapButton();
      button->SetBitmap((prefix + names[index][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
      button->SetBitmap((prefix + names[index][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
      button->SetBitmap((prefix + names[index][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
      button->SetSize(button->BitmapWidth(), button->BitmapHeight());
      button->Move(positions[index][0], positions[index][1]);
      button->SetId(ids[index]);
      this->AddChild(button);
    }
  }

  this->m_titleEdit = new UIEditCtrl();
  this->m_titleEdit->SetSize(228, 16);
  this->m_titleEdit->Move(45, 24);
  this->m_titleEdit->maximum = 36;
  this->m_titleEdit->Background(242, 242, 242);
  this->m_titleEdit->SetText("");
  this->AddChild(this->m_titleEdit);
  g_windowMgr.SetFocus(this->m_titleEdit);

  this->m_passwordEdit = new UIEditCtrl();
  this->m_passwordEdit->SetSize(90, 16);
  this->m_passwordEdit->Move(182, 70);
  this->m_passwordEdit->maximum = 8;
  this->m_passwordEdit->mask = 42;
  this->m_passwordEdit->Background(242, 242, 242);
  this->m_passwordEdit->SetText("");
  this->AddChild(this->m_passwordEdit);

  this->m_public = 0;
  const char* labels[2] = {LookupMessage(MSI_ROOM_PUBLIC2), LookupMessage(MSI_ROOM_PRIVATE2)};
  const int states[2] = {1, 0};
  for (int x = 44, width = 40, index = 0; width < 64; width += 12, x += 52, ++index) {
    this->m_publicButtons[index] = new UIRadioBtn();
    this->m_publicButtons[index]->SetSize(width, 12);
    this->m_publicButtons[index]->Move(x, 70);
    this->m_publicButtons[index]->SetText(labels[index]);
    this->m_publicButtons[index]->SendMsg(this, UM_SETSTATE, states[index], 0, 0, 0);
    this->AddChild(this->m_publicButtons[index]);
  }

  this->m_limitText = new UIStaticText();
  this->m_limitText->SetSize(68, 14);
  this->m_limitText->Move(48, 49);
  this->m_limitText->SetText(this->m_limitLabels[this->m_limitLabels.size() - 1].c_str(), 0);
  UIStaticText* limitText = this->m_limitText;
  limitText->background = 0xFFF2F2F2;
  limitText->Invalidate();
  this->AddChild(this->m_limitText);

  this->m_typeText = new UIStaticText();
  this->m_typeText->SetSize(68, 14);
  this->m_typeText->Move(187, 49);
  this->m_typeText->SetText(this->m_typeLabels.front().c_str(), 0);
  UIStaticText* typeText = this->m_typeText;
  typeText->background = 0xFFF2F2F2;
  typeText->Invalidate();
  this->AddChild(this->m_typeText);
}

// OFFSET: 0x008F80B0
// FUNCTION: fn_12330
int UIChatRoomMakeWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  constexpr int publicButtonCount = sizeof(this->m_publicButtons) / sizeof(this->m_publicButtons[0]);
  switch (message) {
  case UM_COMMAND:
    switch (a) {
    case ID_OK: {
      if (g_windowMgr.HasTitleAtActorCell(g_session.m_aid)) {
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANT_MAKE_CHAT_ROOM)), 0xFF, 0, 0, 0);
        break;
      }

      if (this->m_titleEdit->Length() == 0) {
        g_windowMgr.Confirm(LookupMessage(MSI_ENTER_ROOM_TITLE), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      if (g_forbiddenWords.Contains(this->m_titleEdit->Text())) {
        g_windowMgr.Confirm(LookupMessage(MSI_BAD_SENTANGE), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      if (g_serviceType == ServiceAmerica && !g_session.ValidateCharacterName(this->m_titleEdit->Text())) {
        g_windowMgr.Confirm(LookupMessage(MSI_ENGLISHONLY), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      if (this->m_passwordEdit->Length() < 4 && this->m_public == 1) {
        const char* message = LookupMessage(this->m_passwordEdit->Length() != 0 ? 16 : 15);
        g_windowMgr.Confirm(message, MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      ChatRoomTitleInfo setting;
      setting.memberLimit = this->m_limit;
      setting.memberCount = 0;
      setting.type = this->m_public != 1;
      setting.id = -1;
      setting.title = this->m_titleEdit->Text();
      setting.password = this->m_passwordEdit->Text();
      g_modeMgr.currentMode->SendMsg(MM_CREATE_CHATROOM, reinterpret_cast<int>(&setting), 0, 0, 0);
      g_windowMgr.CloseWindow(WID_CHATROOMMAKEWND);
      break;
    }
    case ID_CANCEL:
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_CHATROOMMAKEWND);
      break;
    case ID_RADIOBTN:
      for (int i = 0; i < publicButtonCount; ++i) {
        this->m_publicButtons[i]->Invalidate();
        if (sender == this->m_publicButtons[i]) {
          this->m_public = i;
          this->m_publicButtons[i]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
        } else {
          this->m_publicButtons[i]->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
        }
      }
      break;
    case ID_NUMCOMBO:
    case ID_CLASSCOMBO: {
      if (g_windowMgr.comboBoxWnd) {
        g_windowMgr.CloseWindow(WID_COMBOBOXWND);
      }
      UIWindow* list = g_windowMgr.EnsureWindow(WID_COMBOBOXWND);
      int count = 1;
      switch (a) {
      case ID_NUMCOMBO:
        this->m_listKind = CHAT_ROOM_LIST_MEMBER_LIMIT;
        count = static_cast<int>(this->m_limitLabels.size());
        for (unsigned int i = 0; i < this->m_limitLabels.size(); ++i) {
          list->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(this->m_limitLabels[i].c_str()), 0, 0, 0);
        }
        break;
      case ID_CLASSCOMBO:
        this->m_listKind = CHAT_ROOM_LIST_TYPE;
        count = static_cast<int>(this->m_typeLabels.size());
        for (unsigned int i = 0; i < this->m_typeLabels.size(); ++i) {
          list->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(this->m_typeLabels[i].c_str()), 0, 0, 0);
        }
        break;
      }

      const int height = count * 16;
      list->SendMsg(nullptr, UM_SETCURITEM, 0, 0, 0, 0);
      list->Resize(74, height > 48 ? 48 : height);
      list->SendMsg(nullptr, UM_SET_CALLER_WID, WID_CHATROOMMAKEWND, 0, 0, 0);
      int x = this->m_listKind * 137 + 44;
      int y = 64;
      this->ToScreen(x, y);
      list->Move(x + 1, y);
      break;
    }
    }
    break;
  case UM_COMBOBOX_SELECTED:
    switch (this->m_listKind) {
    case CHAT_ROOM_LIST_MEMBER_LIMIT:
      this->m_limitText->SetText(this->m_limitLabels[a].c_str(), 0);
      this->m_limit = this->m_limits[a];
      break;
    case CHAT_ROOM_LIST_TYPE:
      this->m_typeText->SetText(this->m_typeLabels[a].c_str(), 0);
      this->m_type = this->m_types[a];
      break;
    }
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
  return 0;
}

// OFFSET: 0x008F7B10
// FUNCTION: fn_12329
int UIChatRoomChangeWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    switch (a) {
    case ID_OK: {
      if (this->m_titleEdit->Length() == 0) {
        g_windowMgr.Confirm(LookupMessage(MSI_ENTER_ROOM_TITLE), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        return 0;
      }
      if (g_forbiddenWords.Contains(this->m_titleEdit->Text())) {
        g_windowMgr.Confirm(LookupMessage(MSI_BAD_SENTANGE), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        return 0;
      }
      if (g_serviceType == ServiceAmerica && !g_session.ValidateCharacterName(this->m_titleEdit->Text())) {
        g_windowMgr.Confirm(LookupMessage(MSI_ENGLISHONLY), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        return 0;
      }
      if (this->m_passwordEdit->Length() < 4 && this->m_public == 1) {
        const char* message = LookupMessage(this->m_passwordEdit->Length() != 0 ? 16 : 15);
        g_windowMgr.Confirm(message, MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        return 0;
      }
      ChatRoomTitleInfo setting;
      setting.memberLimit = this->m_limit;
      setting.memberCount = 0;
      setting.type = this->m_public != 1;
      setting.id = -1;
      setting.title = this->m_titleEdit->Text();
      setting.password = this->m_passwordEdit->Text();
      g_modeMgr.currentMode->SendMsg(MM_CHANGE_CHATROOM, reinterpret_cast<int>(&setting), 0, 0, 0);
      g_windowMgr.CloseWindow(WID_CHATROOMCHANGEWND);
      return 0;
    }
    case ID_CANCEL:
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_CHATROOMCHANGEWND);
      return 0;
    case ID_NUMCOMBO:
    case ID_CLASSCOMBO: {
      if (g_windowMgr.comboBoxWnd) {
        g_windowMgr.CloseWindow(WID_COMBOBOXWND);
      }
      UIWindow* list = g_windowMgr.EnsureWindow(WID_COMBOBOXWND);
      int count = 1;
      switch (a) {
      case ID_NUMCOMBO:
        this->m_listKind = CHAT_ROOM_LIST_MEMBER_LIMIT;
        count = static_cast<int>(this->m_limitLabels.size());
        for (unsigned int i = 0; i < this->m_limitLabels.size(); ++i) {
          list->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(this->m_limitLabels[i].c_str()), 0, 0, 0);
        }
        break;
      case ID_CLASSCOMBO:
        this->m_listKind = CHAT_ROOM_LIST_TYPE;
        count = static_cast<int>(this->m_typeLabels.size());
        for (unsigned int i = 0; i < this->m_typeLabels.size(); ++i) {
          list->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(this->m_typeLabels[i].c_str()), 0, 0, 0);
        }
        break;
      }

      const int height = count * 16;
      list->SendMsg(nullptr, UM_SETCURITEM, 0, 0, 0, 0);
      list->Resize(74, height > 48 ? 48 : height);
      list->SendMsg(nullptr, UM_SET_CALLER_WID, WID_CHATROOMCHANGEWND, 0, 0, 0);
      int x = this->m_listKind * 137 + 44;
      int y = 64;
      this->ToScreen(x, y);
      list->Move(x + 1, y);
      return 0;
    }
    default:
      return UIChatRoomMakeWnd::SendMsg(sender, UM_COMMAND, a, b, c, d);
    }
    break;
  case UM_SETINFO: {
    const ChatRoomTitleInfo* setting = reinterpret_cast<const ChatRoomTitleInfo*>(a);
    this->m_limit = setting->memberLimit;
    this->m_limitText->SetText(this->m_limitLabels[this->m_limitLabels.size() - 1].c_str(), 0);
    this->m_limitText->Invalidate();
    this->m_passwordEdit->SetText(setting->password.c_str());
    this->m_titleEdit->SetText(setting->title.c_str());
    g_windowMgr.SetFocus(this->m_titleEdit);
    this->m_titleEdit->SelectAll();
    this->m_public = setting->type == 0;
    constexpr int publicButtonCount = sizeof(this->m_publicButtons) / sizeof(this->m_publicButtons[0]);
    for (int i = 0; i < publicButtonCount; ++i) {
      this->m_publicButtons[i]->Invalidate();
      if (i == this->m_public) {
        this->m_publicButtons[i]->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
      } else {
        this->m_publicButtons[i]->SendMsg(this, UM_SETSTATE, 0, 0, 0, 0);
      }
    }
    this->m_closeButton->SetTooltip("");
    this->Invalidate();
    return 0;
  }
  default:
    return UIChatRoomMakeWnd::SendMsg(sender, message, a, b, c, d);
  }
}

// OFFSET: 0x008F64B0
// FUNCTION: fn_12317
void UIItemIdentifyWnd::UpdateScroll() {
  if (this->m_scrollBar == nullptr) {
    return;
  }

  const int visible = this->m_rows;
  const int total = this->m_items.size() / this->m_columns + (this->m_items.size() % this->m_columns != 0);
  const int maximum = total - visible < 0 ? 0 : total - visible;
  this->m_scrollable = maximum != 0;

  if (maximum) {
    this->m_scrollBar->SetRange(maximum, visible, total);
    int top = this->m_scroll;
    if (top < 0) {
      this->m_scroll = 0;
      top = 0;
    }
    const int limit = total - this->m_rows;
    if (top > limit) {
      this->m_scroll = limit;
      top = limit;
    }
    this->m_scrollBar->SetPosition(top);
  } else {
    this->m_scroll = 0;
    this->m_scrollBar->SetRange(0, visible, total);
  }

  this->m_scrollBar->Invalidate();
}

// OFFSET: 0x00909CD0
// FUNCTION: fn_12398
void UIPasswordWnd::Show(int visible) {
  this->geometry.visible = visible;
}

// OFFSET: 0x008CB600
// FUNCTION: fn_48593
UIPasswordWnd::~UIPasswordWnd() = default;

// OFFSET: 0x00907610
// FUNCTION: fn_12387
int UIToolTipWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  if (message != UM_COMMAND) {
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  switch (argument1) {
  case ID_OK:
  case ID_CANCEL:
    g_windowMgr.Schedule(this);
    break;
  }

  return 0;
}

// OFFSET: 0x00900D50
// FUNCTION: fn_12371
int UIPetTamingDeceiveWnd::SendMsg(
  UIWindow*, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  if (message == UM_SET_TARGET) {
    if (argument1 == 0) {
      this->m_target = static_cast<int>(argument2);
      return 0;
    }

    this->m_frame = static_cast<int>(argument2);
    this->m_delay = 7;
    this->m_maxDelay = 7;
  }

  return 0;
}

// OFFSET: 0x0090A080
// FUNCTION: fn_12412
void UIStatusWnd::StoreInfo() {
  if (this->m_info == nullptr) {
    return;
  }

  this->m_info->width = this->geometry.width;
  this->m_info->height = this->geometry.height;
  this->m_info->x = this->geometry.x;
  this->m_info->y = this->geometry.y;
  this->m_info->expandedHeight = this->m_expandedHeight;
  this->m_info->extended = this->m_extended == 1;
}

// OFFSET: 0x00907650
// FUNCTION: fn_12388
int UIWaitWnd::SendMsg(UIWindow*, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_COMMAND:
    if (argument1 == ID_CANCEL) {
      g_modeMgr.currentMode->SendMsg(LMM_DISCONNECT_ACSVR, 0, 0, 0, 0);
    }
    break;
  case UM_ENABLE_CANCEL:
    this->m_button->Move((this->geometry.width - this->m_button->BitmapWidth()) / 2, this->geometry.height - this->m_button->BitmapHeight() - 5);
    break;
  }

  return 0;
}

// OFFSET: 0x008FF8A0
// FUNCTION: fn_12360
int UINoticeConfirmWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_COMMAND: {
    switch (argument1) {
    case ID_OK:
      g_modeMgr.currentMode->SendMsg(this->m_event, 0, 0, 0, 0);
      break;
    case ID_CANCEL:
      g_modeMgr.currentMode->SendMsg(MM_QUIT, 0, 0, 0, 0);
      break;
    }

    return 0;
  }
  case UM_SET_TARGET: {
    this->m_event = static_cast<int>(argument1);
    return 0;
  }
  }

  return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
}

// OFFSET: 0x0090BF40
// FUNCTION: fn_12435
int UIChangeNameWnd::IsNameWithinLimit(std::string name, int limit) {
  _setmbcp(949);
  int width = 0;
  for (std::size_t index = 0; index < name.size(); ++index) {
    switch (_mbsbtype(reinterpret_cast<const unsigned char*>(name.c_str()), index)) {
    case _MBC_SINGLE:
      ++width;
      break;
    case _MBC_TRAIL:
      width += 2;
      break;
    }
  }
  if (width < limit) {
    return 1;
  }
  return 0;
}

// OFFSET: 0x008F6840
// FUNCTION: fn_12323
void UIItemCollectionWnd::SetHeight(int height) {
  const int minimum = (this->m_compare != 1 ? 120 : 175) + this->m_extraHeight;
  if (height < minimum) {
    height = minimum;
  }
  if (height > 450) {
    height = 450;
  }
  auto& geometryRef = this->geometry;
  if (height == geometryRef.height) {
    return;
  }

  const int moveInfoId = FindItemMoveInfo(std::atoi(this->m_itemIdText.c_str())).itemId;
  if (moveInfoId != 0) {
    this->Resize(geometryRef.width, height + this->m_moveInfo->geometry.height + 3);
    UIItemMoveInfo* moveInfo = this->m_moveInfo;
    moveInfo->m_itemId = std::atoi(this->m_itemIdText.c_str());
  } else {
    this->Resize(geometryRef.width, height);
  }

  const int viewHeight = height - this->m_extraHeight;
  if (this->m_compare != 0) {
    this->m_viewer->Resize(geometryRef.width - 98, viewHeight - 69);
    const int resizerY = geometryRef.height - this->m_extraHeight - 46;
    this->m_resizer->Move(geometryRef.width - 17, resizerY);
  } else {
    this->m_viewer->Resize(geometryRef.width - 98, viewHeight - 40);
    const int resizerY = geometryRef.height - this->m_extraHeight - 17;
    this->m_resizer->Move(geometryRef.width - 17, resizerY);
  }

  const int bottom = this->m_viewer->geometry.y + this->m_viewer->geometry.height;
  const int moveY = this->m_compare != 0 ? bottom - 29 : bottom;
  if (moveInfoId != 0) {
    this->m_moveInfo->Move(this->m_viewer->geometry.x, moveY);
  } else {
    this->m_moveInfo->Move(-1000, -1000);
  }
  this->m_viewer->SendMsg(nullptr, UM_SCROLLVERT, 0, 0, 0, 0);
}

// OFFSET: 0x008ECE20
// FUNCTION: fn_12210
void UIAutoMessageWnd::Paint() {
  this->DrawBorder(0, 0, 0, 0);
  this->DrawTextAt(15, 6, LookupMessage(MSI_ENTER_AUTO_MSG), 0, 0, 12, 0, 0, 0);
}

// OFFSET: 0x008FFC40
// FUNCTION: fn_12364
int UINotifyQuestWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (message != UM_COMMAND) {
    return UIWindow::SendMsg(sender, message, a, b, c, d);
  }
  if (a == ID_STATUS) {
    if (UIWindow* window = g_windowMgr.EnsureWindow(WID_RENEWQUESTUI)) {
      g_windowMgr.Promote(window);
    }
  }
  return 0;
}

namespace {
#pragma pack(push, 1)
struct NCashClosePacket {
  /* 0000 */ std::int16_t packetType;
};

struct NCashBuyHeader {
  /* 0000 */ std::uint16_t packetType;
  /* 0002 */ std::uint16_t packetLength;
  /* 0004 */ std::uint16_t count;
  /* 0006 */ std::int32_t points;
};

struct NCashBuyItem {
  /* 0000 */ std::int32_t itemId;
  /* 0004 */ std::int32_t quantity;
  /* 0008 */ std::uint16_t tab;
};

struct NCashRentalPacket {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t accountId;
  /* 0006 */ std::int32_t itemId;
};
#pragma pack(pop)
}

// OFFSET: 0x008EB280
// FUNCTION: fn_12208
void UInCashWnd::OnCreate(int width, int height) {
  g_session.ClearTradeItems();
  this->m_otherItems.erase(this->m_otherItems.begin(), this->m_otherItems.end());
  this->m_pageCount = 1;
  this->m_page = 1;
  g_session.ClearInventoryCategoryItems(10);
  this->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
  this->AddCloseButton("Alt+X", 0);

  const int titleWidth = this->TextWidth(LookupMessage(MSI_NC_ITEM_SEARCH), 0, 0, 12, 1, 0);
  this->m_title = new UIStaticText();
  this->m_title->SetSize(titleWidth, 12);
  this->m_title->SetText(LookupMessage(MSI_NC_ITEM_SEARCH), 1);
  this->m_title->Move(20, 26);
  this->AddChild(this->m_title);

  this->m_searchEdit = new UIEditCtrl2();
  this->m_searchEdit->SetSize(64, 18);
  this->m_searchEdit->invalidatesParent = 1;
  this->m_searchEdit->flat = 0;
  this->m_searchEdit->Move(this->m_title->geometry.x + titleWidth, 22);
  this->m_searchEdit->maximum = 20;
  this->m_searchEdit->Background(215, 215, 215);
  this->AddChild(this->m_searchEdit);

  const char* names[NCASH_BUTTON_COUNT][3] = {
    {"신규b", "신규a", "신규a"}, {"인기b", "인기a", "인기a"}, {"한정b", "한정a", "한정a"}, {"임대장비b", "임대장비a", "임대장비a"},
    {"영구장비b", "영구장비a", "영구장비a"}, {"버프b", "버프a", "버프a"}, {"회복b", "회복a", "회복a"}, {"기타b", "기타a", "기타a"},
    {"특가b", "특가a", "특가a"}, {"검색b", "검색a", "검색a"}, {"NC_FirstPage", "NC_FirstPage", "NC_FirstPage"},
    {"NC_PrevPage", "NC_PrevPage", "NC_PrevPage"}, {"NC_NextPage", "NC_NextPage", "NC_NextPage"}, {"NC_LastPage", "NC_LastPage", "NC_LastPage"},
    {"btn_buy", "btn_buy_a", "btn_buy_b"}, {"btn_cancel", "btn_cancel_a", "btn_cancel_b"}, {"btn_close", "btn_close_a", "btn_close_b"},
    {"btn_find", "btn_find_a", "btn_find_b"}, {"btn_refresh", "btn_refresh_a", "btn_refresh_b"}};
  const int ids[NCASH_BUTTON_COUNT] = {
    ID_CASHSHOP_TAB_NEW,
    ID_CASHSHOP_TAB_POPULAR,
    ID_CASHSHOP_TAB_LIMITED,
    ID_CASHSHOP_TAB_RENTAL_EQUIP,
    ID_CASHSHOP_TAB_PERMANENT_EQUIP,
    ID_CASHSHOP_TAB_BUFF,
    ID_CASHSHOP_TAB_RECOVERY,
    ID_CASHSHOP_TAB_ETC,
    ID_CASHSHOP_TAB_BARGAIN,
    ID_CASHSHOP_TAB_SEARCH,
    ID_FIRST_PAGE,
    ID_PREV_PAGE,
    ID_NEXT_PAGE,
    ID_LAST_PAGE,
    ID_BUY,
    ID_RESET_CART,
    ID_CLOSE,
    ID_FIND,
    ID_REFRESH
  };
  int positions[NCASH_BUTTON_COUNT][2] = {
    {4, this->m_listHeight + 42}, {4, this->m_listHeight + 87}, {4, this->m_listHeight + 132}, {4, this->m_listHeight + 177},
    {4, this->m_listHeight + 222}, {4, this->m_listHeight + 267}, {4, this->m_listHeight + 312}, {4, this->m_listHeight + 357},
    {4, this->m_listHeight + 402}, {4, this->m_listHeight + 447}, {203, this->geometry.height - 55}, {216, this->geometry.height - 55},
    {276, this->geometry.height - 55}, {290, this->geometry.height - 55}, {this->geometry.width - 150, this->geometry.height - 40},
    {this->geometry.width - 100, this->geometry.height - 40}, {this->geometry.width - 50, this->geometry.height - 40},
    {this->m_searchEdit->geometry.x + this->m_searchEdit->geometry.width + 10, 22}, {-100, -100}};

  {
  const std::string interfacePrefix("유저인터페이스\\basic_interface\\");
  const std::string prefix("유저인터페이스\\");
  for (int index = 0; index < 20; ++index) {
    UIBitmapButton* button = new UIBitmapButton();
    this->m_buttons[index] = button;
    if (index < NCASH_BUTTON_RESET_CART) {
      button->SetBitmap((interfacePrefix + names[index][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
      UIBitmapButton* hoverButton = this->m_buttons[index];
      const char* hoverName = names[index][1];
      hoverButton->SetBitmap((interfacePrefix + hoverName + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
      this->m_buttons[index]->SetBitmap((interfacePrefix + names[index][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
      this->m_buttons[index]->SetBitmap((interfacePrefix + hoverName + ".bmp").c_str(), BUTTON_STATE_DISABLED, 0);
    } else {
      button->SetBitmap((prefix + names[index][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
      this->m_buttons[index]->SetBitmap((prefix + names[index][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
      this->m_buttons[index]->SetBitmap((prefix + names[index][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
      this->m_buttons[index]->SetBitmap((prefix + names[index][1] + ".bmp").c_str(), BUTTON_STATE_DISABLED, 0);
    }
    this->m_buttons[index]->SetSize(this->m_buttons[index]->BitmapWidth(), this->m_buttons[index]->BitmapHeight());
    this->m_buttons[index]->Move(positions[index][0], positions[index][1]);
    this->m_buttons[index]->SetId(ids[index]);

    switch (index) {
    case NCASH_BUTTON_TAB_NEW:
    case NCASH_BUTTON_TAB_POPULAR:
    case NCASH_BUTTON_TAB_LIMITED:
    case NCASH_BUTTON_TAB_RENTAL_EQUIP:
    case NCASH_BUTTON_TAB_PERMANENT_EQUIP:
    case NCASH_BUTTON_TAB_BUFF:
    case NCASH_BUTTON_TAB_RECOVERY:
    case NCASH_BUTTON_TAB_ETC:
      this->m_buttons[index]->SetTooltip(LookupMessage(index + MSI_NC_CAT1));
      break;
    case NCASH_BUTTON_TAB_BARGAIN:
      this->m_buttons[NCASH_BUTTON_TAB_BARGAIN]->SetTooltip(LookupMessage(MSI_BARGAINSALE_CASHSHOP_TAB_NAME));
      break;
    case NCASH_BUTTON_FIRST_PAGE:
      this->m_buttons[NCASH_BUTTON_FIRST_PAGE]->SetTooltip(LookupMessage(MSI_AUCTION_SEARCH));
      break;
    case NCASH_BUTTON_PREV_PAGE:
      this->m_buttons[NCASH_BUTTON_PREV_PAGE]->SetTooltip(LookupMessage(MSI_NC_FIRSTPAGE));
      break;
    case NCASH_BUTTON_NEXT_PAGE:
      this->m_buttons[NCASH_BUTTON_NEXT_PAGE]->SetTooltip("<=");
      break;
    case NCASH_BUTTON_LAST_PAGE:
      this->m_buttons[NCASH_BUTTON_LAST_PAGE]->SetTooltip("=>");
      break;
    case NCASH_BUTTON_BUY:
      this->m_buttons[NCASH_BUTTON_BUY]->SetTooltip(LookupMessage(MSI_NC_LASTPAGE));
      break;
    case NCASH_BUTTON_RESET_CART:
      this->m_buttons[NCASH_BUTTON_RESET_CART]->SetTooltip(LookupMessage(MSI_NC_BUY));
      break;
    case NCASH_BUTTON_CLOSE:
      this->m_buttons[NCASH_BUTTON_CLOSE]->SetTooltip(LookupMessage(MSI_NC_BLANK));
      break;
    case NCASH_BUTTON_FIND:
      this->m_buttons[NCASH_BUTTON_FIND]->SetTooltip(LookupMessage(MSI_BOOK_CLOSE));
      break;
    case NCASH_BUTTON_REFRESH:
      this->m_buttons[NCASH_BUTTON_REFRESH]->SetTooltip(LookupMessage(MSI_AUCTION_SEARCH));
      break;
    case NCASH_BUTTON_OUT_OF_RANGE_19:
      this->m_buttons[NCASH_BUTTON_OUT_OF_RANGE_19]->SetTooltip(LookupMessage(MSI_BARGAINSALE_CASHSHOP_REFRESH_BTN_TOOLTIP));
      break;
    default:
      break;
    }
    this->AddChild(this->m_buttons[index]);
  }
  }

  this->m_pointEdit = new UIEditCtrl2();
  this->m_pointEdit->SetSize(64, 14);
  this->m_pointEdit->invalidatesParent = 1;
  this->m_pointEdit->flat = 0;
  this->m_pointEdit->Move(358, this->geometry.height - 38);
  this->m_pointEdit->maximum = 64;
  this->m_pointEdit->Background(215, 215, 215);
  this->AddChild(this->m_pointEdit);

  this->m_otherScroll = new UIScrollBar();
  this->m_otherScroll->Configure(this->geometry.width - 15, 17, SCROLLBAR_VERTICAL, this->m_listHeight + 431);
  this->m_otherScroll->SetRange(4, 4, 8);
  this->m_firstOther = 0;
  this->m_otherScroll->SetPosition(0);
  this->AddChild(this->m_otherScroll);
  this->m_otherScroll->Show(WINDOW_HIDDEN);
}

// INLINED
void UInCashWnd::RefreshPages() {
  this->m_pageCount = (g_session.GetInventoryCategorySize(this->m_tab) + 7) / 8;
  if (this->m_pageCount < 1) {
    this->m_pageCount = 1;
  }
  this->m_page = 1;
  this->SendMsg(this, UM_REFRESH, 0, 0, 0, 0);
}

// INLINED
void UInCashWnd::ScrollVert(std::intptr_t argument1) {
  if (g_session.GetNumPurchaseItems() < 4) {
    return;
  }
  if (argument1 < 0) {
    --this->m_firstOther;
  } else if (argument1 > 0) {
    ++this->m_firstOther;
  }
  if (this->m_firstOther < 0) {
    this->m_firstOther = 0;
  }
  if (this->m_firstOther > g_session.GetNumPurchaseItems() - 3) {
    this->m_firstOther = g_session.GetNumPurchaseItems() - 3;
  }
  this->m_otherScroll->SetPosition(this->m_firstOther);
  this->m_otherScroll->Invalidate();
}

// INLINED
void UInCashWnd::ResetCart() {
  this->m_totalPrice = 0;
  g_session.ClearPurchaseItems();
  this->m_otherItems.erase(this->m_otherItems.begin(), this->m_otherItems.end());
  this->m_firstOther = 0;
  this->m_otherScroll->SetPosition(0);
  this->m_otherScroll->Invalidate();
  this->m_otherScroll->Show(WINDOW_HIDDEN);
  this->Invalidate();
}

// INLINED
void UInCashWnd::ScrollPageUp() {
  --this->m_firstOther;
  if (this->m_firstOther < 0) {
    this->m_firstOther = 0;
  }
  this->m_otherScroll->SetPosition(this->m_firstOther);
  this->m_otherScroll->Invalidate();
}

// INLINED
void UInCashWnd::ScrollPageDown() {
  ++this->m_firstOther;
  if (this->m_firstOther > std::min(g_session.GetNumPurchaseItems() - 3, 4)) {
    this->m_firstOther = std::min(g_session.GetNumPurchaseItems() - 3, 4);
  }
  this->m_otherScroll->SetPosition(this->m_firstOther);
  this->m_otherScroll->Invalidate();
}

// OFFSET: 0x00908260
// FUNCTION: fn_12391
int UInCashWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_SETINFO:
    this->m_placement = reinterpret_cast<NCashWndInfo*>(argument1);
    if (!this->m_placement->IsValid()) {
      this->m_placement->Reset();
    }
    this->Move(this->m_placement->x, this->m_placement->y);
    break;

  case UM_UPDATE_CASHSHOP_BALANCE:
    this->m_cashBalance = argument1;
    this->m_pointBalance = argument2;
    this->m_pointEdit->SetText("0");
    this->SendMsg(this, UM_COMMAND, ID_RESET_CART, 0, 0, 0);
    break;

  case UM_SET_CASHSHOP_BALANCE: {
    char key[512];
    std::strcpy(key, g_subKey);
    std::strcat(key, "\\NeoCash");
    HKEY handle;
    const LSTATUS status = RegOpenKeyExA(HKEY_LOCAL_MACHINE, key, 0, KEY_QUERY_VALUE, &handle);
    DWORD type = REG_DWORD;
    DWORD size = 4;
    this->m_tab = 0;
    if (status == ERROR_SUCCESS) {
      RegQueryValueExA(handle, "CASH_CATEGORY", nullptr, &type, reinterpret_cast<BYTE*>(&this->m_tab), &size);
    }
    RegCloseKey(handle);
    if (this->m_tab > 10) {
      this->m_tab = 10;
    } else if (this->m_tab < 0) {
      this->m_tab = 0;
    }
    {
      UIBitmapButton* button = this->m_buttons[this->m_tab];
      button->SetDisabled(1);
      button->Invalidate();
    }
    if (this->m_tab == NCASH_BUTTON_TAB_BARGAIN) {
      this->m_otherScroll->Move(this->geometry.width - this->m_otherScroll->geometry.width - 10, 22);
    } else {
      this->m_otherScroll->Move(-100, -100);
    }
    this->m_cashBalance = argument1;
    this->m_pointBalance = argument2;
    this->SendMsg(this, UM_REFRESH_PAGES, 0, 0, 0, 0);
    break;
  }

  case UM_REFRESH_PAGES:
    this->RefreshPages();
    break;

  case UM_SCROLLVERT:
    this->ScrollVert(argument1);
    break;

  case UM_SCROLLVERTPAGEUP:
    this->ScrollPageUp();
    break;

  case UM_SCROLLVERTPAGEDOWN:
    this->ScrollPageDown();
    break;

  case UM_REFRESH: {
    this->items.erase(this->items.begin(), this->items.end());
    const int count = g_session.GetInventoryCategorySize(this->m_tab);
    for (int index = 0; index < count; ++index) {
      ITEM_INFO item = g_session.GetInventoryCategoryItemInfoBySequence(this->m_tab, index);
      if (item.itemIndex > 0) {
        if (this->m_tab == NCASH_BUTTON_TAB_BARGAIN) {
          if (0xFFFF != item.bindOnEquip) {
            this->items.push_back(item);
          }
        } else {
          this->items.push_back(item);
        }
      }
    }
    this->Invalidate();
    break;
  }

  case UM_COMMAND:
    switch (argument1) {
    case ID_RESET_CART:
      this->ResetCart();
      break;

    case ID_BUY: {
      if (this->m_totalPrice > 0) {
        if (std::atoi(this->m_pointEdit->Text()) > this->m_pointBalance) {
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BUY_CASH_FAIL_MONEY)), 0xFF, 0, 0, 0);
          break;
        }
        if (this->m_totalPrice > std::atoi(this->m_pointEdit->Text()) + this->m_cashBalance) {
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BUY_CASH_FAIL_MONEY)), 0xFF, 0, 0, 0);
          break;
        }
        if (std::atoi(this->m_pointEdit->Text()) > this->m_totalPrice) {
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_BUY_CASH_FAIL2)), 0xFF, 0, 0, 0);
          break;
        }
        union {
          NCashBuyHeader header;
          NCashBuyItem entry;
        } packet;
        packet.header = {};
        packet.header.packetType = ID_CZ_SE_PC_BUY_CASHITEM_LIST;
        packet.header.points = std::atoi(this->m_pointEdit->Text());
        std::array<char, 0x800> text;
        if (packet.header.points != 0) {
          FormatMessageBuffer(text.data(), LookupMessage(MSI_BUY_RECONFIRM2_2019), this->m_totalPrice - packet.header.points, packet.header.points);
        } else {
          FormatMessageBuffer(text.data(), LookupMessage(MSI_BUY_RECONFIRM1_2019), this->m_totalPrice);
        }
        if (g_windowMgr.Confirm(text.data(), MESSAGE_BOX_YES_NO, true, true, 0, "메시지", 280, 120, 0) != ID_YES) {
          break;
        }

        const int count = g_session.GetNumPurchaseItems();
        const unsigned int length = (count + 1) * 10;
        if (length > 2048) {
          break;
        }
        const int sendLength = length;
        packet.header.packetLength = static_cast<std::uint16_t>(length);
        packet.header.count = static_cast<std::uint16_t>(count);
        char buffer[0x800];
        std::memcpy(buffer, &packet.header, sizeof(packet.header));
        for (int index = 0; index < count; ++index) {
          ITEM_INFO item = g_session.GetPurchaseItemInfoBySequence(index);
          packet.entry.quantity = item.quantity;
          packet.entry.itemId = std::atoi(item.itemId.c_str());
          packet.entry.tab = item.bindOnEquip;
          std::memcpy(buffer + sizeof(packet.header) + index * sizeof(packet.entry), &packet.entry, sizeof(packet.entry));
        }
        if (count == 0) {
          break;
        }
        GetRagConnection().Send(static_cast<short>(sendLength), buffer);
        break;
      }
      break;
    }

    case ID_CLOSE: {
      NCashClosePacket packet;
      packet.packetType = ID_CZ_SE_CASHSHOP_CLOSE;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      g_windowMgr.CloseWindow(WID_NCASHWND);
      break;
    }

    case ID_FIND: {
      std::string query(this->m_searchEdit->Text());
      if (query.size() == 0) {
        break;
      }

      g_session.ClearInventoryCategoryItems(10);
      for (int list = 0; list < 9; ++list) {
        const int count = g_session.GetInventoryCategorySize(list);
        for (int index = 0; index < count; ++index) {
          ITEM_INFO item = g_session.GetInventoryCategoryItemInfoBySequence(list, index);
          std::string name(item.displayName);
          if (name.find(query) != std::string::npos && !g_session.HasInventorySearchItem(std::atoi(item.itemId.c_str()))) {
            g_session.inventoryCategories[10].push_back(item);
          }
        }
      }
      if (g_session.GetInventoryCategorySize(10) == 0) {
        g_windowMgr.Confirm(LookupMessage(MSI_NOTHING_SEARCH_ITEM), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      }
      this->m_searchEdit->SetText("");
      this->SendMsg(this, UM_COMMAND, ID_CASHSHOP_TAB_SEARCH, 0, 0, 0);
      break;
    }

    case ID_FIRST_PAGE:
      this->m_page = 1;
      break;

    case ID_PREV_PAGE:
      if (this->m_page > 1) {
        --this->m_page;
        break;
      }
      break;

    case ID_NEXT_PAGE:
      if (this->m_page < this->m_pageCount) {
        ++this->m_page;
        break;
      }
      break;

    case ID_LAST_PAGE:
      this->m_page = this->m_pageCount;
      break;

    case ID_REFRESH:
      if (this->items.end() != this->items.begin()) {
        NCashRentalPacket packet;
        for (auto it = this->items.begin(); this->items.end() != it; ++it) {
          packet.packetType = ID_CZ_REQ_COUNT_BARGAIN_SALE_ITEM;
          packet.accountId = g_session.m_aid;
          packet.itemId = std::atoi(it->itemId.c_str());
          GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
        }
        break;
      }
      break;
    case ID_CASHSHOP_TAB_NEW:
    case ID_CASHSHOP_TAB_POPULAR:
    case ID_CASHSHOP_TAB_LIMITED:
    case ID_CASHSHOP_TAB_RENTAL_EQUIP:
    case ID_CASHSHOP_TAB_PERMANENT_EQUIP:
    case ID_CASHSHOP_TAB_BUFF:
    case ID_CASHSHOP_TAB_RECOVERY:
    case ID_CASHSHOP_TAB_ETC:
    case ID_CASHSHOP_TAB_BARGAIN:
    case ID_CASHSHOP_TAB_SEARCH:
    case ID_UNKNOWN_477: {
      if (static_cast<unsigned int>(this->m_tab) <= 10 && this->m_buttons[this->m_tab] != nullptr) {
        {
          UIBitmapButton* button = this->m_buttons[this->m_tab];
          button->SetDisabled(0);
          button->Invalidate();
        }
        this->m_buttons[this->m_tab]->SetState(BUTTON_STATE_NORMAL);
      }
      this->m_tab = argument1 - ID_CASHSHOP_TAB_NEW;
      {
        UIBitmapButton* button = this->m_buttons[this->m_tab];
        button->SetDisabled(1);
        button->Invalidate();
      }
      if (this->m_tab == NCASH_BUTTON_TAB_BARGAIN) {
        this->m_otherScroll->Move(this->geometry.width - this->m_otherScroll->geometry.width - 10, 22);
      } else {
        this->m_otherScroll->Move(-100, -100);
      }

      char key[512];
      std::strcpy(key, g_subKey);
      std::strcat(key, "\\NeoCash");
      HKEY handle;
      DWORD disposition = 0;
      if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, key, 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &handle, &disposition) == ERROR_SUCCESS) {
        RegSetValueExA(handle, "CASH_CATEGORY", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&this->m_tab), 4);
        RegCloseKey(handle);
      }
      this->SendMsg(this, UM_REFRESH_PAGES, 0, 0, 0, 0);
      break;
    }

    }
    break;

  case UM_DROP: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    ModeDragState& drag = mode->drag;

    switch (drag.source) {
    case DRAG_ITEM_STORAGE: {
      if (g_session.GetNumPurchaseItems() >= 8) {
        mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
        return 0;
      }
      if (this->m_tab == NCASH_BUTTON_TAB_BARGAIN) {
        const int owned = g_session.GetPurchaseItemNumByItemId(drag.name.c_str());
        for (auto entry = this->items.begin(); this->items.end() != entry; ++entry) {
          if (std::atoi(entry->itemId.c_str()) == std::atoi(drag.name.c_str())) {
            if (entry->quantity <= 0) {
              g_windowMgr.Confirm(LookupMessage(MSI_BARGAINSALE_CASHSHOP_REFRESH_MSG), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
              mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
              return 0;
            }
            if (drag.quantity + owned > entry->quantity) {
              ModeDragState saved = drag;
              g_windowMgr.Confirm(
                FormatOwnedString(LookupMessage(MSI_BARGAINSALE_CASHSHOP_CHECK_COUNT_MSG), entry->quantity).c_str(), MESSAGE_BOX_OK, true, false, 0, "메시지",
                280, 120, 0
              );
              drag = saved;
              drag.quantity = entry->quantity - owned;
              break;
            }
          }
        }
      }
      ITEM_INFO item;
      item.Assign(drag);
      item.bindOnEquip = static_cast<std::uint16_t>(this->m_dragTab);
      g_session.MergeItem1720ByName(item);
      this->m_totalPrice += item.realPrice * item.quantity;
      if (g_session.GetNumPurchaseItems() >= 4 && g_session.GetNumPurchaseItems() < 8) {
        if (g_session.GetNumPurchaseItems() == 4) {
          this->m_firstOther = 1;
          this->m_otherScroll->Show(WINDOW_VISIBLE);
          this->m_otherScroll->SetRange(4, 4, 5);
        } else {
          this->m_firstOther = g_session.GetNumPurchaseItems() - 3;
          this->m_otherScroll->SetRange(4, 4, g_session.GetNumPurchaseItems() + 1);
        }
        this->m_otherScroll->SetPosition(this->m_firstOther);
        this->m_otherScroll->Invalidate();
      }
      break;
    }
    case DRAG_ITEM_PURCHASE_CART: {
      ITEM_INFO item;
      item.Assign(drag);
      g_session.RemoveItem1720ByName(item);
      this->m_totalPrice -= item.realPrice * item.quantity;
      if (g_session.GetNumPurchaseItems() == 3) {
        this->m_firstOther = 0;
        this->m_otherScroll->SetPosition(0);
        this->m_otherScroll->SetRange(4, 4, 4);
        this->m_otherScroll->Invalidate();
        this->m_otherScroll->Show(WINDOW_HIDDEN);
      } else if (g_session.GetNumPurchaseItems() > 3 && g_session.GetNumPurchaseItems() < 7) {
        this->m_otherScroll->SetRange(4, 4, g_session.GetNumPurchaseItems() + 1);
        if (this->m_firstOther > g_session.GetNumPurchaseItems() - 3) {
          this->m_firstOther = g_session.GetNumPurchaseItems() - 3;
          this->m_otherScroll->SetPosition(this->m_firstOther);
        }
        this->m_otherScroll->Invalidate();
      }
      break;
    }
    }

    this->m_otherItems.erase(this->m_otherItems.begin(), this->m_otherItems.end());
    const int count = g_session.GetNumPurchaseItems();
    for (int index = 0; index < count; ++index) {
      ITEM_INFO other = g_session.GetPurchaseItemInfoBySequence(index);
      if (other.itemIndex > 0) {
        this->m_otherItems.push_back(other);
      }
    }
    mode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
    break;
  }

  default:
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
  return 0;
}

// OFFSET: 0x008F5AA0
// FUNCTION: fn_12312
void UInCashWnd::OnWheel(int delta) {
  if (g_session.GetNumPurchaseItems() < 4) {
    return;
  }
  if (delta < 0) {
    this->SendMsg(this, UM_SCROLLVERTPAGEDOWN, 0, 0, 0, 0);
  } else {
    this->SendMsg(this, UM_SCROLLVERTPAGEUP, 0, 0, 0, 0);
  }
}

// OFFSET: 0x008D7660
// FUNCTION: fn_12121
int UISayDialogWnd::ButtonX(UIBitmapButton* button) {
  int x = this->geometry.width - 4;
  for (auto it = this->m_buttons.begin(); it != this->m_buttons.end(); ++it) {
    UIWindow* other = *it;
    if (button != other) {
      x += -4 - static_cast<UIBitmapButton*>(other)->BitmapWidth();
    }
  }
  return x - button->BitmapWidth();
}

// OFFSET: 0x008D76B0
// FUNCTION: fn_12122
int UIItemCollectionWnd::CardSlotAt(int x, int y, int* slotX, int* slotY) {
  x -= 3;
  *slotX = x / 25 * 25 + 4;
  *slotY = this->geometry.height - 50;
  this->ToScreen(*slotX, *slotY);
  if (y <= this->geometry.height - 26) {
    return -1;
  }

  int left = 0;
  int slots = this->m_item.SlotCount();
  if (this->m_item.IsEquipment() && !this->m_item.IsApprenticeItem() && !this->m_item.HasSpecialCard()) {
    slots = 4;
  } else if (slots <= 0) {
    return -1;
  }

  for (int index = 0; index < slots; ++index, left += 25) {
    if (left < x && x < left + 25) {
      int cardId;
      std::memcpy(&cardId, &this->m_item.cards[index], sizeof(cardId));
      if (cardId == 0) {
        return -1;
      }
      return index;
    }
  }
  return -1;
}

// OFFSET: 0x008FFBE0
// FUNCTION: fn_12363
int UINotifyLevelUpWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (message != UM_COMMAND) {
    return UIWindow::SendMsg(sender, message, a, b, c, d);
  }
  if (a == ID_STATUS) {
    UIWindow* window = g_windowMgr.EnsureWindow(WID_STATUSWND);
    if (window->geometry.height == 17) {
      window->SendMsg(nullptr, UM_COMMAND, ID_MINI, 0, 0, 0);
    }
    g_windowMgr.Promote(window);
  }
  return 0;
}

// OFFSET: 0x008D84A0
// FUNCTION: fn_12126
ITEM_INFO UIEquipWnd::GetSlotItem(int slot) {
  if (slot == -1) {
    return ITEM_INFO(0);
  }

  if (this->m_page == EQUIPMENT_PAGE_COSTUME) {
    if (this->m_viewOther == 0) {
      return g_session.GetCostumeItemAt(slot);
    }
    return g_session.GetAlternateCostumeItemAt(slot);
  }

  if (this->m_page == EQUIPMENT_PAGE_NORMAL) {
    if (this->m_viewOther == 0) {
      return g_session.GetEquippedItemAt(slot);
    }
    return g_session.GetAlternateEquippedItemAt(slot);
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x008D8580
// FUNCTION: fn_12127
ITEM_INFO UIEquipWnd::ItemIconAt(int x, int y) {
  int slot = -1;
  const int top = this->m_contentTop;
  if (y < top + 17 || y > top + 145) {
    return ITEM_INFO(0);
  }

  if ((x >= 6 && x < 30) || (x >= 251 && x < 275)) {
    slot = (y - top - 17) / 26;
    if (x / 251 != 0) {
      slot = slot == 0 ? 9 : slot + 3;
    } else {
      slot = slot == 0 ? 8 : slot - 1;
    }
  }

  const int center = this->geometry.width / 2;
  if (center - 25 < x && x < center - 1 && top + 44 < y && y < top + 68) {
    slot = 15;
  }
  return this->GetSlotItem(slot);
}

// OFFSET: 0x008D8D90
// FUNCTION: fn_12131
ITEM_INFO UIEquipWnd::ItemEntryAt(int x, int y) {
  int slot = -1;
  const int top = this->m_contentTop;
  if (y < top + 17 || y > top + 145) {
    return ITEM_INFO(0);
  }

  if ((x >= 6 && x < 106) || (x >= 170 && x < this->geometry.width - 6)) {
    slot = (y - top - 17) / 26;
    if (x / 170 != 0) {
      slot = slot == 0 ? 9 : slot + 3;
    } else {
      slot = slot == 0 ? 8 : slot - 1;
    }
  }

  const int center = this->geometry.width / 2;
  if (center - 25 < x && x < center - 1 && top + 44 < y && y < top + 68) {
    slot = 15;
  }
  return this->GetSlotItem(slot);
}

// OFFSET: 0x008F31C0
// FUNCTION: fn_12263
void UIEquipWnd::OnLBtnDblClk(int x, int y) {
  if (y < 17) {
    this->SendMsg(this, UM_COMMAND, ID_MINI, 0, 0, 0);
  }

  if (this->m_viewOther != 0) {
    return;
  }

  ITEM_INFO item = this->ItemIconAt(x, y);
  if (item.itemIndex > 0 && item.quantity > 0) {
    const EquipSlots slots = g_session.GetEquipSlots(static_cast<int>(item.wearLocation));
    if (this->m_page == EQUIPMENT_PAGE_COSTUME) {
      g_modeMgr.currentMode->SendMsg(MM_TAKE_OFF_EQUIP, std::get<0>(slots), 1, 0, 0);
    } else {
      g_modeMgr.currentMode->SendMsg(MM_TAKE_OFF_EQUIP, std::get<0>(slots), 0, 0, 0);
    }
  }
}

// INLINED
static void HighlightDraggedItemSlots(UIEquipWnd* window, unsigned int identity) {
  ITEM_INFO item = g_session.LookupClientItemByIdentity(identity);
  if (item.itemIndex > 0 && item.location != 0) {
    const EquipSlots slots = g_session.GetEquipSlots(static_cast<int>(item.location));
    window->m_highlight[0] = std::get<0>(slots);
    if (std::get<1>(slots) != -1) {
      window->m_highlight[1] = std::get<1>(slots);
    }
    if (std::get<2>(slots) != -1) {
      window->m_highlight[2] = std::get<2>(slots);
    }
  }
}

// OFFSET: 0x008F3DD0
// FUNCTION: fn_12286
void UIEquipWnd::OnMouseHover(int x, int y) {
  ITEM_INFO item = this->ItemEntryAt(x, y);
  if (item.itemIndex > 0) {
    item.identified = 1;
    int tooltipX = 6;
    int tooltipY = (y - this->m_contentTop - 17) / 24 * 26 - 3 + this->m_contentTop;
    if (x >= 170) {
      tooltipX = 175;
    } else if (x >= 106) {
      tooltipX = this->geometry.width / 2 - 20;
    }
    this->ToScreen(tooltipX, tooltipY);

    CMode* tooltip = g_modeMgr.currentMode;
    if (item.quantity <= 1) {
      if (item.identified == 1 && item.optionCount != 0) {
        tooltip->ShowTooltip(FormatOwnedString(LookupMessage(MSI_EA6), item.DisplayName(0).c_str(), item.optionCount).c_str(), tooltipX, tooltipY,
                      g_session.GetItemNameColor(item), 0, 1);
      } else {
        tooltip->ShowTooltip(item.DisplayName(0).c_str(), tooltipX, tooltipY, g_session.GetItemNameColor(item), 0, 1);
      }
    } else if (item.identified == 1 && item.optionCount != 0) {
      tooltip->ShowTooltip(FormatOwnedString(LookupMessage(MSI_EA5), item.DisplayName(0).c_str(), item.optionCount, item.quantity).c_str(), tooltipX,
                    tooltipY, g_session.GetItemNameColor(item), 0, 1);
    } else {
      tooltip->ShowTooltip(FormatOwnedString(LookupMessage(MSI_EA2), item.DisplayName(0).c_str(), item.quantity).c_str(), tooltipX, tooltipY,
                    g_session.GetItemNameColor(item), 0, 1);
    }
  }

  const int previous0 = this->m_highlight[0];
  const int previous1 = this->m_highlight[1];
  const int previous2 = this->m_highlight[2];
  this->m_highlight[0] = -1;
  this->m_highlight[1] = -1;
  this->m_highlight[2] = -1;

  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode->drag.source == DRAG_ITEM_INVENTORY && x >= 0 && y >= 0 && x < this->geometry.width && y < this->geometry.height) {
    HighlightDraggedItemSlots(this, mode->drag.id);
  }

  if (previous0 != this->m_highlight[0] || previous1 != this->m_highlight[1] || previous2 != this->m_highlight[2]) {
    this->Invalidate();
  }
}

// OFFSET: 0x008F5400
// FUNCTION: fn_12302
void UIEquipWnd::OnRBtnDown(int x, int y) {
  ITEM_INFO item = this->ItemEntryAt(x, y);
  if (item.itemIndex > 0) {
    g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND)->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
  }
}

// OFFSET: 0x008D86D0
// FUNCTION: fn_12128
ITEM_INFO UIExchangeWnd::ItemAt(int x, int y) {
  if (x < 4 || x >= this->geometry.width - 3 || y < 20 || y >= this->geometry.height - 40) {
    return ITEM_INFO(0);
  }

  const int rowHeight = this->m_rowHeight;
  const int row = (y - 17) / rowHeight;
  if (x < 280) {
    auto it = this->m_myItems.begin();
    const auto atEnd = [&] { return it == this->m_myItems.end(); };
    if (row == 0) {
      if (atEnd()) {
        return ITEM_INFO(0);
      }
      return *it;
    }
    for (int index = 0; index < row; ++index) {
      if (atEnd()) {
        return ITEM_INFO(0);
      }
      ++it;
    }
    if (atEnd()) {
      return ITEM_INFO(0);
    }
    return *it;
  } else {
    auto it = this->m_otherItems.begin();
    const auto atEnd = [&] { return it == this->m_otherItems.end(); };
    if (row == 0) {
      if (atEnd()) {
        return ITEM_INFO(0);
      }
      return *it;
    }
    for (int index = 0; index < row; ++index) {
      if (atEnd()) {
        return ITEM_INFO(0);
      }
      ++it;
    }
    if (atEnd()) {
      return ITEM_INFO(0);
    }
    return *it;
  }
}

// OFFSET: 0x008F4300
// FUNCTION: fn_12287
void UIExchangeWnd::OnMouseHover(int x, int y) {
  int tooltipY = y;
  ITEM_INFO item = this->ItemAt(x, y);
  this->m_hoverX = static_cast<short>(x);
  if (item.itemIndex <= 0) {
    return;
  }

  const int rowHeight = this->m_rowHeight;
  int tooltipX = x >= 280 ? 321 : 42;
  const int row = (tooltipY - 17) / rowHeight;
  const int rowTop = row * this->m_rowHeight;
  tooltipY = rowTop + 4;
  this->ToScreen(tooltipX, tooltipY);

  CMode* tooltip = g_modeMgr.currentMode;
  item.itemType = TYPE_UNKNOWN_21;
  const bool showOptions = item.identified == 1 && item.optionCount != 0;
  const auto nameColor = g_session.GetItemNameColor(item);
  if (showOptions) {
    tooltip->ShowTooltip(FormatOwnedString(LookupMessage(MSI_EA6), item.DisplayName(0).c_str(), item.optionCount).c_str(), tooltipX, tooltipY,
                  nameColor, 0, 1);
  } else {
    tooltip->ShowTooltip(item.DisplayName(0).c_str(), tooltipX, tooltipY, nameColor, 0, 1);
  }
}

// OFFSET: 0x008F54C0
// FUNCTION: fn_12303
void UIExchangeWnd::OnRBtnDown(int x, int y) {
  ITEM_INFO item = this->ItemAt(x, y);
  if (item.itemIndex > 0) {
    if (UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND)) {
      window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
    }
  }
}

// OFFSET: 0x008D87F0
// FUNCTION: fn_12129
ITEM_INFO UIItemIdentifyWnd::GetItem(int index, int* found) {
  int position = 0;
  *found = 1;
  for (auto it = this->m_items.begin(); it != this->m_items.end(); ++it, ++position) {
    if (index == position) {
      return *it;
    }
  }

  *found = 0;
  ITEM_INFO empty(0);
  return empty;
}

// OFFSET: 0x008D7EA0
// FUNCTION: fn_45673
int UIItemIdentifyWnd::ItemAt(int x, int y) {
  if (x > this->geometry.width - 14 || x < 4 || y < 34 || y >= this->m_rows * 32 + 34) {
    return -1;
  }

  const int row = (y - 34) / 32;
  int visible = 0;
  int index = 0;
  for (std::list<ITEM_INFO>::iterator item = this->m_items.begin(); item != this->m_items.end(); ++item, ++index) {
    if (index >= this->m_scroll * this->m_columns) {
      if (visible == this->m_columns * row) {
        return index;
      }
      ++visible;
    }
  }
  return -1;
}

// OFFSET: 0x008D7F30
// FUNCTION: fn_12125
ITEM_INFO UIItemIdentifyWnd::GetSelectedItem(int* found) {
  return this->GetItem(this->m_selected, found);
}

// OFFSET: 0x008D7420
// FUNCTION: fn_52336
bool UIItemIdentifyWnd::GetItemIndices(std::uint16_t* indices) {
  if (indices == nullptr) {
    return false;
  }

  std::list<ITEM_INFO>::iterator end = this->m_items.end();
  for (std::list<ITEM_INFO>::iterator item = this->m_items.begin(); item != end; ++item) {
    *indices++ = static_cast<std::uint16_t>(item->itemIndex);
  }
  return true;
}

// OFFSET: 0x0090A0E0
// FUNCTION: fn_12413
void UIWhisperWnd::StoreInfo() {
  if (this->placement) {
    this->placement->width = this->geometry.width;
    this->placement->height = this->geometry.height;
    this->placement->x = this->geometry.x;
    this->placement->y = this->geometry.y;
  }
  g_windowMgr.UnregisterNamedWindow(this->m_target);
}

// OFFSET: 0x008D88F0
// FUNCTION: fn_12130
ITEM_INFO UInCashWnd::ItemAt(int x, int y) {
  if (x < 64 || x > 620 || y < 50 || y > this->m_listHeight + 440) {
    return ITEM_INFO(0);
  }

  int index;
  if (x < 252) {
    index = 0;
    for (int row = 0; row < 4; ++row) {
      if (y >= this->m_listTop + row * this->m_rowHeight && y <= this->m_listTop + (row + 1) * this->m_rowHeight) {
        index = row + (this->m_page - 1) * 8;
        int count = g_session.GetInventoryCategorySize(this->m_tab);
        if (this->m_tab == NCASH_BUTTON_TAB_BARGAIN) {
          count = static_cast<int>(this->items.size());
        }
        if (count > index) {
          this->m_selected = row;
          break;
        }
        return ITEM_INFO(0);
      }
    }
    std::list<ITEM_INFO>::iterator it = this->items.begin();
    for (int step = 0; step < index; ++step) {
      ++it;
    }
    return it != this->items.end() ? *it : ITEM_INFO(0);
  } else {
    if (x < 444) {
      index = 0;
      for (int row = 0; row < 4; ++row) {
        if (y >= this->m_listTop + row * this->m_rowHeight && y <= this->m_listTop + (row + 1) * this->m_rowHeight) {
          index = this->m_page * 8 - 4 + row;
          int count = g_session.GetInventoryCategorySize(this->m_tab);
          if (this->m_tab == NCASH_BUTTON_TAB_BARGAIN) {
            count = static_cast<int>(this->items.size());
          }
          if (count <= index) {
            return ITEM_INFO(0);
          }
          this->m_selected = row + 4;
          break;
        }
      }
      std::list<ITEM_INFO>::iterator it = this->items.begin();
      for (int step = 0; step < index; ++step) {
        ++it;
      }
      return it != this->items.end() ? *it : ITEM_INFO(0);
    } else {
      index = 0;
      for (int row = 0; row < 4; ++row) {
        if (y >= this->m_listTop + row * this->m_rowHeight && y <= this->m_listTop + (row + 1) * this->m_rowHeight) {
          index = this->m_firstOther + row;
          this->m_selected = index;
          if (g_session.GetNumPurchaseItems() <= this->m_selected) {
            return ITEM_INFO(0);
          }
          break;
        }
      }
      index = this->m_selected;
      std::list<ITEM_INFO>::iterator it = this->m_otherItems.begin();
      for (int step = 0; step < index; ++step) {
        ++it;
      }
      this->m_selected = ~index;
      return it != this->m_otherItems.end() ? *it : ITEM_INFO(0);
    }
  }
}

// OFFSET: 0x008F3A80
// FUNCTION: fn_12279
void UInCashWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    this->UIFrameWnd::OnLBtnDown(x, y);
  }

  ITEM_INFO item = this->ItemAt(x, y);
  if (item.itemIndex > 0) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    if (this->m_selected < 0) {
      this->m_selected = ~this->m_selected;
      mode->BeginDragItem(DRAG_ITEM_PURCHASE_CART, item, 1, -1);
    } else {
      this->m_dragTab = item.bindOnEquip;
      mode->BeginDragItem(DRAG_ITEM_STORAGE, item, 1, -1);
    }
  }
}

// OFFSET: 0x008F58C0
// FUNCTION: fn_12306
void UInCashWnd::OnRBtnDown(int x, int y) {
  ITEM_INFO item = this->ItemAt(x, y);
  if (item.itemIndex > 0 && this->m_selected >= 0) {
    g_windowMgr.EnsureWindow(WID_ITEMCOLLECTIONWND)->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&item), 0, 0, 0);
  }
}

// OFFSET: 0x008C6E20
// FUNCTION: fn_11923
UIAutoMessageWnd::UIAutoMessageWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x008CA3A0
// FUNCTION: fn_48428
UIAutoMessageWnd::~UIAutoMessageWnd() = default;

// OFFSET: 0x008C6E80
// FUNCTION: fn_11924
UIBabyAcceptWnd2::UIBabyAcceptWnd2()
    : UIExchangeAcceptWnd() {
}

// OFFSET: 0x008CA3F0
// FUNCTION: fn_48506
UIBabyAcceptWnd2::~UIBabyAcceptWnd2() = default;

// OFFSET: 0x008C6F10
// FUNCTION: fn_11925
UIBabyAcceptWnd::UIBabyAcceptWnd()
    : UIExchangeAcceptWnd() {
}

// OFFSET: 0x008CA460
// FUNCTION: fn_48508
UIBabyAcceptWnd::~UIBabyAcceptWnd() = default;

// OFFSET: 0x008C7630
// FUNCTION: fn_11935
UIComboBoxIDWnd::UIComboBoxIDWnd()
    : UIFrameWnd(0), m_list(nullptr), m_owner(nullptr) {
}

// OFFSET: 0x008CA870
// FUNCTION: fn_48429
UIComboBoxIDWnd::~UIComboBoxIDWnd() = default;

// OFFSET: 0x008C76A0
// FUNCTION: fn_11936
UIComboBoxWnd::UIComboBoxWnd()
    : UIFrameWnd(0), m_list(nullptr), m_owner(nullptr) {
}

// OFFSET: 0x008CA8C0
// FUNCTION: fn_48430
UIComboBoxWnd::~UIComboBoxWnd() = default;

// OFFSET: 0x008C77A0
// FUNCTION: fn_11938
UIDisconnectedServerMsgWnd::UIDisconnectedServerMsgWnd()
    : UIFrameWnd(0), m_viewer(nullptr) {
}

// OFFSET: 0x008CA980
// FUNCTION: fn_48431
UIDisconnectedServerMsgWnd::~UIDisconnectedServerMsgWnd() = default;

// OFFSET: 0x008CA9D0
// FUNCTION: fn_48458
UIEmailAddressWnd::~UIEmailAddressWnd() = default;

// OFFSET: 0x008CABF0
// FUNCTION: fn_48459
UIGraffiStrboxWnd::~UIGraffiStrboxWnd() = default;

// OFFSET: 0x008C82D0
// FUNCTION: fn_11951
UILoadingWnd::UILoadingWnd()
    : UIFrameWnd(0), m_progressBar(nullptr) {
}

// OFFSET: 0x008CB040
// FUNCTION: fn_48432
UILoadingWnd::~UILoadingWnd() = default;

// OFFSET: 0x008C8650
// FUNCTION: fn_11957
UINoticeConfirmWnd::UINoticeConfirmWnd()
    : UIFrameWnd(0), m_event(28) {
}

// OFFSET: 0x008CB2F0
// FUNCTION: fn_48433
UINoticeConfirmWnd::~UINoticeConfirmWnd() = default;

// OFFSET: 0x008C8770
// FUNCTION: fn_11959
UINotifyLevelUpWnd::UINotifyLevelUpWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x008CB3E0
// FUNCTION: fn_48434
UINotifyLevelUpWnd::~UINotifyLevelUpWnd() = default;

// OFFSET: 0x00A8A110
// FUNCTION: fn_51352
UINotifyJobLevelUpWnd::~UINotifyJobLevelUpWnd() = default;

// OFFSET: 0x008C87D0
// FUNCTION: fn_11960
UINotifyQuestWnd::UINotifyQuestWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x008CB430
// FUNCTION: fn_48435
UINotifyQuestWnd::~UINotifyQuestWnd() = default;

// OFFSET: 0x008C8830
// FUNCTION: fn_11961
UINpcEditDialogWnd::UINpcEditDialogWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x008CB480
// FUNCTION: fn_47518
UINpcEditDialogWnd::~UINpcEditDialogWnd() = default;

// OFFSET: 0x008C8890
// FUNCTION: fn_11962
UINpcTextEditDialogWnd::UINpcTextEditDialogWnd()
    : UINpcEditDialogWnd(), m_tagCtrl(nullptr) {
}

// OFFSET: 0x008CB4D0
// FUNCTION: fn_48596
UINpcTextEditDialogWnd::~UINpcTextEditDialogWnd() {
  delete this->m_tagCtrl;
}

// OFFSET: 0x008C8B50
// FUNCTION: fn_11968
UIProhibitListWnd::UIProhibitListWnd()
    : UIFrameWnd(0), m_count(0) {
}

// OFFSET: 0x008CB730
// FUNCTION: fn_48437
UIProhibitListWnd::~UIProhibitListWnd() = default;

// OFFSET: 0x008C8BB0
// FUNCTION: fn_11969
UIQuitWnd::UIQuitWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x008CB780
// FUNCTION: fn_48450
UIQuitWnd::~UIQuitWnd() = default;

// OFFSET: 0x008C8C10
// FUNCTION: fn_11970
UIRestartWnd::UIRestartWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x008CB7D0
// FUNCTION: fn_48451
UIRestartWnd::~UIRestartWnd() = default;

// OFFSET: 0x008C93D0
// FUNCTION: fn_11980
UITipOfTheDayWnd::UITipOfTheDayWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x008CBC10
// FUNCTION: fn_48452
UITipOfTheDayWnd::~UITipOfTheDayWnd() = default;

// OFFSET: 0x008C9560
// FUNCTION: fn_11982
UIToolTipWnd::UIToolTipWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x008CBCD0
// FUNCTION: fn_48453
UIToolTipWnd::~UIToolTipWnd() = default;

// OFFSET: 0x008C95C0
// FUNCTION: fn_11983
UIWaitWnd::UIWaitWnd()
    : UIFrameWnd(0), m_button(nullptr) {
}

// OFFSET: 0x008CBD20
// FUNCTION: fn_48454
UIWaitWnd::~UIWaitWnd() = default;

// OFFSET: 0x008C9990
// FUNCTION: fn_11987
UInCash_CallWnd::UInCash_CallWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x008CBEF0
// FUNCTION: fn_48455
UInCash_CallWnd::~UInCash_CallWnd() = default;

// OFFSET: 0x008C8F00
// FUNCTION: fn_11973
UISelectCartWnd::UISelectCartWnd()
    : UIFrameWnd(0), identity(0), cartTypes() {
}

// OFFSET: 0x0090A1C0
// FUNCTION: fn_49126
void UIStorePasswordInputWnd::SetInputStage(int stage, int inputY, int digitCount, int maskX, bool clearCurrent, bool clearNew, bool clearConfirm) {
  this->passwordStage = stage;
  this->activeInputY = inputY;
  this->inputDigitCount = digitCount;
  this->maskTextX = maskX;
  if (clearCurrent) {
    std::memset(this->currentPassword, 0, sizeof(this->currentPassword));
  }
  if (clearNew) {
    std::memset(this->newPassword, 0, sizeof(this->newPassword));
  }
  if (clearConfirm) {
    std::memset(this->confirmPassword, 0, sizeof(this->confirmPassword));
  }
}

// OFFSET: 0x008C9280
// FUNCTION: fn_11979
UIStorePasswordInputWnd::UIStorePasswordInputWnd()
    : UIFrameWnd(0), unknown_00BC(-1), unknown_00C0(2) {
  std::memset(this->currentPassword, 0, sizeof(this->currentPassword));
  std::memset(this->newPassword, 0, sizeof(this->newPassword));
  std::memset(this->confirmPassword, 0, sizeof(this->confirmPassword));
  this->maskTextX = 0;
  this->isChangingPassword = 0;
  this->passwordStage = PASSWORD_INPUT_CURRENT;
  this->inputDigitCount = 0;
  this->activeInputY = 40;
  this->currentPasswordY = 40;
  this->newPasswordY = 80;
  this->confirmPasswordY = 119;
  if (g_session.m_passwordInputAlternate) {
    this->SetInputStage(PASSWORD_INPUT_NEW, 80, 0, 0, true, true, true);
  }
}

// OFFSET: 0x008CBBC0
// FUNCTION: fn_11999
UIStorePasswordInputWnd::~UIStorePasswordInputWnd() = default;

// OFFSET: 0x008C8D40
// FUNCTION: fn_11972
UISecondPasswordInputWnd::UISecondPasswordInputWnd()
    : UIStorePasswordInputWnd(), passwordLength(4), inputMode(0), unknown_0120(0), instructionText(nullptr) {
  constexpr int keypadButtonCount = sizeof(this->keypadButtons) / sizeof(this->keypadButtons[0]);
  for (int i = 0; i < keypadButtonCount; ++i) {
    this->keypadButtons[i] = nullptr;
  }
  this->actionButtons[0] = nullptr;
  this->actionButtons[1] = nullptr;
  this->actionButtons[2] = nullptr;
}

// OFFSET: 0x008C8F80
// FUNCTION: fn_11974
UISkillDescribeWnd::UISkillDescribeWnd()
    : UIFrameWnd(0), m_text(nullptr) {
}

// OFFSET: 0x008CB970
// FUNCTION: fn_51201
UISkillDescribeWnd::~UISkillDescribeWnd() = default;

// OFFSET: 0x008C9430
// FUNCTION: fn_11981
UITipboxWnd::UITipboxWnd()
    : UIFrameWnd(0), searchEdit(0), searchResults(0),
      tipViewer(0), m_pageText(nullptr), m_pageTotalText(nullptr), previousButton(0), nextButton(0), tagButton(0), m_buildTime(0), m_frameTime(0),
      refreshPending(false), showAtStartup(0) {
  this->m_titleTexts[0] = 0;
  this->m_titleTexts[1] = 0;
}

// OFFSET: 0x008CBC60
// FUNCTION: fn_48601
UITipboxWnd::~UITipboxWnd() = default;

// OFFSET: 0x008C86B0
// FUNCTION: fn_11958
UINotifyItemObtainWnd::UINotifyItemObtainWnd()
    : UIFrameWnd(0), m_identified(false) {
}

// OFFSET: 0x008CB340
// FUNCTION: fn_48600
UINotifyItemObtainWnd::~UINotifyItemObtainWnd() = default;

// OFFSET: 0x008C7CB0
// FUNCTION: fn_11943
UIItemCollectionWnd::UIItemCollectionWnd()
    : UIFrameWnd(0), m_helpButton(nullptr) {
  this->m_placement = nullptr;
  this->m_item.Reset();
  this->m_petRenamed = 0;
  this->m_petLevel = -1;
  this->m_petHunger = -1;
  this->m_petFriendly = -1;
  this->m_petAccessory = 0xFFFF;
  this->m_previewTick = 0;
  this->m_closeButton = nullptr;
  this->m_compare = 0;
  this->m_optionCount = 0;
  this->m_moveInfo = nullptr;
  this->m_withdrawButton = 0;
  this->m_extraHeight = 0;
}

// OFFSET: 0x008C7570
// FUNCTION: fn_11933
UICombinedCardItemCollectionWnd::UICombinedCardItemCollectionWnd()
    : UIItemCollectionWnd(), m_cardPlacement(nullptr) {
}

// OFFSET: 0x008CA7B0
// FUNCTION: fn_51103
UICombinedCardItemCollectionWnd::~UICombinedCardItemCollectionWnd() {
  g_windowMgr.CloseWindow(WID_COMBINEDCARDITEMCOLLECTION_COMPARISONWND);
}

// OFFSET: 0x008C75D0
// FUNCTION: fn_11934
UICombinedCardItemCollection_ComparisonWnd::UICombinedCardItemCollection_ComparisonWnd()
    : UIItemCollectionWnd() {
}

// OFFSET: 0x008CA820
// FUNCTION: fn_48457
UICombinedCardItemCollection_ComparisonWnd::~UICombinedCardItemCollection_ComparisonWnd() = default;

// OFFSET: 0x008C7E40
// FUNCTION: fn_11944
UIItemCollection_ComparisonWnd::UIItemCollection_ComparisonWnd()
    : UIItemCollectionWnd() {
}

// OFFSET: 0x008CAD20
// FUNCTION: fn_48456
UIItemCollection_ComparisonWnd::~UIItemCollection_ComparisonWnd() = default;

// OFFSET: 0x008C7070
// FUNCTION: fn_11927
UICardItemIllustWnd::UICardItemIllustWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x008CA530
// FUNCTION: fn_46441
UICardItemIllustWnd::~UICardItemIllustWnd() = default;

// OFFSET: 0x008C8390
// FUNCTION: fn_11953
UIMenuWnd::UIMenuWnd()
    : UIFrameWnd(0), m_menuId(10041), m_selected(-1), m_itemHeight(14), m_targetWindowId(0), m_ignoreRelease(0) {
}

// OFFSET: 0x008CB120
// FUNCTION: fn_48582
UIMenuWnd::~UIMenuWnd() = default;

// OFFSET: 0x008C85A0
// FUNCTION: fn_11956
UIMonsterDisplayWnd::UIMonsterDisplayWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x008CB280
// FUNCTION: fn_46447
UIMonsterDisplayWnd::~UIMonsterDisplayWnd() = default;

// OFFSET: 0x008C8900
// FUNCTION: fn_11963
UIPartyInvitationToWnd::UIPartyInvitationToWnd()
    : UIPartySettingWnd() {
}

// OFFSET: 0x008CB550
// FUNCTION: fn_46448
UIPartyInvitationToWnd::~UIPartyInvitationToWnd() {
}

// OFFSET: 0x008E60A0
// FUNCTION: fn_12191
void UIPartySettingWnd::OnCreate(int width, int height) {
  this->m_expShare = g_session.partyExpShare == EXP_CHANGE_IMPOSSIBLE ? 0 : g_session.partyExpShare;
  this->m_itemShare = g_session.partyItemCollect;
  this->m_itemDistribute = PARTY_ITEM_SHARE_INDIVIDUAL;
  g_session.partyItemDistribute = PARTY_ITEM_SHARE_INDIVIDUAL;

  if (height == 245) {
    this->m_mode = PARTY_SETTING_LAYOUT_EXP_SHARE;
  } else if (height == 180) {
    this->m_mode = PARTY_SETTING_LAYOUT_PARTY_COUNT;
  } else if (height == 220) {
    this->m_mode = PARTY_SETTING_LAYOUT_CREATE;
  }

  if (this->m_mode == PARTY_SETTING_LAYOUT_EXP_SHARE) {
    const char* texts[2] = {LookupMessage(MSI_EXPDIV1), LookupMessage(MSI_EXPDIV2)};
    for (int i = 0, y = 42; y < 82; ++i, y += 20) {
      this->m_expShareButtons[i] = new UIRadioBtn();
      this->m_expShareButtons[i]->SetSize(160, g_serviceType == ServiceBrazil ? 17 : 12);
      this->m_expShareButtons[i]->Move(20, y);
      this->m_expShareButtons[i]->SetText(texts[i]);
      this->m_expShareButtons[i]->SendMsg(this, UM_SETSTATE, this->m_expShare == i, 0, 0, 0);
      this->AddChild(this->m_expShareButtons[i]);
      if (g_session.partyLeader == 0) {
        this->m_expShareButtons[i]->enabled = 0;
      }
    }
  } else if (this->m_mode == PARTY_SETTING_LAYOUT_CREATE) {
    this->m_nameEdit = new UIEditCtrl();
    this->m_nameEdit->SetSize(100, 20);
    this->m_nameEdit->Move(20, 38);
    this->m_nameEdit->maximum = 23;
    this->m_nameEdit->Background(230, 230, 230);
    this->AddChild(this->m_nameEdit);
  }

  {
    const char* texts[2] = {LookupMessage(MSI_ITEMCOLLECT1), LookupMessage(MSI_ITEMCOLLECT2)};
    for (int i = 0, offset = 0; offset < 40; ++i, offset += 20) {
      this->m_itemShareButtons[i] = new UIRadioBtn();
      this->m_itemShareButtons[i]->SetSize(160, g_serviceType == ServiceBrazil ? 17 : 12);
      this->m_itemShareButtons[i]->SetText(texts[i]);
      this->m_itemShareButtons[i]->Move(20, this->m_mode + offset + 37);
      this->m_itemShareButtons[i]->SendMsg(this, UM_SETSTATE, this->m_itemShare == i, 0, 0, 0);
      this->m_itemShareButtons[i]->enabled = g_session.PartyCount() == 0;
      if (g_session.partyLeader != 0) {
        this->m_itemShareButtons[i]->enabled = 1;
      }
      this->AddChild(this->m_itemShareButtons[i]);
    }
  }

  this->m_itemDistributeButton = new UIRadioBtn();
  this->m_itemDistributeButton->SetSize(160, g_serviceType == ServiceBrazil ? 17 : 12);
  this->m_itemDistributeButton->Move(20, this->m_mode + 102);
  this->m_itemDistributeButton->SetText(LookupMessage(MSI_ITEMDIV1));
  this->m_itemDistributeButton->SendMsg(this, UM_SETSTATE, 1, 0, 0, 0);
  this->m_itemDistributeButton->enabled = g_session.PartyCount() == 0;
  if (g_session.partyLeader != 0) {
    this->m_itemDistributeButton->enabled = 1;
  }
  this->AddChild(this->m_itemDistributeButton);

  this->m_message0 = ID_OK;

  if (0) {
    this->AddChild(new UIRadioBtn());
    this->AddChild(new UIRadioBtn());
  }

  {
    const std::string prefix("유저인터페이스\\");
    const char* names[2][3] = {{"btn_ok", "btn_ok_a", "btn_ok_b"}, {"btn_cancel", "btn_cancel_a", "btn_cancel_b"}};
    int ids[2] = {ID_OK, ID_CANCEL};
    int positions[2][2] = {{this->geometry.width - 92, this->geometry.height - 24}, {this->geometry.width - 46, this->geometry.height - 24}};

    constexpr int buttonCount = sizeof(names) / sizeof(names[0]);
    for (int i = 0; i < buttonCount; ++i) {
      auto* button = new UIBitmapButton();
      button->SetBitmap((prefix + names[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
      button->SetBitmap((prefix + names[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
      button->SetBitmap((prefix + names[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
      button->SetSize(button->BitmapWidth(), button->BitmapHeight());
      button->Move(positions[i][0], positions[i][1]);
      button->SetId(ids[i]);
      this->AddChild(button);
    }
  }

  this->AddCloseButton("Alt+P", 0);
  if (this->m_mode == PARTY_SETTING_LAYOUT_CREATE) {
    g_windowMgr.SetFocus(this->m_nameEdit);
  }
}

// OFFSET: 0x008C8980
// FUNCTION: fn_11964
UIPartySettingWnd::UIPartySettingWnd()
    : UIFrameWnd(0) {
  this->m_mode = PARTY_SETTING_LAYOUT_DEFAULT;
  this->m_placement = nullptr;
}

// OFFSET: 0x008CB5B0
// FUNCTION: fn_46449
UIPartySettingWnd::~UIPartySettingWnd() = default;

// OFFSET: 0x008C8AB0
// FUNCTION: fn_11967
UIPetTamingDeceiveWnd::UIPetTamingDeceiveWnd()
    : UIFrameWnd(0), m_delay(1), m_state(0), m_tick(0), m_frame(-1), m_maxDelay(10000), m_started(0) {
  this->m_finishTime = 0xFFFFFFFF;
}

// OFFSET: 0x008CB6E0
// FUNCTION: fn_48436
UIPetTamingDeceiveWnd::~UIPetTamingDeceiveWnd() = default;

// OFFSET: 0x008C9060
// FUNCTION: fn_11975
UISkillNameChangeWnd::UISkillNameChangeWnd()
    : UIFrameWnd(0) {
}

// OFFSET: 0x008CB9F0
// FUNCTION: fn_48589
UISkillNameChangeWnd::~UISkillNameChangeWnd() = default;

// OFFSET: 0x008C7710
// FUNCTION: fn_11937
UICoupleAcceptWnd::UICoupleAcceptWnd()
    : UIExchangeAcceptWnd() {
}

// OFFSET: 0x008CA910
// FUNCTION: fn_48509
UICoupleAcceptWnd::~UICoupleAcceptWnd() = default;

// OFFSET: 0x008C8120
// FUNCTION: fn_11948
UIJoinFriendAcceptWnd::UIJoinFriendAcceptWnd()
    : UIExchangeAcceptWnd() {
}

// OFFSET: 0x008CAEF0
// FUNCTION: fn_48510
UIJoinFriendAcceptWnd::~UIJoinFriendAcceptWnd() = default;

// OFFSET: 0x008C81B0
// FUNCTION: fn_11949
UIJoinGuildAcceptWnd::UIJoinGuildAcceptWnd()
    : UIExchangeAcceptWnd() {
}

// OFFSET: 0x008CAF60
// FUNCTION: fn_48511
UIJoinGuildAcceptWnd::~UIJoinGuildAcceptWnd() = default;

// OFFSET: 0x008FE310
// FUNCTION: fn_12352
int UIJoinGuildAcceptWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    this->RecordResponse(static_cast<int>(a), b, c, d);
    switch (a) {
    case ID_OK:
      g_windowMgr.CloseWindow(WID_JOINGUILDACCEPTWND);
      g_windowMgr.CloseWindow(WID_GUILDTIPWND);
      g_windowMgr.CloseWindow(WID_CREATEGUILDWND_MODE_0);
      g_windowMgr.CloseWindow(WID_GUILDHELPERWND);
      g_modeMgr.currentMode->SendMsg(MM_JOIN_GUILD, this->identity, 1, 0, 0);
      break;
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_JOINGUILDACCEPTWND);
      g_modeMgr.currentMode->SendMsg(MM_JOIN_GUILD, this->identity, 0, 0, 0);
      break;
    }
    break;
  case UM_SET_JOIN_GUILD_MSG: {
    char name[260] = {};
    strcpy_s(name, sizeof(name), reinterpret_cast<const char*>(b));
    if (g_forbiddenWords.Contains(name) == true) {
      std::string masked = "";
      g_forbiddenWords.Mask(name, &masked);
    }

    this->identity = static_cast<std::uint32_t>(a);
    std::string text = "(";
    text += name;
    text += ")";
    text += LookupMessage(MSI_SUGGEST_JOIN_GUILD);
    this->viewer->Clear();
    this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text.c_str()), 38, 0, 0);
    break;
  }
  case UM_REPLAY_FRAMED_DATA: {
    const auto* bytes = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    std::memcpy(&header, bytes, sizeof(header));
    unsigned offset = 6;
    if (REPLAY_CHUNK_JOIN_GUILD_ACCEPT_BEGIN != header.id) {
      break;
    }
    bool scanning = true;
    while (scanning && static_cast<unsigned>(b) > offset) {
      std::memcpy(&header, bytes + offset, sizeof(header));
      offset += 6;
      switch (header.id) {
      case REPLAY_CHUNK_JOIN_GUILD_ACCEPT_END:
        scanning = false;
        break;
      case REPLAY_CHUNK_JOIN_GUILD_ACCEPT_TEXT: {
        char name[260] = {};
        std::memcpy(name, bytes + offset, header.bytes);
        offset += header.bytes;
        this->SendMsg(nullptr, UM_SET_JOIN_GUILD_MSG, 0, reinterpret_cast<std::intptr_t>(name), 0, 0);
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
    return this->UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
  return 0;
}

// OFFSET: 0x008C8510
// FUNCTION: fn_11955
UIMixAcceptWnd::UIMixAcceptWnd()
    : UIExchangeAcceptWnd() {
}

// OFFSET: 0x008CB210
// FUNCTION: fn_48513
UIMixAcceptWnd::~UIMixAcceptWnd() = default;

// OFFSET: 0x008C9160
// FUNCTION: fn_11977
UIStarPlaceAcceptWnd::UIStarPlaceAcceptWnd()
    : UIExchangeAcceptWnd() {
}

// OFFSET: 0x008CBB00
// FUNCTION: fn_48514
UIStarPlaceAcceptWnd::~UIStarPlaceAcceptWnd() = default;

// OFFSET: 0x008C97F0
// FUNCTION: fn_11985
UIYourItemWnd::UIYourItemWnd()
    : UIExchangeAcceptWnd() {
}

// OFFSET: 0x008CBE00
// FUNCTION: fn_48516
UIYourItemWnd::~UIYourItemWnd() = default;

// OFFSET: 0x008C8C70
// FUNCTION: fn_11971
UISayDialogWnd::UISayDialogWnd()
    : UIFrameWnd(0) {
  this->m_viewer = nullptr;
  this->m_placement = nullptr;
}

// OFFSET: 0x008CB820
// FUNCTION: fn_51105
UISayDialogWnd::~UISayDialogWnd() {
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode) {
    mode->isOnQuest = 0;
  }
}

// OFFSET: 0x008E3CD0
// FUNCTION: fn_12184
void UINoticeConfirmWnd::OnCreate(int width, int height) {
  const std::string prefix("유저인터페이스\\");
  const char* names[2][3] = {{"btn_ok", "btn_ok_a", "btn_ok_b"}, {"btn_cancel", "btn_cancel_a", "btn_cancel_b"}};
  int ids[2] = {ID_OK, ID_CANCEL};
  int positions[2][2] = {{189, 96}, {234, 96}};

  constexpr int buttonCount = sizeof(names) / sizeof(names[0]);
  for (int i = 0; i < buttonCount; ++i) {
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + names[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + names[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + names[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(positions[i][0], positions[i][1]);
    button->SetId(ids[i]);
    this->AddChild(button);
  }

  this->m_message0 = ID_OK;
  this->m_viewer = new UITextViewer();
  this->m_viewer->Configure(10, 22, width - 20, height - 55, 0);
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  const COLORREF rgb = RGB(red, green, blue);
  this->m_viewer->SetBackgroundColor(0xFF000000u | rgb);
  this->AddChild(this->m_viewer);
  const char* text = LookupMessage(MSI_DO_YOU_AGREE);
  this->m_viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text), 38, 0, 0);
}

// OFFSET: 0x008E4390
// FUNCTION: fn_12186
void UINotifyLevelUpWnd::OnCreate(int, int) {
  int positions[3] = {0};
  int ids[3] = {192};
  const char* names[8] = {"lv_up"};
  const std::string prefix("유저인터페이스\\basic_interface\\");

  for (int i = 0; i < 1; ++i) {
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + names[i] + "_off.bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + names[i] + "_off.bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + names[i] + "_on.bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(0, positions[i]);
    button->SetId(ids[i]);
    this->AddChild(button);
  }
}

// OFFSET: 0x008E4970
// FUNCTION: fn_12187
void UINotifyQuestWnd::OnCreate(int, int) {
  int positions[3] = {0};
  int ids[3] = {192};
  const char* names[8] = {"quest"};
  const std::string prefix("유저인터페이스\\basic_interface\\");

  for (int i = 0; i < 1; ++i) {
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + names[i] + "_off.bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + names[i] + "_off.bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + names[i] + "_on.bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(0, positions[i]);
    button->SetId(ids[i]);
    this->AddChild(button);
  }
}

// OFFSET: 0x008E4F50
// FUNCTION: fn_12188
void UINpcEditDialogWnd::OnCreate(int, int) {
  this->edit = new UIEditCtrl();
  this->edit->SetSize(this->geometry.width - 77, 16);
  this->edit->Move(15, 22);
  this->edit->maximum = 12;
  this->edit->Background(232, 232, 232);
  this->edit->SetText("0");
  this->AddChild(this->edit);
  g_windowMgr.SetFocus(this->edit);
  this->edit->SelectAll();

  {
    const std::string prefix("유저인터페이스\\");
    const int x = this->geometry.width - 55;
    const int y = this->geometry.height - 32;
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + "btn_ok" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + "btn_ok_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + "btn_ok_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(x, y);
    button->SetId(ID_OK);
    this->AddChild(button);
  }
  this->npcId = -1;
  this->m_message0 = ID_OK;
}

// OFFSET: 0x008E54B0
// FUNCTION: fn_12189
void UINpcTextEditDialogWnd::OnCreate(int, int) {
  this->edit = new UIEditCtrl();
  this->edit->SetSize(this->geometry.width - 77, 16);
  this->edit->Move(15, 22);
  this->edit->maximum = 70;
  this->edit->Background(232, 232, 232);
  this->edit->SetText("");
  this->AddChild(this->edit);
  this->edit->SetId(ID_NPC_TEXT_EDIT);
  g_windowMgr.SetFocus(this->edit);
  this->edit->SelectAll();

  {
    const std::string prefix("유저인터페이스\\");
    const int x = this->geometry.width - 55;
    const int y = this->geometry.height - 32;
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + "btn_ok" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + "btn_ok_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + "btn_ok_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(x, y);
    button->SetId(ID_OK);
    this->AddChild(button);
  }
  this->npcId = -1;
  this->m_message0 = ID_OK;
}
// OFFSET: 0x008E7660
// FUNCTION: fn_12195
void UIQuitWnd::OnCreate(int, int) {
  const std::string prefix("유저인터페이스\\");
  const char* names[3][3] = {{"esc_01a", "esc_01b", "esc_01c"}, {"esc_03a", "esc_03b", "esc_03c"}, {"esc_02a", "esc_02b", "esc_02c"}};
  int ids[3] = {ID_RESTART, ID_EXIT, ID_CANCEL};
  int positions[3][3] = {{29, 30}, {29, 61}, {29, 96}};

  constexpr int buttonCount = sizeof(names) / sizeof(names[0]);
  for (int i = 0; i < buttonCount; ++i) {
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + names[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + names[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + names[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(positions[i][0], positions[i][1]);
    button->SetId(ids[i]);
    this->AddChild(button);
  }

  this->m_message0 = ID_EXIT;
}

// OFFSET: 0x008E7CB0
// FUNCTION: fn_12196
void UIRestartWnd::OnCreate(int, int) {
  const std::string prefix("유저인터페이스\\");
  int ids[4] = {ID_RESTART, ID_TO_CHARACTER_SELECT, ID_QUIT, ID_CANCEL};
  const char* names[4][4] = {
    {"esc_04a", "esc_04b", "esc_04c", nullptr},
    {"esc_01a", "esc_01b", "esc_01c", nullptr},
    {"esc_03a", "esc_03b", "esc_03c", nullptr},
    {"esc_02a", "esc_02b", "esc_02c", nullptr}
  };
  int positions[4][4] = {{29, 22, 0, 0}, {29, 45, 0, 0}, {29, 68, 0, 0}, {29, 96, 0, 0}};

  constexpr int buttonCount = sizeof(names) / sizeof(names[0]);
  for (int i = 0; i < buttonCount; ++i) {
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + names[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + names[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + names[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(positions[i][0], positions[i][1]);
    button->SetId(ids[i]);
    this->AddChild(button);
  }

  this->m_message0 = ID_TO_CHARACTER_SELECT;
}

// OFFSET: 0x008EAE30
// FUNCTION: fn_12206
void UIWaitWnd::OnCreate(int width, int height) {
  this->m_button = new UIBitmapButton();
  this->m_button->SetBitmap("유저인터페이스\\btn_cancel.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_button->SetBitmap("유저인터페이스\\btn_cancel_a.bmp", BUTTON_STATE_HOVER, 0);
  this->m_button->SetBitmap("유저인터페이스\\btn_cancel_b.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_button->SetSize(this->m_button->BitmapWidth(), this->m_button->BitmapHeight());
  this->m_button->Move((width - this->m_button->BitmapWidth()) / 2, 50);
  this->m_button->SetId(ID_CANCEL);
  this->m_button->SetTooltip("");
  this->AddChild(this->m_button);

  this->m_textViewer = new UITextViewer();
  this->m_textViewer->Configure(10, 22, width - 20, height - 55, 0);
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  this->m_textViewer->SetBackgroundColor(0xFF000000u | RGB(red, green, blue));
  this->AddChild(this->m_textViewer);
  const char* message = LookupMessage(MSI_PLEASE_BE_PATIENT);
  this->m_textViewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(message), 38, 0, 0);
}

namespace {
#pragma pack(push, 1)
  struct WearEquipPacket {
    /* 0000 */ std::int16_t packetType;
    /* 0002 */ std::uint16_t index;
    /* 0004 */ std::int32_t location;
  };
#pragma pack(pop)
}

// OFFSET: 0x008E5A20
// FUNCTION: fn_12190
void UIPartyInvitationToWnd::OnCreate(int, int) {
  this->m_edit = new UIEditCtrl();
  this->m_edit->SetSize(120, 20);
  this->m_edit->Move(20, 42);
  this->m_edit->maximum = 23;
  this->m_edit->Background(230, 230, 230);
  this->AddChild(this->m_edit);

  {
    const std::string prefix("유저인터페이스\\");
    int positions[2][2] = {{this->geometry.width - 92, this->geometry.height - 24}, {this->geometry.width - 46, this->geometry.height - 24}};
    const char* names[2][3] = {{"btn_ok", "btn_ok_a", "btn_ok_b"}, {"btn_cancel", "btn_cancel_a", "btn_cancel_b"}};
    int ids[2] = {ID_OK, ID_CANCEL};

    constexpr int buttonCount = sizeof(names) / sizeof(names[0]);
    for (int i = 0; i < buttonCount; ++i) {
      auto* button = new UIBitmapButton();
      button->SetBitmap((prefix + names[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
      button->SetBitmap((prefix + names[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
      button->SetBitmap((prefix + names[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
      button->SetSize(button->BitmapWidth(), button->BitmapHeight());
      button->Move(positions[i][0], positions[i][1]);
      button->SetId(ids[i]);
      this->AddChild(button);
    }
  }

  g_windowMgr.SetFocus(this->m_edit);
}

// OFFSET: 0x008F95F0
// FUNCTION: fn_12339
int UICoupleAcceptWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    switch (a) {
    case ID_OK:
      g_windowMgr.CloseWindow(WID_COUPLEACCEPTWND);
      g_modeMgr.currentMode->SendMsg(MM_JOIN_COUPLE, this->identity, 1, 0, 0);
      break;
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_COUPLEACCEPTWND);
      g_modeMgr.currentMode->SendMsg(MM_JOIN_COUPLE, this->identity, 0, 0, 0);
      break;
    }
    break;
  case UM_SET_COUPLE_MSG: {
    this->identity = static_cast<std::uint32_t>(a);
    std::string text = "(";
    text += reinterpret_cast<const char*>(b);
    text += ")";
    text += LookupMessage(MSI_SUGGEST_COUPLE);
    this->viewer->Clear();
    this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text.c_str()), 38, 0, 0);
    break;
  }
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
  return 0;
}

// OFFSET: 0x008FDE10
// FUNCTION: fn_12350
int UIItemParamChangeDisplayWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_SETINFO: {
    this->m_placement = reinterpret_cast<ItemParamChangeDisplayWndInfo*>(a);
    if (!this->m_placement->IsValid()) {
      this->m_placement->Reset();
    }
    this->Move(this->m_placement->x, this->m_placement->y);
    return 0;
  }
  case UM_PARAM: {
    this->SumEquippedStats();
    this->m_itemId = reinterpret_cast<const char*>(a);
    this->itemIndex = static_cast<int>(b);
    const ITEM_DESC& description = FindItemDescription(std::atoi(this->m_itemId.c_str()));
    if (description.descriptionValues.size() == 2) {
      this->itemParam = description.descriptionValues[0];
      this->itemSecondParam = description.descriptionValues[1];
    }
    this->equippedParam = 0;
    this->equippedSecondParam = 0;
    {
      ITEM_INFO equipped = this->FindEquippedItem(FindItemDescription(std::atoi(this->m_itemId.c_str())).descriptionFlags);
      if (equipped.itemIndex > 0) {
        const ITEM_DESC& equippedDescription = FindItemDescription(std::atoi(equipped.itemId.c_str()));
        if (equippedDescription.descriptionValues.size() == 2) {
          this->equippedParam = equippedDescription.descriptionValues[0];
          this->equippedSecondParam = equippedDescription.descriptionValues[1];
        }
      }
    }
    this->m_after = this->itemParam + this->m_before - this->equippedParam;
    this->m_afterSecond = this->itemSecondParam + this->m_beforeSecond - this->equippedSecondParam;
    this->Invalidate();
    return 0;
  }
  case UM_REFRESH: {
    this->SumEquippedStats();
    this->equippedParam = 0;
    this->equippedSecondParam = 0;
    {
      ITEM_INFO equipped = this->FindEquippedItem(FindItemDescription(std::atoi(this->m_itemId.c_str())).descriptionFlags);
      if (equipped.itemIndex > 0) {
        const ITEM_DESC& equippedDescription = FindItemDescription(std::atoi(equipped.itemId.c_str()));
        if (equippedDescription.descriptionValues.size() == 2) {
          this->equippedParam = equippedDescription.descriptionValues[0];
          this->equippedSecondParam = equippedDescription.descriptionValues[1];
        }
      }
    }
    this->m_after = this->itemParam + this->m_before - this->equippedParam;
    this->m_afterSecond = this->itemSecondParam + this->m_beforeSecond - this->equippedSecondParam;
    this->Invalidate();
    return 0;
  }
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
}

// OFFSET: 0x008FE0E0
// FUNCTION: fn_12351
int UIJoinFriendAcceptWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    this->RecordResponse(static_cast<int>(a), b, c, d);
    switch (a) {
    case ID_OK:
      g_windowMgr.CloseWindow(WID_JOINFRIENDACCEPTWND);
      g_modeMgr.currentMode->SendMsg(MM_JOIN_FRIEND, this->m_accountId, this->m_characterId, 1, 0);
      break;
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_JOINFRIENDACCEPTWND);
      g_modeMgr.currentMode->SendMsg(MM_JOIN_FRIEND, this->m_accountId, this->m_characterId, 0, 0);
      break;
    }
    break;
  case UM_SET_JOIN_FRIEND_MSG: {
    this->m_accountId = static_cast<int>(a);
    this->m_characterId = static_cast<int>(b);
    char text[128];
    std::sprintf(text, LookupMessage(MSI_SUGGEST_JOIN_FRIEND), reinterpret_cast<const char*>(c));
    this->viewer->Clear();
    this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text), 38, 0, 0);
    break;
  }
  case UM_REPLAY_FRAMED_DATA: {
    const auto* packet = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    std::memcpy(&header, packet, sizeof(header));
    unsigned offset = 6;
    if (REPLAY_CHUNK_JOIN_FRIEND_ACCEPT_BEGIN != header.id) {
      break;
    }
    bool scanning = true;
    while (scanning && static_cast<unsigned>(b) > offset) {
      std::memcpy(&header, packet + offset, sizeof(header));
      offset += 6;
      switch (header.id) {
      case REPLAY_CHUNK_JOIN_FRIEND_ACCEPT_END:
        scanning = false;
        break;
      case REPLAY_CHUNK_JOIN_FRIEND_ACCEPT_TEXT: {
        char name[260];
        std::memset(name, 0, sizeof(name));
        std::memcpy(name, packet + offset, header.bytes);
        offset += header.bytes;
        this->SendMsg(nullptr, UM_SET_JOIN_FRIEND_MSG, 0, 0, reinterpret_cast<std::intptr_t>(name), 0);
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

// OFFSET: 0x008FF640
// FUNCTION: fn_12358
int UIMixAcceptWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    switch (a) {
    case ID_OK: {
      CMode* mode = g_modeMgr.currentMode;
      g_windowMgr.CloseWindow(WID_ITEMSHOPWND2);
      g_windowMgr.CloseWindow(WID_ITEMSELLWND2);
      mode->SendMsg(MM_ITEMLISTWIN_RES, 0, 0, 0, 0);
      g_windowMgr.CloseWindow(WID_MIXACCEPTWND);
      g_session.ClearTradeItems();
      break;
    }
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_MIXACCEPTWND);
      break;
    }
    break;
  case UM_SET_BABY_MSG: {
    this->m_kind = static_cast<unsigned char>(a);
    std::string text;
    text = LookupMessage(MSI_MIX_ACCEPT);
    this->viewer->Clear();
    this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text.c_str()), 38, 0, 0);
    break;
  }
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
  return 0;
}

// OFFSET: 0x008FF910
// FUNCTION: fn_12361
int UINotifyItemObtainWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_SETINFO:
    this->m_item = *reinterpret_cast<const ITEM_INFO*>(a);
    return 0;
  case UM_SETTITLE: {
    this->m_kind = static_cast<int>(a);
    const int amount = static_cast<int>(b);
    char text[128];
    if (a != ITEM_OBTAIN_NOTICE_ITEM) {
      char grouped[24];
      std::sprintf(text, LookupMessage(MSI_GET_ZENY), FormatGroupedInteger(amount, grouped, sizeof(grouped)));
      this->m_message = text;
      this->m_itemId = "";
    } else {
      const char* itemId = reinterpret_cast<const char*>(c);
      this->m_itemId = itemId;
      ITEM_INFO item;
      item.itemId = itemId;
      item.identified = this->m_identified;
      item.refiningLevel = 0;
      std::sprintf(text, LookupMessage(MSI_GET_ITEM), item.DisplayName(0).c_str(), amount);
      this->m_message = text;
    }

    int width = this->TextWidth(this->m_message.c_str(), 0, 0, 12, 0, 0) + 54;
    width += width % 28 != 0 ? 28 : 0;
    if (width < 34) {
      width = 34;
    }
    if (width != this->geometry.width) {
      this->Resize(width, this->geometry.height);
    }
    this->Invalidate();
    this->m_shownTick = timeGetTime();
    return 0;
  }
  case UM_SET_IDENTIFIY_INFO:
    this->m_identified = a != 0;
    return 0;
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
}

// OFFSET: 0x00904960
// FUNCTION: fn_12379
int UISkillDescribeWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    switch (a) {
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_SKILLDESCRIBEWND);
      break;
    case ID_HELP: {
      UIWindow* window = g_windowMgr.EnsureWindow(WID_SKILLDELAYINFO);
      if (window) {
        static_cast<CUISkillDelayInfo*>(window)->SetSkill(reinterpret_cast<void*>(this->m_skillId));
        window->PlaceBeside(this);
        g_windowMgr.Promote(window);
      }
      break;
    }
    }
    break;
  case UM_SKILLDESCRIBE: {
    if (d != 0) {
      this->m_closeButton->Move(-100, -100);
    } else {
      this->m_closeButton->Move(this->geometry.width - 14, 3);
    }

    CSkillInfo skill;
    skill.id = static_cast<std::uint32_t>(a);
    if (this->m_skillId == static_cast<int>(a)) {
      return -1;
    }
    if (g_windowMgr.LookupWindow(WID_SKILLDELAYINFO)) {
      g_windowMgr.CloseWindow(WID_SKILLDELAYINFO);
    }

    this->descriptionText = this->skillName = skill.DisplayName();
    this->m_skillId = static_cast<int>(skill.id);
    {
      CSkillInfo owned = g_session.LookupSkill(static_cast<std::uint32_t>(a));
      if (owned.available != 0 && owned.spCost != 0 && owned.level != 0) {
        char cost[64];
        if (skill.UseApAmount(owned.level) != 0) {
          std::sprintf(cost, " (Sp : %d, Ap : %d)", owned.spCost, owned.apCost);
        } else {
          std::sprintf(cost, " (Sp : %d)", owned.spCost);
        }
        this->descriptionText.append(cost, std::strlen(cost));
      }
      bool passive = false;
      g_session.m_hotkeyScript->Call("IsPassiveSkill", "d>b", static_cast<int>(a), &passive);
      this->m_delayButton->Enable(!passive);
      this->m_text->Clear();
    }

    this->iconName = "유저인터페이스\\item\\" + std::string(skill.IdName()) + ".bmp";
    this->m_viewer->Clear();

    const char* description = nullptr;
    if (g_session.m_hotkeyScript->Call("GetSkillDescript", "ddd>s", g_session.m_job, static_cast<int>(a), b == 0 && c == 0 && d == 1, &description)) {
      const std::string text = description;
      if (!text.empty()) {
        if (g_session.FindShopId("") != -1) {
          const int delay = g_session.GetShopEntry(1, this->m_skillId).first;
          if (delay != 0) {
            const int seconds = static_cast<int>(delay * 0.1);
            const std::string line = FormatOwnedString(LookupMessage(MSI_NEWSEIGEMODE_SKILL), seconds, delay % 10);
            this->m_text->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(line.c_str()), 0, 0, 1);
          }
        }
        const std::vector<std::string> lines = Split(text, "\r\n");
        std::vector<char> buffer;
        for (std::size_t index = 0; index < lines.size(); ++index) {
          buffer.resize(lines[index].size() + 4);
          StringFormat(buffer.data(), buffer.size(), static_cast<std::size_t>(-1), "%s%s", g_serverLanguage->Prefix(true), lines[index].c_str());
          if (static_cast<int>(this->m_text->lines.size()) < 2) {
            this->m_text->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(buffer.data()), 0, 1, 1);
          } else {
            this->m_viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(buffer.data()), 0, 1, 1);
          }
        }
      }
    } else {
      this->m_viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>("Unknown Skill"), 33, 0, 0);
    }

    int height = 18 * static_cast<int>(this->m_text->lines.size());
    this->m_text->Resize(this->m_text->geometry.width, height);
    this->m_viewer->Move(this->m_viewer->geometry.x, this->m_text->geometry.height + this->m_text->geometry.y);
    int viewerHeight = 18 * static_cast<int>(this->m_viewer->lines.size()) + 4;
    height += viewerHeight;
    if (height > g_renderer->viewport.height - 50) {
      height = g_renderer->viewport.height - 50;
      viewerHeight = height - this->m_text->geometry.height;
    }
    this->m_viewer->Resize(this->m_viewer->geometry.width, viewerHeight);
    this->Resize(this->geometry.width, height + 6);
    this->Invalidate();
    g_windowMgr.Promote(this);
    break;
  }
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
  return 0;
}

// OFFSET: 0x00905210
// FUNCTION: fn_12380
int UISkillNameChangeWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    if (a == ID_OK) {
      if (this->m_skillId != -1 && this->m_edit->Length() != 0) {
        CMode* mode = g_modeMgr.currentMode;
        mode->SendMsg(MM_CHANGE_SKILL_NAME, this->m_skillId, reinterpret_cast<std::intptr_t>(this->m_edit->Text()), 0, 0);
      }
      g_windowMgr.CloseWindow(WID_SKILLNAMECHANGEWND);
    }
    break;
  case UM_SET_SKILL_INFO:
    this->m_skillId = static_cast<int>(a);
    this->m_name = CSkillInfo::DisplayName(static_cast<int>(a));
    this->m_edit->SetText(this->m_name.c_str());
    g_windowMgr.SetFocus(this->m_edit);
    this->m_edit->SelectAll();
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
  return 0;
}

// OFFSET: 0x00905590
// FUNCTION: fn_12382
int UIStarPlaceAcceptWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    this->RecordResponse(static_cast<int>(a), b, c, d);
    switch (a) {
    case ID_OK: {
      CGameMode* mode = g_modeMgr.GetGameMode();
      g_windowMgr.CloseWindow(WID_STARPLACEACCEPTWND);
      mode->SendMsg(MM_STARPLACE_ACCEPT, this->m_place, 0, 0, 0);
      break;
    }
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_STARPLACEACCEPTWND);
      break;
    }
    break;
  case UM_SET_BABY_MSG: {
    this->m_place = static_cast<char>(a);
    std::string text;
    if (this->m_place == 10) {
      text = LookupMessage(MSI_DA_EXP_ACCEPT);
    } else {
      text = LookupMessage(MSI_STARPLACE_ACCEPT);
    }
    this->viewer->Clear();
    this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text.c_str()), 38, 0, 0);
    break;
  }
  case UM_REPLAY_FRAMED_DATA: {
    const auto* packet = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    std::memcpy(&header, packet, sizeof(header));
    unsigned offset = 6;
    if (REPLAY_CHUNK_STAR_PLACE_ACCEPT_BEGIN != header.id) {
      break;
    }
    bool scanning = true;
    while (scanning && static_cast<unsigned>(b) > offset) {
      std::memcpy(&header, packet + offset, sizeof(header));
      offset += 6;
      switch (header.id) {
      case REPLAY_CHUNK_STAR_PLACE_ACCEPT_END:
        scanning = false;
        break;
      case REPLAY_CHUNK_STAR_PLACE_ACCEPT_PLACE:
        std::memcpy(&this->m_place, packet + offset, header.bytes);
        offset += header.bytes;
        this->SendMsg(nullptr, UM_SET_BABY_MSG, this->m_place, 0, 0, 0);
        break;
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

// OFFSET: 0x00908080
// FUNCTION: fn_12390
int UIYourItemWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    switch (a) {
    case ID_OK: {
      g_modeMgr.GetGameMode();
      WearEquipPacket packet;
      packet.packetType = ID_CZ_REQ_WEAR_EQUIP_V5;
      packet.index = static_cast<std::uint16_t>(this->m_index);
      packet.location = this->m_location;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      g_windowMgr.CloseWindow(WID_YOURITEMWND);
      break;
    }
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_YOURITEMWND);
      break;
    }
    break;
  case UM_SET_BABY_MSG: {
    std::string text;
    text = LookupMessage(MSI_YOURITEM_EQUIP);
    this->viewer->Clear();
    this->viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text.c_str()), 38, 0, 0);
    this->m_index = static_cast<int>(a);
    this->m_location = static_cast<int>(b);
    break;
  }
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
  return 0;
}

// OFFSET: 0x008E6B40
// FUNCTION: fn_12192
void UIPasswordWnd::OnCreate(int, int) {
  this->m_edit = new UIEditCtrl();
  this->m_edit->SetSize(90, 16);
  this->m_edit->Move(15, 22);
  this->m_edit->maximum = 8;
  this->m_edit->Background(232, 232, 232);
  this->m_edit->mask = 42;
  this->m_edit->SetText("");
  this->AddChild(this->m_edit);
  g_windowMgr.SetFocus(this->m_edit);

  this->itemTitle = new UIStaticText();
  this->itemTitle->SetSize(this->geometry.width - 30, 15);
  this->itemTitle->Move(15, 6);
  this->itemTitle->SetText(LookupMessage(MSI_ENTER_PASSWORD), 0);
  this->AddChild(this->itemTitle);

  {
    const std::string prefix("유저인터페이스\\");
    const int x = this->geometry.width - 55;
    const int y = this->geometry.height - 32;
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + "btn_ok" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + "btn_ok_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + "btn_ok_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(x, y);
    button->SetId(ID_OK);
    this->AddChild(button);
  }
  this->m_message0 = ID_OK;
  this->geometry.state = 0;
  this->roomId = 0;
}
// OFFSET: 0x008C91F0
// FUNCTION: fn_11978
UIStatusWnd::UIStatusWnd()
    : UIFrameWnd(0) {
  this->geometry.state = 0;
  this->m_info = nullptr;
  this->m_titleHeight = 17;
  this->m_offsetY = 11;
  this->m_offsetX = 16;
}

// OFFSET: 0x008CBB70
// FUNCTION: fn_45814
UIStatusWnd::~UIStatusWnd() = default;

// INLINED
static inline void WriteShowTipsAtStartup(const int& enabled) {
  HKEY key;
  DWORD disposition = 0;
  if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, g_subKey, 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &key, &disposition) == ERROR_SUCCESS) {
    RegSetValueExA(key, "SHOWTIPSATSTARTUP", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&enabled), sizeof(enabled));
    RegCloseKey(key);
  }
}

// OFFSET: 0x0090B370
// FUNCTION: fn_45759
inline void UITipOfTheDayWnd::SaveStartupPreference() const {
  WriteShowTipsAtStartup(this->m_showTipsAtStartup);
}

// OFFSET: 0x00906DE0
// FUNCTION: fn_12385
int UITipOfTheDayWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    switch (a) {
    case ID_CHECK: {
      this->m_showTipsAtStartup = static_cast<int>(b);
      g_window315Enabled = static_cast<int>(b);
      this->SaveStartupPreference();
      break;
    }
    case ID_PREV: {
      if (g_tipOfTheDay.Size() != 0) {
        if (--this->m_tipIndex < 0) {
          this->m_tipIndex = g_tipOfTheDay.Size() - 1;
        }
        const StringList& tip = g_tipOfTheDay.GetTip(this->m_tipIndex);
        this->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(&tip), 0, 0, 0);
      }
      break;
    }
    case ID_NEXT: {
      if (g_tipOfTheDay.Size() != 0) {
        ++this->m_tipIndex;
        if (this->m_tipIndex >= g_tipOfTheDay.Size()) {
          this->m_tipIndex = 0;
        }
        const StringList& tip = g_tipOfTheDay.GetTip(this->m_tipIndex);
        this->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(&tip), 0, 0, 0);
      }
      break;
    }
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_TIPOFTHEDAYWND);
      break;
    }
    return 0;

  case UM_SETTEXT: {
    const auto& tip = *reinterpret_cast<const StringList*>(a);
    this->m_textViewer->Clear();
    this->m_textViewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_DIDYOUKNOW)), 38, 0, 0);
    for (unsigned i = 0; i < tip.size(); ++i) {
      this->m_textViewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(tip[i].c_str()), 38, 0, 0);
    }
    return 0;
  }

  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
}

// OFFSET: 0x00905830
// FUNCTION: fn_12383
int UIStatusWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  CMode* mode = g_modeMgr.currentMode;
  switch (message) {
  case UM_COMMAND:
    switch (a) {
    case ID_MINI: {
      const int height = this->geometry.height;
      if (height == 17) {
        this->Resize(this->geometry.width, this->m_expandedHeight);
      } else {
        this->m_expandedHeight = height;
        this->Resize(this->geometry.width, 17);
      }
      g_windowMgr.StoreSnapRectangle(this);
      g_windowMgr.Promote(this);
      const int delta = this->geometry.height - height;
      if (delta != 0) {
        g_snapMgr.MoveEdge(this, 0, delta, 3);
      }
      break;
    }
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_STATUSWND);
      break;
    case ID_STR:
      if (g_session.m_statusPointCost[0] <= g_session.m_statusPoint) {
        mode->SendMsg(MM_STATUS_CHANGE, 13 + 0, 1, 0, 0);
        this->SendMsg(this, UM_REFRESHBUTTON, 0, 0, 0, 0);
      }
      break;
    case ID_AGI:
      if (g_session.m_statusPointCost[1] <= g_session.m_statusPoint) {
        mode->SendMsg(MM_STATUS_CHANGE, 13 + 1, 1, 0, 0);
        this->SendMsg(this, UM_REFRESHBUTTON, 0, 0, 0, 0);
      }
      break;
    case ID_VIT:
      if (g_session.m_statusPointCost[2] <= g_session.m_statusPoint) {
        mode->SendMsg(MM_STATUS_CHANGE, 13 + 2, 1, 0, 0);
        this->SendMsg(this, UM_REFRESHBUTTON, 0, 0, 0, 0);
      }
      break;
    case ID_INT:
      if (g_session.m_statusPointCost[3] <= g_session.m_statusPoint) {
        mode->SendMsg(MM_STATUS_CHANGE, 13 + 3, 1, 0, 0);
        this->SendMsg(this, UM_REFRESHBUTTON, 0, 0, 0, 0);
      }
      break;
    case ID_LUK:
      if (g_session.m_statusPointCost[5] <= g_session.m_statusPoint) {
        mode->SendMsg(MM_STATUS_CHANGE, 13 + 5, 1, 0, 0);
        this->SendMsg(this, UM_REFRESHBUTTON, 0, 0, 0, 0);
      }
      break;
    case ID_DEX:
      if (g_session.m_statusPointCost[4] <= g_session.m_statusPoint) {
        mode->SendMsg(MM_STATUS_CHANGE, 13 + 4, 1, 0, 0);
        this->SendMsg(this, UM_REFRESHBUTTON, 0, 0, 0, 0);
      }
      break;
    case ID_TOGGLE_STATUS_EXPAND: {
      if (this->m_extended == 1) {
        this->m_extended = 0;
        this->Resize(280, 141);
        this->m_expandButton->SetBitmap("유저인터페이스\\statuswnd\\expand_on_normal.bmp", BUTTON_STATE_NORMAL, 0);
        this->m_expandButton->SetBitmap("유저인터페이스\\statuswnd\\expand_on_normal.bmp", BUTTON_STATE_HOVER, 0);
        this->m_expandButton->SetBitmap("유저인터페이스\\statuswnd\\expand_on_press.bmp", BUTTON_STATE_PRESSED, 0);
      } else {
        this->m_extended = 1;
        this->Resize(280, 241);
        this->m_expandButton->SetBitmap("유저인터페이스\\statuswnd\\expand_off_normal.bmp", BUTTON_STATE_NORMAL, 0);
        this->m_expandButton->SetBitmap("유저인터페이스\\statuswnd\\expand_off_normal.bmp", BUTTON_STATE_HOVER, 0);
        this->m_expandButton->SetBitmap("유저인터페이스\\statuswnd\\expand_off_press.bmp", BUTTON_STATE_PRESSED, 0);
      }
      this->m_expandedHeight = this->geometry.height;
      break;
    }
    case ID_POW:
      if (g_session.GetTraitStat(231) > 0 && g_session.m_traitPoints[0] > 0) {
        mode->SendMsg(MM_ADVANCED_STATUS_CHANGE, 219 + 0, 1, 0, 0);
      }
      break;
    case ID_STA:
      if (g_session.GetTraitStat(231) > 0 && g_session.m_traitPoints[1] > 0) {
        mode->SendMsg(MM_ADVANCED_STATUS_CHANGE, 219 + 1, 1, 0, 0);
      }
      break;
    case ID_WIS:
      if (g_session.GetTraitStat(231) > 0 && g_session.m_traitPoints[2] > 0) {
        mode->SendMsg(MM_ADVANCED_STATUS_CHANGE, 219 + 2, 1, 0, 0);
      }
      break;
    case ID_SPL:
      if (g_session.GetTraitStat(231) > 0 && g_session.m_traitPoints[3] > 0) {
        mode->SendMsg(MM_ADVANCED_STATUS_CHANGE, 219 + 3, 1, 0, 0);
      }
      break;
    case ID_CON:
      if (g_session.GetTraitStat(231) > 0 && g_session.m_traitPoints[4] > 0) {
        mode->SendMsg(MM_ADVANCED_STATUS_CHANGE, 219 + 4, 1, 0, 0);
      }
      break;
    case ID_CRT:
      if (g_session.GetTraitStat(231) > 0 && g_session.m_traitPoints[5] > 0) {
        mode->SendMsg(MM_ADVANCED_STATUS_CHANGE, 219 + 5, 1, 0, 0);
      }
      break;
    default:
      return 0;
    }
    break;
  case UM_SETINFO:
    this->m_info = reinterpret_cast<StatusWndInfo*>(a);
    if (!this->m_info->IsValid()) {
      this->m_info->Reset();
    }
    this->SendMsg(nullptr, UM_RESIZE, RESIZE_BOTTOM_RIGHT, this->m_info->width, this->m_info->expandedHeight, 0);
    if (this->m_info->height != this->m_info->expandedHeight) {
      this->SendMsg(nullptr, UM_COMMAND, ID_MINI, 0, 0, 0);
    }
    this->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
    this->Move(this->m_info->x, this->m_info->y);
    this->m_extended = this->m_info->extended != 1;
    this->SendMsg(nullptr, UM_COMMAND, ID_TOGGLE_STATUS_EXPAND, 0, 0, 0);
    break;
  case UM_REFRESHBUTTON:
    if (this->geometry.state == 0) {
      const int* statCosts = g_session.m_statusPointCost;
      int costs[6] = {statCosts[0], statCosts[1], statCosts[2], statCosts[3], statCosts[4], statCosts[5]};
      constexpr int statButtonCount = sizeof(this->m_statButtons) / sizeof(this->m_statButtons[0]);
      for (int i = 0; i < statButtonCount; ++i) {
        if (costs[i] != 0 && g_session.m_statusPoint >= costs[i]) {
          this->m_statButtons[i]->Move(78, i * 16 + 24);
        } else {
          this->m_statButtons[i]->Move(-100, -100);
        }
      }
      constexpr int extendedButtonCount = sizeof(this->m_extendedButtons) / sizeof(this->m_extendedButtons[0]);
      if (g_session.GetTraitStat(231) >= 1) {
        const std::int64_t* points = g_session.m_traitPoints;
        std::int64_t traitCosts[6] = {points[0], points[1], points[2], points[3], points[4], points[5]};
        for (int i = 0; i < extendedButtonCount; ++i) {
          if (0 != traitCosts[i]) {
            this->m_extendedButtons[i]->Move(78, i * 16 + 145);
          } else {
            this->m_extendedButtons[i]->Move(-100, -100);
          }
        }
      } else {
        for (int i = 0; i < extendedButtonCount; ++i) {
          this->m_extendedButtons[i]->Move(-100, -100);
        }
      }
      this->Invalidate();
    }
    break;
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
  return 0;
}

// OFFSET: 0x00905F40
// FUNCTION: fn_12384
int UIStorePasswordInputWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  CMode* mode = g_modeMgr.currentMode;

  if (message == UM_COMMAND) {
    switch (a) {
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_STOREPASSWORDINPUTWND);
      if (mode->cursorType == LOGIN_STATE_REQUEST_SELECT_CHARACTER) {
        g_windowMgr.EnsureWindow(WID_NEWSELECTCHARWND);
      }
      break;

    case ID_OK:
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
        if (std::strlen(this->currentPassword) < 9 && std::strlen(this->currentPassword) > 3) {
          int password = std::atoi(this->currentPassword);
          for (unsigned i = 0; i < std::strlen(this->currentPassword); ++i) {
            password += 100000000;
          }
          mode->SendMsg(MM_STORE_PASSWORD, password, g_session.m_storePasswordMode, 0, 0);
          g_windowMgr.CloseWindow(WID_STOREPASSWORDINPUTWND);
          break;
        }
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_8), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        this->SetInputStage(PASSWORD_INPUT_CURRENT, this->currentPasswordY, 0, 0, true, true, true);
        this->Paint();
        break;

      case PASSWORD_INPUT_CHANGE_CURRENT:
        if (std::strlen(this->currentPassword) < 9 && std::strlen(this->currentPassword) > 3) {
          this->SetInputStage(PASSWORD_INPUT_NEW, this->newPasswordY, 0, 0, false, true, true);
          this->FillRegion(111, 79, 98, 14, 0xFFFFFF);
          break;
        }
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_8), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        this->SetInputStage(PASSWORD_INPUT_CHANGE_CURRENT, this->currentPasswordY, 0, 0, true, true, true);
        this->Paint();
        break;

      case PASSWORD_INPUT_NEW:
        if (std::strlen(this->newPassword) < 9 && std::strlen(this->newPassword) > 3) {
          this->SetInputStage(PASSWORD_INPUT_CONFIRM, this->confirmPasswordY, 0, 0, false, false, true);
          this->FillRegion(111, 118, 98, 14, 0xFFFFFF);
        } else {
          g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_8), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
          this->SetInputStage(PASSWORD_INPUT_NEW, this->newPasswordY, 0, 0, true, true, true);
          this->FillRegion(111, 79, 98, 14, 0xFFFFFF);
        }
        break;

      case PASSWORD_INPUT_CONFIRM:
        if (std::strlen(this->confirmPassword) < 9 && std::strlen(this->confirmPassword) > 3) {
          if (std::strcmp(this->newPassword, this->confirmPassword) == 0) {
            int password = std::atoi(this->currentPassword);
            int newPassword = std::atoi(this->confirmPassword);
            for (unsigned i = 0; i < std::strlen(this->currentPassword); ++i) {
              password += 100000000;
            }
            for (unsigned i = 0; i < std::strlen(this->confirmPassword); ++i) {
              newPassword += 100000000;
            }
            mode->SendMsg(MM_STORE_PASSWORD, password, g_session.m_storePasswordMode, newPassword, 0);
            g_windowMgr.CloseWindow(WID_STOREPASSWORDINPUTWND);
          } else {
            g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_MISMATCH), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
            this->SetInputStage(PASSWORD_INPUT_NEW, this->newPasswordY, 0, 0, false, true, true);
            this->FillRegion(111, 79, 98, 14, 0xFFFFFF);
            this->FillRegion(110, 117, 100, 16, 0xFAE6C8);
          }
          break;
        }
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_8), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        this->SetInputStage(PASSWORD_INPUT_CONFIRM, this->confirmPasswordY, 0, 0, true, true, true);
        this->FillRegion(111, 118, 98, 14, 0xFFFFFF);
        break;
      }
      break;

    case ID_CHANGE_STORE_PASSWORD:
      g_session.m_storePasswordMode = STORE_PASSWORD_MODE_CHANGE;
      this->isChangingPassword = 1;
      this->SetInputStage(PASSWORD_INPUT_CHANGE_CURRENT, this->currentPasswordY, 0, 0, true, true, true);
      this->Paint();
      break;

    case ID_STORE_PASSWORD_NUM1:
      if (++this->inputDigitCount > 8) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_8), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, "1");
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, "1");
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, "1");
        break;
      }
      this->DrawTextAt(this->maskTextX + 112, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;

    case ID_STORE_RETURN:
      this->SendMsg(this, UM_COMMAND, ID_OK, 0, 0, 0);
      break;
    case ID_STORE_PASSWORD_NUM0:
      if (++this->inputDigitCount > 8) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_8), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, "0");
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, "0");
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, "0");
        break;
      }
      this->DrawTextAt(this->maskTextX + 112, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;

    case ID_STORE_PASSWORD_NUM2:
      if (++this->inputDigitCount > 8) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_8), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, "2");
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, "2");
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, "2");
        break;
      }
      this->DrawTextAt(this->maskTextX + 112, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;

    case ID_STORE_PASSWORD_NUM3:
      if (++this->inputDigitCount > 8) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_8), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, "3");
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, "3");
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, "3");
        break;
      }
      this->DrawTextAt(this->maskTextX + 112, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;

    case ID_STORE_PASSWORD_NUM4:
      if (++this->inputDigitCount > 8) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_8), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, "4");
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, "4");
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, "4");
        break;
      }
      this->DrawTextAt(this->maskTextX + 112, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;

    case ID_STORE_PASSWORD_NUM5:
      if (++this->inputDigitCount > 8) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_8), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, "5");
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, "5");
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, "5");
        break;
      }
      this->DrawTextAt(this->maskTextX + 112, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;

    case ID_STORE_PASSWORD_NUM6:
      if (++this->inputDigitCount > 8) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_8), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, "6");
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, "6");
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, "6");
        break;
      }
      this->DrawTextAt(this->maskTextX + 112, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;

    case ID_STORE_PASSWORD_NUM7:
      if (++this->inputDigitCount > 8) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_8), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, "7");
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, "7");
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, "7");
        break;
      }
      this->DrawTextAt(this->maskTextX + 112, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;

    case ID_STORE_PASSWORD_NUM8:
      if (++this->inputDigitCount > 8) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_8), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, "8");
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, "8");
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, "8");
        break;
      }
      this->DrawTextAt(this->maskTextX + 112, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;

    case ID_STORE_PASSWORD_NUM9:
      if (++this->inputDigitCount > 8) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_8), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, "9");
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, "9");
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, "9");
        break;
      }
      this->DrawTextAt(this->maskTextX + 112, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;

    case ID_STORE_PASSWORD_NUM_RESET:
      if (this->passwordStage == PASSWORD_INPUT_CURRENT) {
        this->SetInputStage(PASSWORD_INPUT_CURRENT, this->currentPasswordY, 0, 0, true, true, true);
      } else if (g_session.m_passwordInputAlternate) {
        this->SetInputStage(PASSWORD_INPUT_NEW, this->newPasswordY, 0, 0, true, true, true);
      } else {
        this->SetInputStage(PASSWORD_INPUT_CHANGE_CURRENT, this->currentPasswordY, 0, 0, true, true, true);
      }
      this->Paint();
      break;

    }
  }

  return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
}

// OFFSET: 0x008ECE60
// FUNCTION: fn_12211
void UIBookWnd::Paint() {
  const int titleHeight = this->DrawTitleBar(false, "", 0);
  this->DrawPanelBackground(titleHeight, 0, "");

  char* title = new char[110];
  std::sprintf(title, "%s ( %d / %d )", this->m_bookName, this->m_page, this->m_pageCount);
  this->DrawTextAt(this->geometry.width / 2 - 72, 2, title, 0, 0, 12, 0, 0, 0);

  this->FillRegion(1, titleHeight, this->geometry.width - 2, this->geometry.height - 18, RGB(this->m_red, this->m_green, this->m_blue));
  this->m_viewer->SetBackgroundColor(0xFF000000u | RGB(this->m_red, this->m_green, this->m_blue));
}

// OFFSET: 0x008ECF50
// FUNCTION: fn_12212
void UICardItemIllustWnd::Paint() {
  this->DrawTitleBar(false, "", 0);
  if (this->m_bitmapPath.size() != 0) {
    CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->m_bitmapPath.c_str())));
    this->DrawBitmap(0, 17, bitmap, false);
  }

  ITEM_INFO item;
  item.itemId = this->m_name;
  item.identified = this->identified;
  item.refiningLevel = 0;
  this->DrawFittedItemName(10, 3, &item, 0, 0, 12, 0);
}

// OFFSET: 0x008E8480
// FUNCTION: fn_12198
void UISelectCartWnd::OnCreate(int, int) {
  this->AddCloseButton("", 0);
  this->RefreshCartTypes();
}

// OFFSET: 0x00904810
// FUNCTION: fn_12378
int UISelectCartWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_SETINFO: {
    this->SetCartTypes(reinterpret_cast<const char*>(a), static_cast<int>(b), static_cast<int>(c));
    break;
  }
  case UM_COMMAND:
    if (a == ID_CLOSE) {
      g_windowMgr.CloseWindow(WID_SELECTCARTWND);
    } else {
      this->SelectCart(static_cast<int>(a));
    }
    break;
  }
  return 0;
}

namespace {
// INLINED
template <class Record> inline void AppendReplayRecord(std::vector<unsigned char>& records, const Record& record) {
  records.insert(records.end(), record.begin(), record.end());
}
}

// OFFSET: 0x008D3AB0
// FUNCTION: fn_12104
std::vector<unsigned char> UIBabyAcceptWnd2::GetReplayData() {
  std::vector<unsigned char> records;
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_BABY_ACCEPT2_BEGIN, nullptr, 0));
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_BABY_ACCEPT2_END, nullptr, 0));
  return records;
}

// OFFSET: 0x008D4100
// FUNCTION: fn_12106
std::vector<unsigned char> UIChooseSellBuyWnd::GetReplayData() {
  std::vector<unsigned char> records;
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHOOSE_SELL_BUY_BEGIN, nullptr, 0));
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHOOSE_SELL_BUY_END, nullptr, 0));
  return records;
}

// OFFSET: 0x008D4A40
// FUNCTION: fn_12109
std::vector<unsigned char> UIExchangeAcceptWnd::GetReplayData() {
  std::vector<unsigned char> records;
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_EXCHANGE_ACCEPT_BEGIN, nullptr, 0));

  char text[260];
  std::memset(text, 0, sizeof(text));
  this->viewer->CopyText(text, 0);
  std::string decoration("()");
  decoration.append(LookupMessage(MSI_SUGGEST_DEAL));
  AppendReplayRecord(records, BuildReplayTaggedRecord(REPLAY_CHUNK_EXCHANGE_ACCEPT_BEGIN + 2, text + 1, this->viewer->TextLength() - decoration.size()));

  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_EXCHANGE_ACCEPT_BEGIN + 1, nullptr, 0));
  return records;
}

// OFFSET: 0x008D3CD0
// FUNCTION: fn_12105
std::vector<unsigned char> UIBabyAcceptWnd::GetReplayData() {
  std::vector<unsigned char> records;
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_BABY_ACCEPT_BEGIN, nullptr, 0));

  char text[260];
  std::memset(text, 0, sizeof(text));
  this->viewer->CopyText(text, 0);
  std::string decoration("()");
  decoration.append(LookupMessage(MSI_SUGGEST_BABY));
  AppendReplayRecord(records, BuildReplayTaggedRecord(REPLAY_CHUNK_BABY_ACCEPT_BEGIN + 2, text + 1, this->viewer->TextLength() - decoration.size()));

  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_BABY_ACCEPT_BEGIN + 1, nullptr, 0));
  return records;
}

// OFFSET: 0x008D5C80
// FUNCTION: fn_12113
std::vector<unsigned char> UIJoinFriendAcceptWnd::GetReplayData() {
  std::vector<unsigned char> records;
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_JOIN_FRIEND_ACCEPT_BEGIN, nullptr, 0));

  char text[260];
  std::memset(text, 0, sizeof(text));
  this->viewer->CopyText(text, 0);
  std::string decoration("()");
  decoration.append(LookupMessage(MSI_SUGGEST_JOIN_FRIEND));
  AppendReplayRecord(records, BuildReplayTaggedRecord(REPLAY_CHUNK_JOIN_FRIEND_ACCEPT_BEGIN + 2, text + 1, this->viewer->TextLength() - decoration.size()));

  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_JOIN_FRIEND_ACCEPT_BEGIN + 1, nullptr, 0));
  return records;
}

// OFFSET: 0x008D60B0
// FUNCTION: fn_12114
std::vector<unsigned char> UIJoinGuildAcceptWnd::GetReplayData() {
  std::vector<unsigned char> records;
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_JOIN_GUILD_ACCEPT_BEGIN, nullptr, 0));

  char text[260];
  std::memset(text, 0, sizeof(text));
  this->viewer->CopyText(text, 0);
  std::string decoration("()");
  decoration.append(LookupMessage(MSI_SUGGEST_JOIN_GUILD));
  AppendReplayRecord(records, BuildReplayTaggedRecord(REPLAY_CHUNK_JOIN_GUILD_ACCEPT_BEGIN + 2, text + 1, this->viewer->TextLength() - decoration.size()));

  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_JOIN_GUILD_ACCEPT_BEGIN + 1, nullptr, 0));
  return records;
}

// OFFSET: 0x008D64E0
// FUNCTION: fn_12115
std::vector<unsigned char> UIJoinPartyAcceptWnd::GetReplayData() {
  std::vector<unsigned char> records;
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_JOIN_PARTY_ACCEPT_BEGIN, nullptr, 0));

  char text[260];
  std::memset(text, 0, sizeof(text));
  this->viewer->CopyText(text, 0);
  std::string decoration("()");
  decoration.append(LookupMessage(MSI_SUGGEST_JOIN_PARTY));
  AppendReplayRecord(records, BuildReplayTaggedRecord(REPLAY_CHUNK_JOIN_PARTY_ACCEPT_BEGIN + 2, text + 1, this->viewer->TextLength() - decoration.size()));

  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_JOIN_PARTY_ACCEPT_BEGIN + 1, nullptr, 0));
  return records;
}

// OFFSET: 0x008D7110
// FUNCTION: fn_12118
std::vector<unsigned char> UIStarPlaceAcceptWnd::GetReplayData() {
  std::vector<unsigned char> records;
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STAR_PLACE_ACCEPT_BEGIN, nullptr, 0));
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STAR_PLACE_ACCEPT_PLACE, &this->m_place, sizeof(this->m_place)));
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_STAR_PLACE_ACCEPT_END, nullptr, 0));
  return records;
}

// OFFSET: 0x008D4600
// FUNCTION: fn_12108
std::vector<unsigned char> UIChooseWnd::GetReplayData() {
  std::vector<unsigned char> records;
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHOOSE_BEGIN, nullptr, 0));

  const int count = static_cast<int>(this->m_list->lines.size());
  for (int index = 0; index < count; ++index) {
    const std::string line = this->m_list->lines[index];
    AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHOOSE_LINE, line.c_str(), line.size()));
  }

  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHOOSE_END, nullptr, 0));
  return records;
}

struct ReplayItemListHeader {
  /* 0000 */ std::int16_t packetId;
  /* 0002 */ std::int16_t length;
};

static_assert(sizeof(ReplayItemListHeader) == 4);

// OFFSET: 0x008D59B0
// FUNCTION: fn_12112
std::vector<unsigned char> UIItemIdentifyWnd::GetReplayData() {
  std::vector<unsigned char> records;
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ITEM_IDENTIFY_BEGIN, nullptr, 0));

  std::vector<unsigned char> packet(this->m_items.size() * sizeof(std::int16_t) + sizeof(ReplayItemListHeader), 0);
  ReplayItemListHeader* header = reinterpret_cast<ReplayItemListHeader*>(packet.data());
  header->packetId = 0x177;
  header->length = static_cast<std::int16_t>(packet.size());
  std::int16_t* index = reinterpret_cast<std::int16_t*>(packet.data() + sizeof(ReplayItemListHeader));
  if (index) {
    const std::list<ITEM_INFO>::const_iterator end = this->m_items.end();
    for (std::list<ITEM_INFO>::const_iterator item = this->m_items.begin(); item != end; ++item) {
      *index++ = static_cast<std::int16_t>(item->itemIndex);
    }
  }
  AppendReplayRecord(records, MakeFramedMessage(REPLAY_CHUNK_ITEM_IDENTIFY_BEGIN + 3, packet));

  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ITEM_IDENTIFY_BEGIN + 1, nullptr, 0));
  return records;
}

// OFFSET: 0x008D56E0
// FUNCTION: fn_12111
std::vector<unsigned char> UIItemCompositionWnd::GetReplayData() {
  std::vector<unsigned char> records;
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ITEM_COMPOSITION_BEGIN, nullptr, 0));

  std::vector<unsigned char> packet(this->m_items.size() * sizeof(std::int16_t) + sizeof(ReplayItemListHeader), 0);
  ReplayItemListHeader* header = reinterpret_cast<ReplayItemListHeader*>(packet.data());
  header->packetId = 0x17B;
  header->length = static_cast<std::int16_t>(packet.size());
  std::int16_t* index = reinterpret_cast<std::int16_t*>(packet.data() + sizeof(ReplayItemListHeader));
  if (index) {
    const std::list<ITEM_INFO>::const_iterator end = this->m_items.end();
    for (std::list<ITEM_INFO>::const_iterator item = this->m_items.begin(); item != end; ++item) {
      *index++ = static_cast<std::int16_t>(item->itemIndex);
    }
  }
  AppendReplayRecord(records, MakeFramedMessage(REPLAY_CHUNK_ITEM_COMPOSITION_BEGIN + 3, packet));

  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_ITEM_COMPOSITION_BEGIN + 1, nullptr, 0));
  return records;
}

// OFFSET: 0x008D6910
// FUNCTION: fn_12116
std::vector<unsigned char> UIMakingArrowListWnd::GetReplayData() {
  std::vector<unsigned char> records;
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MAKING_ARROW_LIST_BEGIN, nullptr, 0));

  for (std::list<ITEM_INFO>::iterator item = this->m_items.begin(); item != this->m_items.end(); ++item) {
    const int itemId = std::atoi(item->itemId.c_str());
    AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MAKING_ARROW_LIST_ITEM, &itemId, sizeof(itemId)));
  }

  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MAKING_ARROW_LIST_LIST_TYPE, &this->listType, sizeof(this->listType)));
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_MAKING_ARROW_LIST_END, nullptr, 0));
  return records;
}

// OFFSET: 0x008D1220
// FUNCTION: fn_49242
int UINotifyItemObtainWnd::DrawObtainedItemName(int x, int y, int width, ITEM_INFO* item, std::uint32_t color, int unused, int lineHeight) {
  char text[256];
  char* cursor = text;
  char* highlight = nullptr;
  std::vector<const char*> breaks;
  int remaining = sizeof(text);
  int highlightColor;
  this->BuildItemName(item, &highlightColor, &breaks, &cursor, &remaining, &highlight, 1, 0);

  const int written = sprintf_s(cursor, remaining, LookupMessage(MSI_EA_OBTAIN), item->quantity);
  if (written > 0) {
    remaining -= written;
    cursor += written;
    breaks.push_back(cursor);
  }

  return this->DrawItemNameSegments(x, y, width, breaks, text, highlight, highlightColor, color, unused, lineHeight);
}

// OFFSET: 0x008EF5D0
// FUNCTION: fn_12234
void UINotifyItemObtainWnd::Paint() {
  this->DrawBorder(0, 0, 0, 0);
  if (this->m_itemId.size() != 0) {
    this->DrawItemIconFromId(13, 5, this->m_itemId.c_str(), this->m_identified);
  }

  const int kind = this->m_kind;
  this->DrawObtainedItemName(kind == ITEM_OBTAIN_NOTICE_ITEM ? 41 : 13, 10, this->geometry.width - 49, &this->m_item, 0, 0, 12);
}

// OFFSET: 0x008EB010
// FUNCTION: fn_12207
void UIWhisperWnd::OnCreate(int, int) {
  this->m_message0 = ID_OK;

  this->m_resizer = new UIResizer();
  this->m_resizer->SetSize(16, 16);
  this->m_resizer->SetDirection(RESIZE_BOTTOM_RIGHT);
  this->m_resizer->SetBitmapName("유저인터페이스\\btn_resize.bmp");
  this->m_resizer->Move(this->geometry.width - 15, this->geometry.height - 15);
  this->m_resizer->SetColors(0xFFFF00FF, 0xFFFF00FF);
  this->AddChild(this->m_resizer);

  this->m_edit = new UIChatEditCtrl();
  this->m_edit->SetSize(this->geometry.width - 30, 16);
  this->m_edit->Move(3, this->geometry.height - 18);
  this->m_edit->maximum = 70;
  this->m_edit->Background(255, 0, 255);
  this->m_edit->TextColor(255, 255, 255, 0xFFFFFFFF);
  this->AddChild(this->m_edit);
  g_windowMgr.SetFocus(this->m_edit);
  this->m_edit->SetId(ID_WHISPER_EDIT);

  UIChatHisBox2* history = new UIChatHisBox2();
  this->m_chatHistory = history;
  history->Configure(0, 0, this->geometry.width - 2, this->geometry.height - 38, 1);
  this->m_chatHistory->Move(1, 17);
  this->m_chatHistory->SetId(ID_OK);
  this->m_chatHistory->backgroundRed = 255;
  this->m_chatHistory->backgroundGreen = 0;
  this->m_chatHistory->backgroundBlue = 255;
  this->AddChild(this->m_chatHistory);

  this->m_closeButton = this->AddCloseButton("/q", 0);
}

// OFFSET: 0x008F69C0
// FUNCTION: fn_51063
void UISelectCartWnd::SelectCart(int id) {
  const int type = id - 9000;
  if (std::find(this->cartTypes.begin(), this->cartTypes.end(), type) == this->cartTypes.end()) {
    return;
  }
  g_modeMgr.GetGameMode()->SendMsg(MM_SELECT_CART, type, this->identity, 0, 0);
  g_windowMgr.CloseWindow(WID_SELECTCARTWND);
}

// OFFSET: 0x008F6A30
// FUNCTION: fn_12324
int UIAutoMessageWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (message != UM_COMMAND) {
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }

  if (a == ID_OK) {
    g_session.autoReplyText = this->m_edit->Text();
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_AUTO_MSG_ON)), 0x64FFFF, 0, 0, 0);
    g_windowMgr.RestoreInput();
    g_windowMgr.CloseWindow(WID_AUTOMESSAGEWND);
  }
  return 0;
}

// OFFSET: 0x008F79C0
// FUNCTION: fn_12328
int UICardItemIllustWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND:
    if (a == ID_CLOSE) {
      g_windowMgr.CloseWindow(WID_CARDITEMILLUSTWND);
    }
    break;
  case UM_CARDITEMILLUSTRATE: {
    const char* id = reinterpret_cast<const char*>(a);
    this->identified = b != 0;
    const char* name = FindItemCardName(std::atoi(id)).name;
    if (IsItemCard(std::atoi(id)) && this->m_name != id) {
      this->m_name = id;
      this->m_bitmapPath = "유저인터페이스\\cardBmp\\";
      this->m_bitmapPath += name;
      this->m_bitmapPath += ".bmp";
      this->Invalidate();
      g_windowMgr.Promote(this);
      break;
    }
    g_windowMgr.CloseWindow(WID_CARDITEMILLUSTWND);
    break;
  }
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
  return 0;
}

// OFFSET: 0x008EFFF0
// FUNCTION: fn_12248
void UISecondPasswordInputWnd::Paint() {
  const int titleHeight = this->DrawTitleBar(true, LookupMessage(MSI_SECOND_PASSWORD), 0);
  this->DrawPanelBackground(titleHeight, 540, "유저인터페이스\\basic_interface\\2ndpassword_bg.bmp");
  this->DrawButtonBar(2, 0, 1);

  std::uint32_t boxColor;
  std::uint32_t textColor;
  std::uint32_t shadowColor;
  if (!g_session.m_passwordInputAlternate) {
    boxColor = 0xFAC8AA;
    textColor = 0xE6E6E6;
    shadowColor = 0;
  } else {
    boxColor = 0xE6E6E6;
    textColor = 0xF0F0F0;
    shadowColor = 0xE6E6E6;
  }
  const char* label = LookupMessage(MSI_STORE_PASSWORD);
  this->DrawEmboldenedText(414, 76, label, textColor, shadowColor, 0, 0, 12);
  this->FillRegion(414, 89, 100, 16, boxColor);
  this->FillRegion(415, 90, 98, 14, 0xFFFFFF);

  if (!g_session.m_passwordInputAlternate && this->isChangingPassword == 0) {
    this->DrawEmboldenedText(414, 112, LookupMessage(MSI_STORE_NEW_PASSWORD), 0xF0F0F0, 0xE6E6E6, 0, 0, 12);
    this->FillRegion(414, 127, 100, 16, 0xE6E6E6);
    this->DrawEmboldenedText(414, 152, LookupMessage(MSI_STORE_RENEW_PASSWORD), 0xF0F0F0, 0xE6E6E6, 0, 0, 12);
    this->FillRegion(414, 166, 100, 16, 0xE6E6E6);
  } else {
    this->DrawEmboldenedText(414, 112, LookupMessage(MSI_STORE_NEW_PASSWORD), 0xE6E6E6, 0, 0, 0, 12);
    this->FillRegion(414, 127, 100, 16, 0xFAE6C8);
    this->DrawEmboldenedText(414, 152, LookupMessage(MSI_STORE_RENEW_PASSWORD), 0xE6E6E6, 0, 0, 0, 12);
    this->FillRegion(414, 166, 100, 16, 0xFAE6C8);
    if (g_session.m_passwordInputAlternate) {
      this->FillRegion(415, 128, 98, 14, 0xFFFFFF);
    }
  }

  switch (this->passwordStage) {
  case PASSWORD_INPUT_CONFIRM:
    this->FillRegion(415, 167, 98, 14, 0xFFFFFF);
    [[fallthrough]];
  case PASSWORD_INPUT_NEW:
    this->FillRegion(415, 128, 98, 14, 0xFFFFFF);
    break;
  }

  for (std::size_t index = 0; index < std::strlen(this->currentPassword); ++index) {
    this->DrawTextAt(static_cast<int>(5 * index + 416), this->currentPasswordY, "*", 0, 0, 12, 0, 0, 0);
  }
  for (std::size_t index = 0; index < std::strlen(this->newPassword); ++index) {
    this->DrawTextAt(static_cast<int>(5 * index + 416), this->newPasswordY, "*", 0, 0, 12, 0, 0, 0);
  }
  for (std::size_t index = 0; index < std::strlen(this->confirmPassword); ++index) {
    this->DrawTextAt(static_cast<int>(5 * index + 416), this->confirmPasswordY, "*", 0, 0, 12, 0, 0, 0);
  }
}

// OFFSET: 0x008F2BC0
// FUNCTION: fn_12260
void UInCashWnd::Paint() {
  if (auto* background =
        static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\NC_BackGround3.bmp")))) {
    this->DrawBitmap(0, 0, background, false);
  }

  char text[64];
  std::memset(text, 0, sizeof(text));
  char number[64];
  std::memset(number, 0, sizeof(number));

  int length = std::sprintf(text, "%d / %d", this->m_page, this->m_pageCount);
  this->DrawRightAlignedText(270, this->geometry.height - 55, text, length, 0, 12, 0, 0);

  length = std::sprintf(text, LookupMessage(MSI_NC_FREECASH), FormatGroupedInteger(this->m_pointBalance, number, sizeof(number)));
  this->DrawShadowedText(74, this->geometry.height - 36, text, length, 0, 0xFFFFFF, 0, 12, 0);
  length = std::sprintf(text, LookupMessage(MSI_NC_CASH), FormatGroupedInteger(this->m_cashBalance, number, sizeof(number)));
  this->DrawShadowedText(74, this->geometry.height - 17, text, length, 0, 0xFFFFFF, 0, 12, 0);

  this->DrawTextAt(260, this->geometry.height - 36, LookupMessage(MSI_USE_FREE_POINT), 0, 0, 12, 0, 0, 0);
  this->DrawTextAt(427, this->geometry.height - 36, "C", 0, 0, 12, 0, 0, 0);
  length = std::sprintf(text, "Total              :      %s", FormatGroupedInteger(this->m_totalPrice, number, sizeof(number)));
  this->DrawShadowedText(260, this->geometry.height - 17, text, length, 0, 0xFFFFFF, 0, 12, 0);
  this->DrawTextAt(427, this->geometry.height - 17, "C", 0, 0, 12, 0, 0, 0);

  this->DrawItems();
}

// OFFSET: 0x008F4D50
// FUNCTION: fn_12295
void UIExchangeWnd::OnProcess() {
  if (this->zenyEdit == nullptr) {
    return;
  }

  const int length = this->zenyEdit->Length();
  if (length == this->m_moneyLength) {
    return;
  }
  this->m_moneyLength = length;
  if (length == 0) {
    return;
  }

  char text[24];
  std::sprintf(text, "%s ", this->zenyEdit->Text());
  if (!g_session.IsNumberWithCommas(text)) {
    g_windowMgr.Confirm(LookupMessage(MSI_CAN_INPUT_NUMBER_ONLY), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    this->zenyEdit->SetText(this->m_moneyText.c_str());
    g_windowMgr.SetFocus(this->zenyEdit);
    return;
  }

  std::int64_t money = MaxInt64(_atoi64(text), 0);
  if (money > 1000000000) {
    if (g_windowMgr.Confirm(LookupMessage(MSI_OVERPRICE_MAX), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0) == ID_YES) {
      FormatGroupedInteger(1000000000LL, text, sizeof(text));
      this->zenyEdit->SetText(text);
      money = 1000000000;
    } else {
      FormatGroupedInteger(1000000000LL, text, sizeof(text));
      this->zenyEdit->SetText(text);
      money = 1000000000;
    }
  } else {
    FormatGroupedInteger(money, text, sizeof(text));
    this->zenyEdit->SetText(text);
    this->m_moneyText = this->zenyEdit->Text();
  }

  const PriceColors colors = PriceColor(money);
  this->zenyEdit->TextColor(GetRValue(colors.primary), GetGValue(colors.primary), GetBValue(colors.primary), colors.secondary);
  this->m_moneyLength = this->zenyEdit->Length();
  this->zenyEdit->SetCursor(this->zenyEdit->Length());
}

// OFFSET: 0x008D2CA0
// FUNCTION: fn_45663
void UIItemCollectionWnd::DrawComparisonBox(int x, int y, int width, int height) {
  const char* prefix = this->m_kind != WID_ITEMCOLLECTION_COMPARISONWND ? "유저인터페이스\\sysbox_" : "유저인터페이스\\basic_interface\\sysbox_comparison_";
  this->DrawSkinBox(prefix, x, y, width, height, true);
}

// OFFSET: 0x008CFD30
// FUNCTION: fn_45664
void UIItemCollectionWnd::ShowComparisonCardInfo(int index) {
  if (this->m_item.cards[index] == 0 || this->m_item.cards[index] == 254 || this->m_item.cards[index] == 255) {
    return;
  }

  ITEM_INFO card;
  card.identified = 1;
  card.itemType = TYPE_CARD;
  card.refiningLevel = 0;
  card.SetItemId(this->m_item.cards[index]);
  UIWindow* window = g_windowMgr.EnsureWindow(WID_COMBINEDCARDITEMCOLLECTION_COMPARISONWND);
  window->SendMsg(nullptr, UM_SET_IDENTIFIY_INFO, card.identified, 0, 0, 0);
  window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&card), 1, 0, 0);
}

// OFFSET: 0x008EE2B0
// FUNCTION: fn_12224
void UIItemCollectionWnd::Paint() {
  int height = this->geometry.height;
  if (this->m_item.identified == 1 && this->m_optionCount != 0) {
    height -= this->m_extraHeight;
  }
  const int bottom = this->m_compare == 1 ? height - 29 : height;

  if (this->m_kind == WID_ITEMCOLLECTION_COMPARISONWND || this->m_kind == WID_COMBINEDCARDITEMCOLLECTION_COMPARISONWND) {
    this->DrawSkinBox("유저인터페이스\\basic_interface\\sysbox_comparison_", 0, 0, this->geometry.width, bottom, true);
    this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\collection_Comparison_bg.bmp"))), true);
  } else if (0 < this->m_item.grade) {
    const int width = this->geometry.width;
    this->DrawSkinBox(FormatOwnedString("유저인터페이스\\sysbox_g%d_", this->m_item.grade).c_str(), 0, 0, width, bottom, false);
    this->DrawBitmap(
      0, 0,
      static_cast<CBitmapRes*>(
        ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\basic_interface\\collection_bg_g%d.bmp", this->m_item.grade).c_str()))
      ),
      true
    );
  } else {
    this->DrawSkinBox("유저인터페이스\\sysbox_", 0, 0, this->geometry.width, bottom, true);
    this->DrawBitmap(0, 0, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\collection_bg.bmp"))), true);
  }

  if (this->m_bitmapName.size() > 0) {
    this->DrawBitmap(10, 11, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(this->m_bitmapName.c_str()))), true);
  }
  this->DrawFittedItemName(90, 10, &this->m_item, this->m_item.identified ? 0 : 0x808080, 0, 12, 0);

  if (this->m_compare == 1) {
    int offset = 0;
    if (this->m_item.identified == 1 && this->m_optionCount > 0) {
      for (std::map<int, std::list<std::string>>::iterator card = this->m_cardTexts.begin(); card != this->m_cardTexts.end(); card++) {
        const int boxHeight = static_cast<int>(card->second.size()) * 15 + 14;
        this->DrawSkinBox(
          this->m_kind != WID_ITEMCOLLECTION_COMPARISONWND ? "유저인터페이스\\sysbox_" : "유저인터페이스\\basic_interface\\sysbox_comparison_", 0,
          bottom + offset, this->geometry.width, boxHeight, true
        );
        offset += 8;
        for (std::list<std::string>::iterator line = card->second.begin();;) {
          if (*line == LookupMessage(MSI_NEW_RANDOM_OPTION)) {
            this->DrawCenteredText(0, bottom + offset, line->c_str(), this->geometry.width, 0, 12, 0xFF, 0);
            offset += 11;
            break;
          }
          this->DrawTextAt(12, bottom + offset, line->c_str(), 0, 0, 12, 0, 0, 0);
          offset += 11;
          if (++line == card->second.end()) {
            break;
          }
          offset += 4;
        }
        offset += 10;
      }
    }

    if (!this->m_item.HasSpecialCard()) {
      const int top = bottom + offset;
      this->DrawComparisonBox(0, top, this->geometry.width, 29);
      const int y = top + 2;
      int slot = 0;
      for (int x = 4; x < 104; x += 25, ++slot) {
        const int card = this->m_item.cards[slot];
        if (card > 0) {
          this->DrawItemIconFromId(x, y, FormatOwnedString("%d", card).c_str(), 0);
        } else {
          CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\empty_card_slot.bmp")));
          if (this->m_kind == WID_ITEMCOLLECTION_COMPARISONWND) {
            const char* name = slot >= this->m_item.SlotCount() ? "유저인터페이스\\basic_interface\\comparison_disable_card_slot.bmp"
                                                                : "유저인터페이스\\basic_interface\\comparison_empty_card_slot.bmp";
            bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(name)));
          } else if (slot >= this->m_item.SlotCount()) {
            bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\disable_card_slot.bmp")));
          }
          this->DrawBitmap(x, y, bitmap, true);
        }
      }
    }
  }

  if (FindItemMoveInfo(std::atoi(this->m_item.itemId.c_str())).itemId > 0) {
    this->m_moveInfo->Move(this->m_viewer->geometry.x, this->m_viewer->geometry.y + this->m_viewer->geometry.height);
  } else {
    this->m_moveInfo->Move(-1000, -1000);
  }
}

// OFFSET: 0x008DB1F0
// FUNCTION: fn_12158
void UIAutoMessageWnd::OnCreate(int, int) {
  this->m_edit = new UIEditCtrl();
  this->m_edit->SetSize(this->geometry.width - 77, 16);
  this->m_edit->Move(15, 22);
  this->m_edit->maximum = 100;
  this->m_edit->Background(232, 232, 232);
  this->m_edit->SetText(g_session.autoReplyText.c_str());
  this->m_edit->SelectAll();
  this->AddChild(this->m_edit);

  {
    const std::string prefix("유저인터페이스\\");
    const int x = this->geometry.width - 55;
    const int y = this->geometry.height - 32;
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + "btn_ok" + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + "btn_ok_a" + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + "btn_ok_b" + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(x, y);
    button->SetId(ID_OK);
    this->AddChild(button);
  }
  this->m_message0 = ID_OK;
}

// OFFSET: 0x008EC840
// FUNCTION: fn_12209
void UInCash_CallWnd::OnCreate(int, int) {
  int positions[3] = {0};
  int ids[3] = {192};
  const char* names[8] = {"NC_CashShop"};
  const std::string prefix("유저인터페이스\\basic_interface\\");
  for (int index = 0; index < 1; ++index) {
    auto* button = new UIBitmapButton();
    button->SetBitmap((prefix + names[index] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + names[index] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + names[index] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(0, positions[index]);
    button->SetId(ids[index]);
    this->AddChild(button);
  }
}

// OFFSET: 0x008D7790
// FUNCTION: fn_12123
std::string CartTypeName(int type) {
  const std::string names[] = {
      "NOTHING_CART",
      "손수레",
      "손수레1",
      "손수레2",
      "손수레3",
      "손수레4",
      "손수레5",
      "손수레6",
      "손수레7",
      "손수레8",
      "선물상자카트",
      "포링싣은카트",
      "포링카트",
      "마도카트",
  };
  return names[type];
}

// OFFSET: 0x008D7460
// FUNCTION: fn_12119
inline int CSession::GetTraitStat(int type) {
  std::map<int, int>& traitStats = this->m_traitStats;
  return traitStats[type];
}

// OFFSET: 0x008C7F00
// FUNCTION: fn_11946
UIItemIdentifyWnd::UIItemIdentifyWnd()
    : UIFrameWnd(0), m_placement(nullptr) {
}

// OFFSET: 0x008C7EA0
// FUNCTION: fn_11945
UIItemCompositionWnd::UIItemCompositionWnd()
    : UIItemIdentifyWnd(), m_compositionPlacement(nullptr) {
}

// OFFSET: 0x008CAD70
// FUNCTION: fn_51202
UIItemCompositionWnd::~UIItemCompositionWnd() = default;

// OFFSET: 0x008C90E0
// FUNCTION: fn_11976
UISpellListWnd::UISpellListWnd() : UIItemIdentifyWnd() {
  this->m_sourceSkillId = 0;
}

// OFFSET: 0x00900B10
// FUNCTION: fn_12370
int UIPetEggListWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_ADDITEM: {
    const char* itemName = reinterpret_cast<const char*>(argument1);
    const std::uint32_t identity = static_cast<std::uint32_t>(argument2);
    const ITEM_INFO item = g_session.LookupClientItemByIdentity(identity);
    this->m_items.push_back(item);
    this->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
    return 0;
  }
  case UM_REFRESH:
    this->UpdateScroll();
    this->Invalidate();
    return 0;
  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN: {
    const int previous = this->m_scroll;
    if (message == UM_SCROLLVERTPAGEUP) {
      this->m_scroll = previous - this->m_rows + 1;
    } else if (message == UM_SCROLLVERTPAGEDOWN) {
      this->m_scroll = previous + this->m_rows - 1;
    } else {
      this->m_scroll += static_cast<int>(argument1);
    }
    if (previous != this->m_scroll) {
      this->UpdateScroll();
      this->Invalidate();
    }
    return this->m_scroll - previous;
  }
  case UM_COMMAND: {
    this->RecordResponse(static_cast<int>(argument1), argument2, this->m_selected, argument4);
    if (g_replayAnimationScaling != 0) {
      this->m_selected = static_cast<int>(argument3);
    }
    switch (argument1) {
    case ID_OK: {
      int found = 0;
      ITEM_INFO item = this->GetItem(this->m_selected, &found);
      if (found) {
        g_modeMgr.currentMode->SendMsg(MM_PETEGG_SELECT_FROM_LIST, item.itemIndex, 0, 0, 0);
      }
      break;
    }
    case ID_CANCEL:
      g_windowMgr.CloseWindow(WID_PETEGGLISTWND);
      break;
    }
    return 0;
  }
  default:
    return 0;
  }
}

// OFFSET: 0x008C8330
// FUNCTION: fn_11952
UIMakingArrowListWnd::UIMakingArrowListWnd()
    : UIItemIdentifyWnd() {
}

// OFFSET: 0x008CB090
// FUNCTION: fn_51203
UIMakingArrowListWnd::~UIMakingArrowListWnd() = default;

// OFFSET: 0x008D4320
// FUNCTION: fn_12107
std::vector<unsigned char> UIChooseWarpWnd::GetReplayData() {
  std::vector<unsigned char> records;
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHOOSE_WARP_BEGIN, nullptr, 0));
  for (auto choice = this->m_choices.begin(); choice < this->m_choices.end(); ++choice) {
    AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHOOSE_WARP_CHOICE, choice->c_str(), choice->size()));
  }
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_CHOOSE_WARP_END, nullptr, 0));
  return records;
}

// OFFSET: 0x008D4E70
// FUNCTION: fn_12110
std::vector<unsigned char> UIExchangeWnd::GetReplayData() {
  std::vector<unsigned char> records;
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_EXCHANGE_BEGIN, nullptr, 0));
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_EXCHANGE_PARTNER_ID, &this->partnerId, sizeof(this->partnerId)));
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_EXCHANGE_PARTNER_LEVEL, &this->partnerLevel, sizeof(this->partnerLevel)));
  AppendReplayRecord(records, BuildReplayTaggedRecord(REPLAY_CHUNK_EXCHANGE_PARTNER_NAME, this->partnerName.c_str(), this->partnerName.size()));
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_EXCHANGE_IS_LOCAL_TRADER, &this->isLocalTrader, sizeof(this->isLocalTrader)));
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_EXCHANGE_LOCAL_CONFIRMED, &this->localConfirmed, sizeof(this->localConfirmed)));
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_EXCHANGE_REMOTE_CONFIRMED, &this->remoteConfirmed, sizeof(this->remoteConfirmed)));
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_EXCHANGE_LOCAL_ACCEPTED, &this->localAccepted, sizeof(this->localAccepted)));
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_EXCHANGE_REMOTE_ACCEPTED, &this->remoteAccepted, sizeof(this->remoteAccepted)));
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_EXCHANGE_END, nullptr, 0));
  return records;
}

// OFFSET: 0x008D6D40
// FUNCTION: fn_12117
std::vector<unsigned char> UISayDialogWnd::GetReplayData() {
  std::vector<unsigned char> records;
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SAY_DIALOG_BEGIN, nullptr, 0));
  const std::vector<std::string>& texts = this->m_viewer->m_texts;
  for (auto text = texts.begin(); text != texts.end(); ++text) {
    AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SAY_DIALOG_TEXT, text->c_str(), text->size()));
  }
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SAY_DIALOG_RESPONSE_PENDING, &this->m_responsePending, sizeof(this->m_responsePending)));
  AppendReplayRecord(records, MakeReplayTaggedRecord(REPLAY_CHUNK_SAY_DIALOG_END, nullptr, 0));
  return records;
}

// OFFSET: 0x008E30B0
// FUNCTION: fn_12180
void UILoadingWnd::OnCreate(int, int) {
  // GLOBAL: gl_25392
  static int s_loadingScreenIndex;

  this->m_progressBar = new UIBarGraph2();
  this->m_progressBar->SetSize(240, 15);
  this->m_progressBar->Move(0, 0);
  this->m_progressBar->SetValue(0.0f);
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(22, 2, red, green, blue);
  this->m_progressBar->m_fillRed = red;
  this->m_progressBar->m_fillGreen = green;
  this->m_progressBar->m_fillBlue = blue;
  this->AddChild(this->m_progressBar);

  const int count = static_cast<int>(g_loadingScreens.size());
  char name[MAX_PATH];
  if (g_session.m_localMapMove == 1) {
    std::strcpy(name, "유저인터페이스\\loading_airplane.jpg");
  } else if (!g_session.m_randomLoadingScreen) {
    if (s_loadingScreenIndex < count) {
      std::strcpy(name, g_loadingScreens[s_loadingScreenIndex++].c_str());
    } else {
      s_loadingScreenIndex = 0;
      std::strcpy(name, "유저인터페이스\\loading00.jpg");
    }
  } else if (count != 0) {
    std::strcpy(name, g_loadingScreens[std::rand() % count].c_str());
  } else {
    std::strcpy(name, "유저인터페이스\\loading00.jpg");
  }

  ResourceMgr::Instance().Load(Resolve(name));
  g_windowMgr.SetBackgroundSurface(static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(name))));
}
// OFFSET: 0x008C8A50
// FUNCTION: fn_11966
UIPetEggListWnd::UIPetEggListWnd()
    : UIItemIdentifyWnd() {
}

// OFFSET: 0x008CB650
// FUNCTION: fn_51204
UIPetEggListWnd::~UIPetEggListWnd() = default;

// OFFSET: 0x008D1E80
// FUNCTION: fn_12096
void UIEquipWnd::DrawEquipSlots() {
  if (this->m_page == EQUIPMENT_PAGE_COSTUME) {
    auto* frame = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\equipwin_special.bmp")));
    if (frame) {
      this->DrawBitmap(0, this->m_contentTop + 14, frame, false);
    }
  }

  int iconX[2] = {6, 251};
  int nameX[2] = {28, 167};
  const int rowOffsets[4] = {0, 26, 52, 78};
  int shopId = g_session.FindShopId("");
  if (g_session.GetShopType(shopId)) {
    shopId = -1;
  }

  for (int slot = 0; slot < 10; ++slot) {
    ITEM_INFO item;
    if (this->m_page == EQUIPMENT_PAGE_COSTUME) {
      if (this->m_viewOther == 0) {
        item = g_session.GetCostumeItemAt(slot);
      } else {
        item = g_session.GetAlternateCostumeItemAt(slot);
      }
    } else if (this->m_viewOther == 0) {
      item = g_session.GetEquippedItemAt(slot);
    } else {
      item = g_session.GetAlternateEquippedItemAt(slot);
    }

    if (item.itemIndex > 0) {
      if (item.quantity == 1) {
        const int row = slot % 4;
        if (slot < 8) {
          this->DrawItemIcon(iconX[slot / 4], this->m_contentTop + 44 + row * 26, item, 0);
          this->DrawItemName(nameX[slot / 4] + 5, this->m_contentTop + rowOffsets[row] + 51, 70, &item, 0, 0, 12);
        } else {
          this->DrawItemIcon(iconX[row], this->m_contentTop + 18, item, 0);
          this->DrawItemName(nameX[slot - 8] + 5, this->m_contentTop + 25, 70, &item, 0, 0, 12);
        }
      }

      if (0 < item.grade) {
        if (slot < 8) {
          this->DrawBitmap(
            iconX[slot / 4], this->m_contentTop + 56 + (slot % 4) * 26,
            static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\grade_icon%d.bmp", item.grade).c_str()))),
            true
          );
        } else {
          this->DrawBitmap(
            iconX[slot % 4], this->m_contentTop + 30,
            static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\grade_icon%d.bmp", item.grade).c_str()))),
            true
          );
        }
      }

      if (shopId != -1 && g_session.GetShopEntry(0, std::atoi(item.itemId.c_str())).first == 0) {
        const int row = slot % 4;
        const int column = slot < 8 ? slot / 4 : row;
        auto* banned = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\ban.bmp")));
        int y = (row + 1) * 26 + this->m_contentTop;
        const int top = this->m_contentTop;
        y = slot >= 8 ? top : y;
        y += 18;
        this->DrawBitmap(iconX[column], y, banned, true);
      }
    }
  }
}

// OFFSET: 0x008F6560
// FUNCTION: fn_12318
void UIEquipWnd::RefreshTitleList() {
  this->m_titleList->Clear();
  this->m_titleList->AddLine(LookupMessage(MSI_TAKEOFF_TITLE), 0);
  for (std::vector<int>::iterator it = g_session.jobTitles.begin(); it != g_session.jobTitles.end(); ++it) {
    const std::string title = g_session.GetJobTitleString(*it);
    this->m_titleList->AddLine(title.c_str(), *it);
  }
}

// OFFSET: 0x008F5580
// FUNCTION: fn_12304
void UIItemCollectionWnd::OnRBtnDown(int x, int y) {
  int slotX;
  int slotY;
  const int index = this->CardSlotAt(x, y, &slotX, &slotY);
  if (index == -1) {
    return;
  }

  ITEM_INFO card;
  card.identified = 1;
  card.itemType = TYPE_CARD;
  card.refiningLevel = 0;
  card.SetItemId(this->m_item.cards[index]);
  UIWindow* window = g_windowMgr.EnsureWindow(WID_COMBINEDCARDITEMCOLLECTIONWND);
  window->SendMsg(nullptr, UM_SET_IDENTIFIY_INFO, card.identified, 0, 0, 0);
  if (index >= this->m_item.SlotCount()) {
    window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&card), 1, 0, 0);
  } else {
    window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&card), 0, 0, 0);
  }

  if (UIItemCollectionWnd* comparison = g_windowMgr.itemCollectionComparisonWnd) {
    comparison->ShowComparisonCardInfo(index);
  }
}

// OFFSET: 0x008F5790
// FUNCTION: fn_12305
void UIItemCollection_ComparisonWnd::OnRBtnDown(int x, int y) {
  int slotX;
  int slotY;
  const int index = this->CardSlotAt(x, y, &slotX, &slotY);
  if (index == -1) {
    return;
  }

  ITEM_INFO card;
  card.identified = 1;
  card.itemType = TYPE_CARD;
  card.refiningLevel = 0;
  card.SetItemId(this->m_item.cards[index]);
  UIWindow* window = g_windowMgr.EnsureWindow(WID_COMBINEDCARDITEMCOLLECTIONWND);
  window->SendMsg(nullptr, UM_SET_IDENTIFIY_INFO, card.identified, 0, 0, 0);
  if (index >= this->m_item.SlotCount()) {
    window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&card), 1, 0, 0);
  } else {
    window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(&card), 0, 0, 0);
  }
}

// OFFSET: 0x008F3660
// FUNCTION: fn_12270
void UIEquipWnd::OnLBtnDown(int x, int y) {
  if (y < 17) {
    this->UIFrameWnd::OnLBtnDown(x, y);
  }

  if (this->m_viewOther != 0) {
    return;
  }

  ITEM_INFO item = this->ItemIconAt(x, y);
  if (item.itemIndex <= 0) {
    return;
  }

  if (item.quantity > 0) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    const EquipSlots slots = g_session.GetEquipSlots(item.wearLocation);
    if (this->m_page == EQUIPMENT_PAGE_COSTUME) {
      mode->BeginDragItem(DRAG_ITEM_EQUIP_COSTUME, item, item.quantity, std::get<0>(slots));
    } else {
      mode->BeginDragItem(DRAG_ITEM_EQUIP, item, item.quantity, std::get<0>(slots));
    }
  }

  if (HIBYTE(GetAsyncKeyState(VK_SHIFT))) {
    if (g_windowMgr.GetHoverWindow() && item.identified != 0) {
      if (g_windowMgr.GetHoverWindow()->geometry.id == ID_NPC_TEXT_EDIT) {
        g_windowMgr.npcTextEditDialogWnd->InsertItemTag(item);
      } else if (g_windowMgr.GetHoverWindow()->geometry.id == ID_WHISPER_EDIT) {
        static_cast<UIChatEditCtrl*>(g_windowMgr.GetHoverWindow())->InsertItemLink(item);
      } else if (g_windowMgr.GetHoverWindow()->geometry.id == ID_CHAT_EDIT) {
        static_cast<UIChatEditCtrl*>(ChatWindow()->m_chatEdit)->InsertItemLink(item);
      } else if (g_windowMgr.GetHoverWindow()->geometry.id == ID_RODEX_COMPOSE_EDIT) {
        g_windowMgr.rodexComposeWnd->InsertItemTag(item);
      } else if (g_windowMgr.GetHoverWindow()->geometry.id == ID_CHATROOM_EDIT) {
        static_cast<UIChatEditCtrl*>(g_windowMgr.GetHoverWindow())->InsertItemLink(item);
      }
    }
  }
}

// OFFSET: 0x008C9880
// FUNCTION: fn_11986
UInCashWnd::UInCashWnd() : UIItemBaseWnd() {
  this->m_placement = nullptr;
  this->m_tab = 0;
  this->m_selected = 0;
  this->m_pageCount = 0;
  this->m_page = 0;
  this->m_dragTab = 0;
  this->m_totalPrice = 0;
  this->m_firstOther = 0;
  this->m_cashBalance = 0;
  this->m_pointBalance = 0;
  this->m_rowHeight = 106;
  this->m_listTop = 56;
  this->m_listHeight = 32;
}

// OFFSET: 0x008CBE70
// FUNCTION: fn_48586
UInCashWnd::~UInCashWnd() = default;

// OFFSET: 0x008F33F0
// FUNCTION: fn_12267
void UInCashWnd::OnLBtnDblClk(int x, int y) {
  ITEM_INFO item = this->ItemAt(x, y);
  if (item.itemIndex <= 0 || this->m_selected >= 0) {
    return;
  }

  g_modeMgr.GetGameMode();
  this->m_selected = ~this->m_selected;
  g_session.RemoveItem1720ByName(item);
  this->m_totalPrice -= item.realPrice * item.quantity;
  this->m_otherItems.erase(this->m_otherItems.begin(), this->m_otherItems.end());

  const int count = g_session.GetNumPurchaseItems();
  for (int index = 0; index < count; ++index) {
    ITEM_INFO other = g_session.GetPurchaseItemInfoBySequence(index);
    if (other.itemIndex > 0) {
      this->m_otherItems.push_back(other);
    }
  }

  if (g_session.GetNumPurchaseItems() == 3) {
    this->m_firstOther = 0;
    this->m_otherScroll->SetPosition(0);
    this->m_otherScroll->SetRange(4, 4, 4);
    this->m_otherScroll->Invalidate();
    this->m_otherScroll->Show(WINDOW_HIDDEN);
  } else if (g_session.GetNumPurchaseItems() > 3 && g_session.GetNumPurchaseItems() < 7) {
    this->m_otherScroll->SetRange(4, 4, g_session.GetNumPurchaseItems() + 1);
    if (this->m_firstOther > g_session.GetNumPurchaseItems() - 3) {
      const int lastIndex = g_session.GetNumPurchaseItems() - 3;
      this->m_firstOther = lastIndex;
      this->m_otherScroll->SetPosition(lastIndex);
    }
    this->m_otherScroll->Invalidate();
  }
}

// OFFSET: 0x008FEB00
// FUNCTION: fn_12355
int UIMakingArrowListWnd::SendMsg(UIWindow*, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_CLEAR_ITEM:
    this->m_items.clear();
    break;
  case UM_ADDITEM: {
    ITEM_INFO item;
    item.SetItemId(*reinterpret_cast<const int*>(a));
    item.identified = 1;
    this->m_items.push_back(item);
    this->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
    break;
  }
  case UM_REFRESH:
    this->UpdateScroll();
    this->Invalidate();
    break;
  case UM_SETINFO:
    this->listType = static_cast<std::int16_t>(a);
    break;
  case UM_SCROLLVERT:
  case UM_SCROLLVERTPAGEUP:
  case UM_SCROLLVERTPAGEDOWN: {
    const int previous = this->m_scroll;
    if (message == UM_SCROLLVERTPAGEUP) {
      this->m_scroll = previous - this->m_rows + 1;
    } else if (message == UM_SCROLLVERTPAGEDOWN) {
      this->m_scroll = previous + this->m_rows - 1;
    } else {
      this->m_scroll += static_cast<int>(a);
    }
    if (previous != this->m_scroll) {
      this->UpdateScroll();
      this->Invalidate();
    }
    return this->m_scroll - previous;
  }
  case UM_COMMAND: {
    this->RecordResponse(static_cast<int>(a), b, c, this->m_selected);
    if (g_replayAnimationScaling != 0) {
      this->m_selected = static_cast<int>(d);
      this->Invalidate();
    }
    switch (a) {
    case ID_OK: {
      int found;
      ITEM_INFO item = this->GetItem(this->m_selected, &found);
      if (found != 0) {
        if (this->listType == MAKING_ITEM_LIST_ARROW) {
          CMode* mode = g_modeMgr.currentMode;
          mode->SendMsg(MM_ARROW_FROM_LIST, item.GetItemId(), 0, 0, 0);
        } else {
          CMode* mode = g_modeMgr.currentMode;
          mode->SendMsg(MM_ITEM_FROM_LIST, item.GetItemId(), this->listType, 0, 0);
        }
        g_windowMgr.CloseWindow(WID_MAKINGARROWLISTWND);
      }
      break;
    }
    case ID_CANCEL:
      if (this->listType == MAKING_ITEM_LIST_ARROW) {
        g_modeMgr.currentMode->SendMsg(MM_ARROW_FROM_LIST, -1, 0, 0, 0);
      } else {
        g_modeMgr.currentMode->SendMsg(MM_ITEM_FROM_LIST, -1, this->listType, 0, 0);
      }
      g_windowMgr.CloseWindow(WID_MAKINGARROWLISTWND);
      break;
    }
    break;
  }
  case UM_REPLAY_FRAMED_DATA: {
    const unsigned char* records = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    std::memcpy(&header, records, sizeof(header));
    unsigned int position = sizeof(header);
    if (REPLAY_CHUNK_MAKING_ARROW_LIST_BEGIN != header.id) {
      break;
    }
    bool scanning = true;
    while (scanning && static_cast<unsigned int>(b) > position) {
      std::memcpy(&header, records + position, sizeof(header));
      position += sizeof(header);
      switch (header.id) {
      case REPLAY_CHUNK_MAKING_ARROW_LIST_END:
        scanning = false;
        break;
      case REPLAY_CHUNK_MAKING_ARROW_LIST_LIST_TYPE: {
        int value = 0;
        std::memcpy(&value, records + position, header.bytes);
        position += header.bytes;
        this->SendMsg(nullptr, UM_SETINFO, static_cast<std::int16_t>(value), 0, 0, 0);
        break;
      }
      case REPLAY_CHUNK_MAKING_ARROW_LIST_ITEM: {
        int value = 0;
        std::memcpy(&value, records + position, header.bytes);
        position += header.bytes;
        this->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(&value), 0, 0, 0);
        break;
      }
      default:
        position += header.bytes;
        break;
      }
    }
    break;
  }
  }
  return 0;
}

// OFFSET: 0x008F6050
// FUNCTION: fn_45761
inline void UITipboxWnd::AdvanceDots() {
  if (this->m_frameTime - this->m_buildTime >= 300) {
    this->m_buildTime = timeGetTime();
    for (std::size_t index = 0; index < this->m_dots.size(); ++index) {
      if (!this->m_dots[index].visible) {
        this->m_dots[index].visible = true;
        break;
      }
      if (this->m_dots.size() - 1 == index) {
        for (std::size_t dot = 0; dot < this->m_dots.size(); ++dot) {
          this->m_dots[dot].visible = false;
        }
      }
    }
  }
}

// OFFSET: 0x008CEBD0
// FUNCTION: fn_51064
void UITipboxWnd::ProcessAnimations() {
  this->AdvanceDots();
  this->UpdateAnimations();
  this->m_frameTime = timeGetTime();
}

// OFFSET: 0x008F50E0
// FUNCTION: fn_12301
void UITipboxWnd::OnProcess() {
  if (this->refreshPending == true) {
    this->refreshPending = false;
    const int index = g_itemTagOwner->paragraphIndex < 0 ? 0 : g_itemTagOwner->paragraphIndex;
    const std::string text = g_itemTagOwner->m_currentEntry.paragraphs[index];
    std::vector<std::string> lines;
    WrapPlainText(text.c_str(), lines, 1000);
    this->tipViewer->Clear();
    for (std::size_t line = 0; line < lines.size(); ++line) {
      this->tipViewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(lines[line].c_str()), 32, 0, 0);
    }
    this->Invalidate();
  }
  if (g_itemTagOwner->HasImages() == true) {
    this->Invalidate();
  }
  this->ProcessAnimations();
}

// OFFSET: 0x008F8A40
// FUNCTION: fn_12333
int UIChooseWarpWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_DOWNPUSH:
    this->m_list->SendMsg(nullptr, UM_DOWNPUSH, 0, 0, 0, 0);
    break;
  case UM_UPPUSH:
    this->m_list->SendMsg(nullptr, UM_UPPUSH, 0, 0, 0, 0);
    break;
  case UM_COMMAND: {
    this->RecordResponse(static_cast<int>(a), b, c, d);
    switch (a) {
    case ID_OK: {
      const int selected = this->m_list->selected;
      if (selected != -1) {
        g_modeMgr.GetGameMode()->SendMsg(MM_SELECT_WARPPOINT, reinterpret_cast<std::intptr_t>(this->m_choices[selected].c_str()), this->skillId, 0, 0);
        g_windowMgr.CloseWindow(WID_CHOOSEWARPWND);
      }
      break;
    }
    case ID_CANCEL:
      g_modeMgr.GetGameMode()->SendMsg(MM_SELECT_WARPPOINT, reinterpret_cast<std::intptr_t>("cancel"), this->skillId, 0, 0);
      g_windowMgr.CloseWindow(WID_CHOOSEWARPWND);
      break;
    }
    break;
  }
  case UM_SETSKID:
    this->skillId = static_cast<int>(a);
    break;
  case UM_SETCHOOSE:
    if (a != 0) {
      const char* choice = reinterpret_cast<const char*>(a);
      if (std::string(choice) == "Random") {
        this->m_list->AddLine(LookupMessage(MSI_RANDOM_POS));
      } else if (std::string(choice) == "cancel") {
        this->m_list->AddLine(LookupMessage(MSI_CANCEL));
      } else {
        this->m_list->AddLine(g_session.GetMapDisplayName(g_session.GatName2RswName(choice)));
      }
      this->m_choices.push_back(choice);
    }
    break;
  case UM_REPLAY_FRAMED_DATA: {
    const unsigned char* records = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    std::memcpy(&header, records, sizeof(header));
    unsigned int position = sizeof(header);
    if (REPLAY_CHUNK_CHOOSE_WARP_BEGIN != header.id) {
      break;
    }
    bool scanning = true;
    while (scanning && static_cast<unsigned int>(b) > position) {
      std::memcpy(&header, records + position, sizeof(header));
      position += sizeof(header);
      switch (header.id) {
      case REPLAY_CHUNK_CHOOSE_WARP_END:
        this->SendMsg(nullptr, UM_SETCHOOSE, reinterpret_cast<std::intptr_t>("cancel"), 0, 0, 0);
        scanning = false;
        break;
      case REPLAY_CHUNK_CHOOSE_WARP_CHOICE: {
        char text[260] = {};
        std::memcpy(text, records + position, header.bytes);
        position += header.bytes;
        this->SendMsg(nullptr, UM_SETCHOOSE, reinterpret_cast<std::intptr_t>(text), 0, 0, 0);
        break;
      }
      default:
        position += header.bytes;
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

// OFFSET: 0x008F26B0
// FUNCTION: fn_12256
void UITipboxWnd::Paint() {
  this->ClearSurface(0xFFFF00FF);
  this->DrawTitleBar(true, LookupMessage(MSI_TIPBOX), 0);

  this->DrawBitmap(0, 17, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\tipbox\\TipboxBG.bmp"))), false);

  if (this->IsSearchResultsVisible()) {
    const char* path = g_itemTagOwner->HasSearchResults() == true ? "유저인터페이스\\tipbox\\img_loading.bmp"
                                                               : "유저인터페이스\\tipbox\\img_NoSearchResults.bmp";
    auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path)));
    this->DrawBitmap(1, 17, bitmap, false);
  } else {
    CTipBoxMgr* manager = g_itemTagOwner;
    switch (manager->m_image.kind) {
    case TIP_BOX_IMAGE_BITMAP:
      if (manager->m_currentEntry.imageCell == 5 && manager->m_currentEntry.imageScalePercent == 100) {
        this->DrawBitmap(1, 17, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((manager->m_currentEntry.bitmapName + ".bmp").c_str()))), false);
      } else {
        CTexture* texture = g_texMgr.Load(manager->m_image.path.c_str(), 0, false, true, false);
        this->geometry.surface->DrawScaledSurface(
          static_cast<int>(manager->m_image.x), static_cast<int>(manager->m_image.y), static_cast<int>(manager->m_image.width),
          static_cast<int>(manager->m_image.height), texture, texture->Width(), texture->Height(), manager->m_image.scale, manager->m_image.scale, 0xFFFFFFFF,
          false, 0, 0, manager->m_image.clipX, manager->m_image.clipY
        );
      }
      break;
    case TIP_BOX_IMAGE_SPRITE: {
      auto* action = static_cast<CActRes*>(ResourceMgr::Instance().Load(manager->m_image.path + ".act"));
      auto* sprite = static_cast<CSprRes*>(ResourceMgr::Instance().Load(manager->m_image.path + ".spr"));
      if (!action || !sprite) {
        return;
      }

      SpriteFrameCell& cell = const_cast<SpriteFrameCell&>(action->Frame(0, 0).Cell(0));
      cell.x = 0;
      cell.y = 0;
      cell.scaleX = 1.0f;
      cell.scaleY = 1.0f;
      this->AddSpriteCellOverlay(
        static_cast<int>(manager->m_image.x), static_cast<int>(manager->m_image.y), 0, 0, sprite->images[0][0], &cell, 1.0f, 0.0f, 0xFFFFFFFF,
        sprite->palette, manager->m_image.scale
      );
      break;
    }
    case TIP_BOX_IMAGE_NONE:
      this->DrawBitmap(1, 17, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\tipbox\\img_noImage.bmp"))), false);
      break;
    }
  }

  this->PaintAnimations();
  this->DrawBitmap(241, 17, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\tipbox\\bg_tipbox.bmp"))), false);
  this->DrawBitmap(0, 337, static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\tipbox\\btnbar_bottom.bmp"))), false);
}

// OFFSET: 0x008E9370
// FUNCTION: fn_12203
void UITipOfTheDayWnd::OnCreate(int width, int height) {
  const std::string prefix("유저인터페이스\\");
  const char* names[3][3] = {{"btn_back", "btn_back_a", "btn_back_b"}, {"btn_next", "btn_next_a", "btn_next_b"}, {"btn_close", "btn_close_a", "btn_close_b"}};
  int ids[3] = {ID_PREV, ID_NEXT, ID_CLOSE};
  int positions[3][2] = {{144, this->geometry.height - 24}, {189, this->geometry.height - 24}, {234, this->geometry.height - 24}};
  const char* tooltips[3] = {"", "", "/tip"};

  constexpr int buttonCount = sizeof(names) / sizeof(names[0]);
  for (int index = 0; index < buttonCount; ++index) {
    UIBitmapButton* button = new UIBitmapButton();
    button->SetBitmap((prefix + names[index][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
    button->SetBitmap((prefix + names[index][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
    button->SetBitmap((prefix + names[index][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
    button->SetSize(button->BitmapWidth(), button->BitmapHeight());
    button->Move(positions[index][0], positions[index][1]);
    button->SetId(ids[index]);
    button->SetTooltip(tooltips[index]);
    this->AddChild(button);
  }

  this->m_message0 = ID_PREV;

  this->m_textViewer = new UITextViewer();
  this->m_textViewer->Configure(10, 22, width - 20, height - 55, 0);
  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);
  const COLORREF rgb = RGB(red, green, blue);
  this->m_textViewer->SetBackgroundColor(rgb | 0xFF000000u);
  this->AddChild(this->m_textViewer);

  this->m_showTipsAtStartup = g_window315Enabled;
  UICheckBox* checkBox = new UICheckBox();
  checkBox->SetSize(this->TextWidth(LookupMessage(MSI_SHOWTIPSATSTARTUP), 0, 0, 12, 0, 0) + 12, 12);
  checkBox->SetImages("유저인터페이스\\checkbox_1.bmp", "유저인터페이스\\checkbox_0.bmp", LookupMessage(MSI_SHOWTIPSATSTARTUP));
  checkBox->Move(10, height - 20);
  checkBox->SetChecked(this->m_showTipsAtStartup);
  this->AddChild(checkBox);

  if (g_tipOfTheDay.Size() != 0) {
    const int random = std::rand();
    const int index = random % g_tipOfTheDay.Size();
    this->m_tipIndex = index;
    const StringList& tip = g_tipOfTheDay.GetTip(index);
    this->m_textViewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_DIDYOUKNOW)), 38, 0, 0);
    for (unsigned line = 0; line < tip.size(); ++line) {
      this->m_textViewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(tip[line].c_str()), 38, 0, 0);
    }
  }
}

// OFFSET: 0x008E9C90
// FUNCTION: fn_12204
void UITipboxWnd::OnCreate(int width, int) {
  this->showAtStartup = g_window315Enabled;
  this->m_message0 = ID_FIND;

  unsigned red, green, blue;
  g_skinInfo.PaletteChannels(2, 2, red, green, blue);

  this->tipViewer = new UITagTextViewer();
  this->tipViewer->SetSize(226, 245);
  {
    UITagTextViewer* viewer = this->tipViewer;
    const COLORREF rgb = RGB(red, green, blue);
    viewer->m_backgroundColor = rgb | 0xFF000000u;
    viewer->Invalidate();
  }
  this->tipViewer->m_textWidth = 188;
  this->tipViewer->Move(250, 70);
  this->AddChild(this->tipViewer);
  this->tipViewer->Show(WINDOW_VISIBLE);

  int y = 50;
  for (UIStaticText** titles = this->m_titleTexts; y < 90; ++titles) {
    *titles = new UIStaticText();
    (*titles)->SetSize(220, 18);
    (*titles)->SetText("", 0);
    (*titles)->SetFont(0, 13, 1, 0);
    (*titles)->SetColor(44, 77, 160);
    (*titles)->Move(254, y);
    this->AddChild(*titles);
    y += 20;
  }

  TipBoxEntry& entry = g_itemTagOwner->SelectRandomTip();

  this->m_pageText = new UIStaticText();
  this->m_pageText->SetSize(150, 20);
  this->m_pageText->SetText("1", 0);
  this->m_pageText->SetFont(0, 12, 1, 0);
  this->m_pageText->SetColor(44, 77, 160);
  this->AddChild(this->m_pageText);

  const std::string separator = "/";
  this->m_pageTotalText = new UIStaticText();
  this->m_pageTotalText->SetSize(90, 15);
  this->m_pageTotalText->SetText((separator + IntToString(static_cast<int>(entry.paragraphs.size()), 0)).c_str(), 0);
  this->m_pageTotalText->SetFont(0, 12, 0, 0);
  this->m_pageTotalText->SetColor(44, 77, 160);
  this->AddChild(this->m_pageTotalText);

  UIBitmapButton* searchButton = new UIBitmapButton();
  searchButton->SetBitmap("유저인터페이스\\tipbox\\btn_searchbar_normal.bmp", BUTTON_STATE_NORMAL, 0);
  searchButton->SetBitmap("유저인터페이스\\tipbox\\btn_searchbar_over.bmp", BUTTON_STATE_HOVER, 0);
  searchButton->SetBitmap("유저인터페이스\\tipbox\\btn_searchbar_press.bmp", BUTTON_STATE_PRESSED, 0);
  searchButton->SetSize(searchButton->BitmapWidth(), searchButton->BitmapHeight());
  searchButton->Move(448, 21);
  searchButton->SetId(ID_FIND);
  this->AddChild(searchButton);

  UICheckBox* checkBox = new UICheckBox();
  checkBox->SetSize(this->TextWidth(LookupMessage(MSI_TIPBOX_START_OPEN), 0, 0, 12, 0, 0) + 12, 14);
  checkBox->SetImages("유저인터페이스\\tipbox\\checkBox_check.bmp", "유저인터페이스\\tipbox\\checkBox.bmp", LookupMessage(MSI_TIPBOX_START_OPEN));
  checkBox->Move(9, 347);
  checkBox->SetChecked(this->showAtStartup);
  checkBox->SetId(ID_CHECK);
  this->AddChild(checkBox);

  UIBmpTextButton* closeButton = new UIBmpTextButton();
  closeButton->SetBitmap("유저인터페이스\\tipbox\\btn_close_normal.bmp", BUTTON_STATE_NORMAL, 0);
  closeButton->SetBitmap("유저인터페이스\\tipbox\\btn_close_over.bmp", BUTTON_STATE_HOVER, 0);
  closeButton->SetBitmap("유저인터페이스\\tipbox\\btn_close_press.bmp", BUTTON_STATE_PRESSED, 0);
  closeButton->SetSize(closeButton->BitmapWidth(), closeButton->BitmapHeight());
  closeButton->SetText(LookupMessage(MSI_BOOK_CLOSE));
  closeButton->Move(415, 341);
  closeButton->SetId(ID_CLOSE);
  this->AddChild(closeButton);

  this->searchEdit = new UIEditCtrl4();
  this->searchEdit->SetSize(193, 15);
  this->searchEdit->maximum = 150;
  this->searchEdit->TextColor(0, 0, 0, 0xFFFFFFFF);
  static_cast<UIEditCtrl4*>(this->searchEdit)->SetPlaceholderEnabled(true);
  static_cast<UIEditCtrl4*>(this->searchEdit)->SetPlaceholder(LookupMessage(MSI_ENTER_THE_SEARCH_WORD));
  static_cast<UIEditCtrl4*>(this->searchEdit)->SetPlaceholderColor(0xB1B1B1);
  this->searchEdit->Move(253, 22);
  this->searchEdit->Background(255, 255, 255);
  this->AddChild(this->searchEdit);

  this->previousButton = new UIBitmapButton();
  this->previousButton->SetBitmap("유저인터페이스\\tipbox\\bt_arrowL_on.bmp", BUTTON_STATE_NORMAL, 0);
  this->previousButton->SetBitmap("유저인터페이스\\tipbox\\bt_arrowL_on.bmp", BUTTON_STATE_HOVER, 0);
  this->previousButton->SetBitmap("유저인터페이스\\tipbox\\bt_arrowL_on.bmp", BUTTON_STATE_PRESSED, 0);
  this->previousButton->SetBitmap("유저인터페이스\\tipbox\\bt_arrowL_off.bmp", BUTTON_STATE_DISABLED, 0);
  this->previousButton->SetSize(this->previousButton->BitmapWidth(), this->previousButton->BitmapHeight());
  this->previousButton->Move(415, 319);
  this->previousButton->SetId(ID_PREV);
  this->AddChild(this->previousButton);

  this->nextButton = new UIBitmapButton();
  this->nextButton->SetBitmap("유저인터페이스\\tipbox\\bt_arrowR_on.bmp", BUTTON_STATE_NORMAL, 0);
  this->nextButton->SetBitmap("유저인터페이스\\tipbox\\bt_arrowR_on.bmp", BUTTON_STATE_HOVER, 0);
  this->nextButton->SetBitmap("유저인터페이스\\tipbox\\bt_arrowR_on.bmp", BUTTON_STATE_PRESSED, 0);
  this->nextButton->SetBitmap("유저인터페이스\\tipbox\\bt_arrowR_off.bmp", BUTTON_STATE_DISABLED, 0);
  this->nextButton->SetSize(this->nextButton->BitmapWidth(), this->nextButton->BitmapHeight());
  this->nextButton->Move(462, 319);
  this->nextButton->SetId(ID_NEXT);
  this->AddChild(this->nextButton);

  this->searchResults = new UIListBoxID();
  this->searchResults->Configure(250, 50, 216, 266, 0);
  this->searchResults->backgroundColor[0] = 240;
  this->searchResults->backgroundColor[1] = 240;
  this->searchResults->backgroundColor[2] = 240;
  this->searchResults->SetId(ID_OK);
  this->AddChild(this->searchResults);
  this->searchResults->Show(WINDOW_HIDDEN);

  this->tagButton = new UIBitmapButton();
  this->tagButton->SetBitmap("유저인터페이스\\tipbox\\bt_tagcatch_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->tagButton->SetBitmap("유저인터페이스\\tipbox\\bt_tagcatch_mouseon.bmp", BUTTON_STATE_HOVER, 0);
  this->tagButton->SetBitmap("유저인터페이스\\tipbox\\bt_tagcatch_pressed.bmp", BUTTON_STATE_PRESSED, 0);
  this->tagButton->SetBitmap("유저인터페이스\\tipbox\\bt_tagcatch_disabled.bmp", BUTTON_STATE_DISABLED, 0);
  this->tagButton->SetSize(this->tagButton->BitmapWidth(), this->tagButton->BitmapHeight());
  this->tagButton->Move(450, 47);
  this->tagButton->SetId(ID_CATCH_TIP_TAG);
  this->AddChild(this->tagButton);

  this->AddCloseButton("", 0)->Move(width - 15, 3);
  this->RefreshTip();

  if (entry.paragraphs.size() == 1) {
    {
      UIButton* button = this->nextButton;
      button->SetDisabled(1);
      button->Invalidate();
    }
    this->nextButton->Invalidate();
  }
  {
    UIButton* button = this->previousButton;
    button->SetDisabled(1);
    button->Invalidate();
  }
  this->previousButton->Invalidate();
}

// OFFSET: 0x008F1430
// FUNCTION: fn_12254
void UIStorePasswordInputWnd::Paint() {
  const int titleHeight = this->DrawTitleBar(true, LookupMessage(MSI_STORE_PASSWORD_INPUT), 0);
  this->DrawPanelBackground(titleHeight, 0, "");
  this->DrawButtonBar(2, 0, 1);

  std::string prefix("유저인터페이스\\");
  {
    const char* names[3][3] = {
      {"btn_ok", "btn_ok_a", "btn_ok_b"}, {"btn_cancel", "btn_cancel_a", "btn_cancel_b"}, {"btn_change", "btn_change_a", "btn_change_b"}
    };
    int ids[3] = {ID_OK, ID_CANCEL, ID_CHANGE_STORE_PASSWORD};
    int positions[3][2] = {{this->geometry.width - 91, 146}, {this->geometry.width - 46, 146}, {this->geometry.width - 210, 146}};
    const int count = g_session.m_passwordInputAlternate ? 2 : 3;

    for (int i = 0; i < count; ++i) {
      auto* button = new UIBitmapButton();
      button->SetBitmap((prefix + names[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
      button->SetBitmap((prefix + names[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
      button->SetBitmap((prefix + names[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
      button->SetSize(button->BitmapWidth(), button->BitmapHeight());
      button->Move(positions[i][0], positions[i][1]);
      button->SetId(ids[i]);
      this->AddChild(button);
    }
  }

  prefix = "유저인터페이스\\basic_interface\\";
  {
    const char* names[11][3] = {
      {"btn_num1", "btn_num1_a", "btn_num1_b"}, {"btn_num2", "btn_num2_a", "btn_num2_b"}, {"btn_num3", "btn_num3_a", "btn_num3_b"},
      {"btn_num4", "btn_num4_a", "btn_num4_b"}, {"btn_num5", "btn_num5_a", "btn_num5_b"}, {"btn_num6", "btn_num6_a", "btn_num6_b"},
      {"btn_num7", "btn_num7_a", "btn_num7_b"}, {"btn_num8", "btn_num8_a", "btn_num8_b"}, {"btn_num9", "btn_num9_a", "btn_num9_b"},
      {"btn_num0", "btn_num0_a", "btn_num0_b"}, {"btn_numR", "btn_numR_a", "btn_numR_b"}
    };
    int ids[11] = {ID_STORE_PASSWORD_NUM1, ID_STORE_PASSWORD_NUM2, ID_STORE_PASSWORD_NUM3,     ID_STORE_PASSWORD_NUM4,
                   ID_STORE_PASSWORD_NUM5, ID_STORE_PASSWORD_NUM6, ID_STORE_PASSWORD_NUM7,     ID_STORE_PASSWORD_NUM8,
                   ID_STORE_PASSWORD_NUM9, ID_STORE_PASSWORD_NUM0, ID_STORE_PASSWORD_NUM_RESET};
    int positions[11][2] = {{10, 25}, {40, 25}, {70, 25}, {10, 55}, {40, 55}, {70, 55}, {10, 85}, {40, 85}, {70, 85}, {10, 115}, {40, 115}};
    int used[10];
    constexpr int digitCount = sizeof(used) / sizeof(used[0]);
    for (int i = 0; i < digitCount; ++i) {
      used[i] = 0;
    }
    int placed = 0;

    constexpr int buttonCount = sizeof(names) / sizeof(names[0]);
    for (int i = 0; i < buttonCount; ++i) {
      auto* button = new UIBitmapButton();
      button->SetBitmap((prefix + names[i][0] + ".bmp").c_str(), BUTTON_STATE_NORMAL, 0);
      button->SetBitmap((prefix + names[i][1] + ".bmp").c_str(), BUTTON_STATE_HOVER, 0);
      button->SetBitmap((prefix + names[i][2] + ".bmp").c_str(), BUTTON_STATE_PRESSED, 0);
      button->SetSize(button->BitmapWidth(), button->BitmapHeight());
      if (i == digitCount) {
        button->Move(positions[digitCount][0], positions[digitCount][1]);
      } else {
        int slot = rand() % digitCount;
        while (placed != digitCount) {
          if (used[slot] == 0) {
            used[slot] = 1;
            const auto& position = positions[slot];
            button->Move(position[0], position[1]);
            ++placed;
            break;
          }
          slot = rand() % digitCount;
        }
      }
      button->SetId(ids[i]);
      this->AddChild(button);
    }
  }

  std::uint32_t boxColor;
  std::uint32_t textColor;
  std::uint32_t shadowColor;
  if (!g_session.m_passwordInputAlternate) {
    boxColor = 0xFAC8AA;
    textColor = 0xE6E6E6;
    shadowColor = 0;
  } else {
    boxColor = 0xE6E6E6;
    textColor = 0xF0F0F0;
    shadowColor = 0xE6E6E6;
  }

  const char* label = LookupMessage(MSI_STORE_PASSWORD);
  this->DrawEmboldenedText(110, 27, label, textColor, shadowColor, 0, 0, 12);
  this->FillRegion(110, 40, 100, 16, boxColor);
  this->FillRegion(111, 41, 98, 14, 0xFFFFFF);
  if (!g_session.m_passwordInputAlternate && this->isChangingPassword == 0) {
    this->DrawEmboldenedText(110, 63, LookupMessage(MSI_STORE_NEW_PASSWORD), 0xF0F0F0, 0xE6E6E6, 0, 0, 12);
    this->FillRegion(110, 78, 100, 16, 0xE6E6E6);
    this->DrawEmboldenedText(110, 103, LookupMessage(MSI_STORE_RENEW_PASSWORD), 0xF0F0F0, 0xE6E6E6, 0, 0, 12);
    this->FillRegion(110, 117, 100, 16, 0xE6E6E6);
  } else {
    this->DrawEmboldenedText(110, 63, LookupMessage(MSI_STORE_NEW_PASSWORD), 0xE6E6E6, 0, 0, 0, 12);
    this->FillRegion(110, 78, 100, 16, 0xFAE6C8);
    this->DrawEmboldenedText(110, 103, LookupMessage(MSI_STORE_RENEW_PASSWORD), 0xE6E6E6, 0, 0, 0, 12);
    this->FillRegion(110, 117, 100, 16, 0xFAE6C8);
    if (g_session.m_passwordInputAlternate) {
      this->FillRegion(111, 79, 98, 14, 0xFFFFFF);
    }
  }
}

// OFFSET: 0x0090C5A0
// FUNCTION: fn_12449
void UISecondPasswordInputWnd::ShuffleKeypad()
{
  unsigned char digits[10];
  constexpr int digitCount = sizeof(digits) / sizeof(digits[0]);
  for (int index = 0; index < digitCount; ++index)
    digits[index] = static_cast<unsigned char>(index);
  std::mt19937 engine(std::random_device{}());
  std::shuffle(digits, digits + digitCount, engine);
  const int positions[11][2] = {
    {219, 78}, {279, 78}, {339, 78}, {219, 138}, {279, 138}, {339, 138},
    {219, 198}, {279, 198}, {339, 198}, {219, 258}, {279, 258}
  };
  for (int index = 0; index < digitCount; ++index)
    keypadButtons[index]->Move(positions[digits[index]][0], positions[digits[index]][1]);
  Invalidate();
}

namespace {
#pragma pack(push, 1)
struct SecondPasswordHeader {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::int32_t accountId;
};

struct SecondPasswordPacket {
  /* 0000 */ SecondPasswordHeader header;
  /* 0006 */ char password[4];
};

struct SecondPasswordChangePacket {
  /* 0000 */ SecondPasswordHeader header;
  /* 0006 */ char password[4];
  /* 000A */ char newPassword[4];
};
#pragma pack(pop)

static_assert(sizeof(SecondPasswordPacket) == 10);
static_assert(sizeof(SecondPasswordChangePacket) == 14);
}

// OFFSET: 0x00903230
// FUNCTION: fn_12377
int UISecondPasswordInputWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (message == UM_COMMAND) {
    switch (a) {
    case ID_SECOND_PASSWORD_NOT_USED:
      if (std::strlen(this->currentPassword) == static_cast<std::size_t>(this->passwordLength)) {
        std::atoi(this->currentPassword);
        SecondPasswordPacket packet;
        packet.header.packetType = ID_CH_NOT_AVAILABLE_SECOND_PASSWD;
        packet.header.accountId = g_session.m_passwordWndAccountId;
        std::memcpy(packet.password, this->currentPassword, sizeof(packet.password));
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.header.packetType), &packet);
        this->DisableButtons();
        break;
      }
      g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      this->SetInputStage(PASSWORD_INPUT_CURRENT, this->currentPasswordY, 0, 0, true, true, true);
      break;
    case ID_CANCEL:
      if (g_windowMgr.Confirm(LookupMessage(MSI_DO_YOU_REALLY_WANT_TO_QUIT), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0) == ID_YES) {
        g_modeMgr.currentMode->SendMsg(MM_QUIT, 0, 0, 0, 0);
        g_windowMgr.Schedule(this);
      }
      break;

    case ID_OK:
    case ID_NEXT:
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
        if (std::strlen(this->currentPassword) == static_cast<std::size_t>(this->passwordLength)) {
          std::atoi(this->currentPassword);
          SecondPasswordPacket packet;
          packet.header.packetType = ID_CH_SECOND_PASSWD_ACK;
          packet.header.accountId = g_session.m_passwordWndAccountId;
          std::memcpy(packet.password, this->currentPassword, sizeof(packet.password));
          GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.header.packetType), &packet);
          this->DisableButtons();
          break;
        }
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        this->SetInputStage(PASSWORD_INPUT_CURRENT, this->currentPasswordY, 0, 0, true, true, true);
        this->actionButtons[0]->Enable(0);
        this->actionButtons[3]->Enable(1);
        this->Invalidate();
        break;

      case PASSWORD_INPUT_CHANGE_CURRENT:
        if (std::strlen(this->currentPassword) == static_cast<std::size_t>(this->passwordLength)) {
          this->SetInputStage(PASSWORD_INPUT_NEW, this->newPasswordY, 0, 0, false, true, true);
          this->FillRegion(415, 128, 98, 14, 0xFFFFFF);
          break;
        }
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        this->SetInputStage(PASSWORD_INPUT_CHANGE_CURRENT, this->currentPasswordY, 0, 0, true, true, true);
        this->Invalidate();
        break;

      case PASSWORD_INPUT_NEW:
        if (std::strlen(this->newPassword) == static_cast<std::size_t>(this->passwordLength)) {
          this->SetInputStage(PASSWORD_INPUT_CONFIRM, this->confirmPasswordY, 0, 0, false, false, true);
          this->FillRegion(415, 167, 98, 14, 0xFFFFFF);
          this->actionButtons[0]->Enable(1);
          this->actionButtons[3]->Enable(0);
          break;
        }
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        this->SetInputStage(PASSWORD_INPUT_NEW, this->newPasswordY, 0, 0, false, true, true);
        this->FillRegion(415, 128, 98, 14, 0xFFFFFF);
        this->Invalidate();
        break;

      case PASSWORD_INPUT_CONFIRM:
        if (std::strlen(this->confirmPassword) == static_cast<std::size_t>(this->passwordLength)) {
          if (std::strcmp(this->newPassword, this->confirmPassword) == 0) {
            std::atoi(this->currentPassword);
            std::atoi(this->confirmPassword);
            SecondPasswordChangePacket packet;
            packet.header.packetType = ID_CH_EDIT_SECOND_PASSWD;
            packet.header.accountId = g_session.m_passwordWndAccountId;
            std::memcpy(packet.password, this->currentPassword, sizeof(packet.password));
            std::memcpy(packet.newPassword, this->confirmPassword, sizeof(packet.newPassword));
            GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.header.packetType), &packet);
            this->DisableButtons();
          } else {
            g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_MISMATCH), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
            this->SetInputStage(PASSWORD_INPUT_NEW, this->newPasswordY, 0, 0, false, true, true);
            this->FillRegion(415, 128, 98, 14, 0xFFFFFF);
            this->FillRegion(414, 166, 100, 16, 0xFAE6C8);
            this->actionButtons[0]->Enable(0);
            this->actionButtons[3]->Enable(1);
          }
          break;
        }
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        this->SetInputStage(PASSWORD_INPUT_CONFIRM, this->confirmPasswordY, 0, 0, false, false, true);
        this->FillRegion(415, 167, 98, 14, 0xFFFFFF);
        this->Invalidate();
        break;
      }
      break;

    case ID_CHANGE_STORE_PASSWORD:
      g_session.m_storePasswordMode = STORE_PASSWORD_MODE_CHANGE;
      this->isChangingPassword = 1;
      this->SetInputStage(PASSWORD_INPUT_CHANGE_CURRENT, this->currentPasswordY, 0, 0, true, true, true);
      this->actionButtons[0]->Enable(0);
      this->actionButtons[3]->Enable(1);
      {
        UIButton* button = this->actionButtons[1];
        button->SetDisabled(1);
        button->Invalidate();
      }
      {
        UIButton* button = this->actionButtons[2];
        button->SetDisabled(1);
        button->Invalidate();
      }
      this->Invalidate();
      break;

    case ID_STORE_PASSWORD_NUM1:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(1), 0).c_str());
        break;
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(1), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(1), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(1), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_RETURN:
      this->SendMsg(this, UM_COMMAND, ID_OK, 0, 0, 0);
      break;

    case ID_STORE_PASSWORD_NUM0:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(0), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(0), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(0), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_PASSWORD_NUM2:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(2), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(2), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(2), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_PASSWORD_NUM3:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(3), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(3), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(3), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_PASSWORD_NUM4:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(4), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(4), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(4), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_PASSWORD_NUM5:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(5), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(5), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(5), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_PASSWORD_NUM6:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(6), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(6), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(6), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_PASSWORD_NUM7:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(7), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(7), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(7), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_PASSWORD_NUM8:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(8), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(8), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(8), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_PASSWORD_NUM9:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(9), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(9), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(9), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;

    case ID_STORE_PASSWORD_NUM_RESET:
      if (this->passwordStage == PASSWORD_INPUT_CURRENT) {
        this->SetInputStage(PASSWORD_INPUT_CURRENT, this->currentPasswordY, 0, 0, true, true, true);
        this->actionButtons[0]->Enable(1);
        this->actionButtons[3]->Enable(0);
      } else if (g_session.m_passwordInputAlternate) {
        this->SetInputStage(PASSWORD_INPUT_NEW, this->newPasswordY, 0, 0, true, true, true);
        this->actionButtons[0]->Enable(1);
        this->actionButtons[3]->Enable(0);
      } else {
        this->SetInputStage(PASSWORD_INPUT_CHANGE_CURRENT, this->currentPasswordY, 0, 0, true, true, true);
        this->actionButtons[0]->Enable(0);
        this->actionButtons[3]->Enable(1);
      }
      this->ShuffleKeypad();
      break;

    }
  }

  return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
}

// OFFSET: 0x00901D40
// FUNCTION: fn_12376
int UISecondPasswordEditWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (message == UM_COMMAND) {
    switch (a) {
    case ID_SECOND_PASSWORD_NOT_USED:
      if (std::strlen(this->currentPassword) == static_cast<std::size_t>(this->passwordLength)) {
        std::atoi(this->currentPassword);
        SecondPasswordPacket packet;
        packet.header.packetType = ID_CH_NOT_AVAILABLE_SECOND_PASSWD;
        packet.header.accountId = g_session.m_passwordWndAccountId;
        std::memcpy(packet.password, this->currentPassword, sizeof(packet.password));
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.header.packetType), &packet);
        this->DisableButtons();
        break;
      }
      g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      this->SetInputStage(PASSWORD_INPUT_CURRENT, this->currentPasswordY, 0, 0, true, true, true);
      break;
    case ID_CANCEL:
      if (g_windowMgr.Confirm(LookupMessage(MSI_DO_YOU_REALLY_WANT_TO_QUIT), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0) == ID_YES) {
        g_modeMgr.currentMode->SendMsg(MM_QUIT, 0, 0, 0, 0);
        g_windowMgr.Schedule(this);
      }
      break;

    case ID_OK:
    case ID_NEXT:
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
        if (std::strlen(this->currentPassword) == static_cast<std::size_t>(this->passwordLength)) {
          std::atoi(this->currentPassword);
          SecondPasswordPacket packet;
          packet.header.packetType = ID_CH_DELETE_SECOND_PASSWD;
          packet.header.accountId = g_session.m_passwordWndAccountId;
          std::memcpy(packet.password, this->currentPassword, sizeof(packet.password));
          GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.header.packetType), &packet);
          this->DisableButtons();
          break;
        }
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        this->SetInputStage(PASSWORD_INPUT_CURRENT, this->currentPasswordY, 0, 0, true, true, true);
        this->actionButtons[0]->Enable(0);
        this->actionButtons[3]->Enable(1);
        break;

      case PASSWORD_INPUT_CHANGE_CURRENT:
        this->SetInputStage(PASSWORD_INPUT_NEW, this->newPasswordY, 0, 0, false, true, true);
        this->FillRegion(415, 128, 98, 14, 0xFFFFFF);
        break;

      case PASSWORD_INPUT_NEW:
        if (std::strlen(this->newPassword) == static_cast<std::size_t>(this->passwordLength)) {
          this->SetInputStage(PASSWORD_INPUT_CONFIRM, this->confirmPasswordY, 0, 0, false, false, true);
          this->FillRegion(415, 167, 98, 14, 0xFFFFFF);
          this->actionButtons[0]->Enable(1);
          this->actionButtons[3]->Enable(0);
          break;
        }
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        this->SetInputStage(PASSWORD_INPUT_NEW, this->newPasswordY, 0, 0, false, true, true);
        this->FillRegion(415, 128, 98, 14, 0xFFFFFF);
        break;

      case PASSWORD_INPUT_CONFIRM:
        if (std::strlen(this->confirmPassword) == static_cast<std::size_t>(this->passwordLength)) {
          if (std::strcmp(this->newPassword, this->confirmPassword) == 0) {
            std::atoi(this->currentPassword);
            std::atoi(this->confirmPassword);
            SecondPasswordPacket packet;
            packet.header.packetType = ID_CH_MAKE_SECOND_PASSWD;
            packet.header.accountId = g_session.m_passwordWndAccountId;
            std::memcpy(packet.password, this->confirmPassword, sizeof(packet.password));
            GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.header.packetType), &packet);
            this->DisableButtons();
          } else {
            g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_MISMATCH), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
            this->SetInputStage(PASSWORD_INPUT_NEW, this->newPasswordY, 0, 0, false, true, true);
            this->FillRegion(415, 128, 98, 14, 0xFFFFFF);
            this->FillRegion(414, 166, 100, 16, 0xFAE6C8);
            this->actionButtons[0]->Enable(0);
            this->actionButtons[3]->Enable(1);
          }
        } else {
          g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
          this->SetInputStage(PASSWORD_INPUT_CONFIRM, this->confirmPasswordY, 0, 0, false, false, true);
          this->FillRegion(415, 167, 98, 14, 0xFFFFFF);
        }
        break;
      }
      break;

    case ID_CHANGE_STORE_PASSWORD:
      g_session.m_storePasswordMode = STORE_PASSWORD_MODE_CHANGE;
      this->isChangingPassword = 1;
      this->SetInputStage(PASSWORD_INPUT_CHANGE_CURRENT, this->currentPasswordY, 0, 0, true, true, true);
      this->actionButtons[0]->Enable(0);
      this->actionButtons[3]->Enable(1);
      {
        UIButton* button = this->actionButtons[1];
        button->SetDisabled(1);
        button->Invalidate();
      }
      {
        UIButton* button = this->actionButtons[2];
        button->SetDisabled(1);
        button->Invalidate();
      }
      this->Invalidate();
      break;

    case ID_STORE_PASSWORD_NUM1:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(1), 0).c_str());
        break;
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(1), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(1), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(1), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_RETURN:
      this->SendMsg(this, UM_COMMAND, ID_OK, 0, 0, 0);
      break;

    case ID_STORE_PASSWORD_NUM0:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(0), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(0), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(0), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_PASSWORD_NUM2:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(2), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(2), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(2), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_PASSWORD_NUM3:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(3), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(3), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(3), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_PASSWORD_NUM4:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(4), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(4), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(4), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_PASSWORD_NUM5:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(5), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(5), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(5), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_PASSWORD_NUM6:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(6), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(6), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(6), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_PASSWORD_NUM7:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(7), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(7), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(7), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_PASSWORD_NUM8:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(8), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(8), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(8), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;
    case ID_STORE_PASSWORD_NUM9:
      if (++this->inputDigitCount > this->passwordLength) {
        g_windowMgr.Confirm(LookupMessage(MSI_STORE_PASSWORD_4_6), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
        break;
      }
      switch (this->passwordStage) {
      case PASSWORD_INPUT_CURRENT:
      case PASSWORD_INPUT_CHANGE_CURRENT:
        std::strcat(this->currentPassword, IntToString(this->FindKeypadDigit(9), 0).c_str());
        break;
      case PASSWORD_INPUT_NEW:
        std::strcat(this->newPassword, IntToString(this->FindKeypadDigit(9), 0).c_str());
        break;
      case PASSWORD_INPUT_CONFIRM:
        std::strcat(this->confirmPassword, IntToString(this->FindKeypadDigit(9), 0).c_str());
        break;
      }
      this->DrawTextAt(this->maskTextX + 416, this->activeInputY, "*", 0, 0, 12, 0, 0, 0);
      this->maskTextX += 5;
      break;

    case ID_STORE_PASSWORD_NUM_RESET:
      if (this->passwordStage == PASSWORD_INPUT_CURRENT) {
        this->SetInputStage(PASSWORD_INPUT_CURRENT, this->currentPasswordY, 0, 0, true, true, true);
        this->actionButtons[0]->Enable(1);
        this->actionButtons[3]->Enable(0);
      } else if (g_session.m_passwordInputAlternate) {
        this->SetInputStage(PASSWORD_INPUT_NEW, this->newPasswordY, 0, 0, true, true, true);
        this->actionButtons[0]->Enable(1);
        this->actionButtons[3]->Enable(0);
      } else {
        this->SetInputStage(PASSWORD_INPUT_CHANGE_CURRENT, this->currentPasswordY, 0, 0, true, true, true);
        this->actionButtons[0]->Enable(0);
        this->actionButtons[3]->Enable(1);
      }
      this->ShuffleKeypad();
      break;

    }
  }

  return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
}

// OFFSET: 0x009099E0
// FUNCTION: fn_12395
void UIEquipWnd::RefreshLook()
{
  if (m_viewOther == 0) {
    displayJob = g_session.GetDisplayJob();
    displaySex = g_session.GetCurrentSex();
    displayHead = g_session.m_head;
    bodyStyle = g_session.m_bodyStyle;
    headPalette = g_session.m_headPalette;
    CGameMode* mode = g_modeMgr.GetGameMode();
    if (mode->scene && mode->scene->player)
      costumeJob = mode->scene->player->GetBodyCostume();
  } else {
    displayJob = g_session.m_equipViewLook[0];
    displaySex = g_session.m_equipViewLook[1];
    displayHead = g_session.m_equipViewLook[2];
    bodyStyle = g_session.m_equipViewLook[6];
    headPalette = g_session.m_equipViewLook[7];
    costumeJob = g_session.m_equipViewLook[9];
  }
  lowerHeadgear = 0;
  upperHeadgear = 0;
  middleHeadgear = 0;
  robeId = 0;
  ITEM_INFO upper = GetSlotItem(8);
  if (upper.itemIndex > 0)
    upperHeadgear = upper.sprite;
  ITEM_INFO middle = GetSlotItem(9);
  if (middle.itemIndex > 0 && upper.itemIndex != middle.itemIndex)
    middleHeadgear = middle.sprite;
  ITEM_INFO lower = GetSlotItem(0);
  if (lower.itemIndex > 0 && upper.itemIndex != lower.itemIndex && middle.itemIndex != lower.itemIndex)
    lowerHeadgear = lower.sprite;
  ITEM_INFO robe(0);
  robe = GetSlotItem(2);
  if (robe.itemIndex > 0)
    robeId = robe.sprite;
}

// OFFSET: 0x008D7CC0
// FUNCTION: fn_12124
char* UIBookWnd::StripColorCodes(const char* text) {
  const unsigned length = static_cast<unsigned>(std::strlen(text));
  const char* const end = text + length;
  const char* const marker = text + TextContext::Marker(text, static_cast<unsigned>(end - text));
  std::uint32_t color = 0;
  char* segmentBuffer = new char[length + 1];
  char* result = new char[length + 1];
  *result = '\0';
  while (text < end) {
    const char* const start = ParseColorCode(text, color);
    text = SegmentEnd(start, end);
    std::string segment(start, text);
    if (marker != nullptr && *marker != '\0') {
      segment.insert(segment.begin(), marker, marker + 3);
    }
    if (text != start) {
      std::strcpy(segmentBuffer, segment.c_str());
      segmentBuffer[segment.size()] = '\0';
      std::strcat(result, segmentBuffer);
    }
  }
  return result;
}

// OFFSET: 0x008F4AC0
// FUNCTION: fn_12293
void UIBookWnd::OnProcess() {
  if (!this->m_autoRead || this->m_autoTick == 0 || timeGetTime() <= this->m_autoTick + 4000) {
    return;
  }
  int line = this->m_autoLine;
  if (line < this->m_lineCount) {
    const std::string& text = this->m_lines[line];
    if ((std::strlen(text.c_str()) == 0 || std::strcmp(text.c_str(), " ") == 0) && line < this->m_lineCount - 1) {
      this->m_autoLine = line + 1;
    }
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(
      UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(this->StripColorCodes(this->m_lines[this->m_autoLine].c_str())), 0xE1E4FF, 0, 0, 0
    );
    UITransBalloonText* balloon = this->m_balloon;
    if (balloon == nullptr) {
      balloon = new UITransBalloonText();
      this->m_balloon = balloon;
      balloon->SetSize(8, 8);
      g_windowMgr.AddRenderedFront(this->m_balloon);
      balloon = this->m_balloon;
    }
    const char* stripped = this->StripColorCodes(this->m_lines[this->m_autoLine].c_str());
    balloon->SetText(stripped, 100);
    this->m_balloon->Move((g_renderer->viewport.width - 640) / 2 - this->m_balloon->geometry.width / 2 + 320, 81);
    UITransBalloonText* shown = this->m_balloon;
    shown->m_textColor = 0xE1E4FF;
    shown->m_outlineColor = 0;
    ++this->m_autoLine;
    this->m_autoTick = timeGetTime();
  } else {
    this->m_autoTick = 0;
    if (this->m_balloon != nullptr) {
      g_windowMgr.Schedule(this->m_balloon);
      this->m_balloon = nullptr;
    }
    g_windowMgr.CloseWindow(WID_BOOKWND);
  }
}

// OFFSET: 0x008F2DF0
// FUNCTION: fn_12262
void UITipboxWnd::PaintAnimations() {
  std::string path("");
  for (unsigned int i = 0; i < this->m_animations.size(); ++i) {
    path = "유저인터페이스\\tipbox\\ico_effect" + IntToString(this->m_animations[i].kind, 0) + ".bmp";
    if (this->m_animations[i].visible == true) {
      auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve(path.c_str())));
      this->DrawBitmap(
        static_cast<int>(this->m_animations[i].x), static_cast<int>(this->m_animations[i].y), bitmap, true
      );
    }
  }

  for (unsigned int i = 0; i < this->m_dots.size(); ++i) {
    if (this->m_dots[i].visible == true) {
      auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\tipbox\\ico_effect6.bmp")));
      this->DrawBitmap(static_cast<int>(this->m_dots[i].x), static_cast<int>(this->m_dots[i].y), bitmap, true);
    }
  }
}

// OFFSET: 0x008DA690
// FUNCTION: fn_12148
int UIFrameWnd::BuildItemName(
  const ITEM_INFO* item, int* creatorColor, std::vector<const char*>* breaks, char** cursor, int* remaining, char** creator,
  char splitCreator, char withSlots
) {
  if (breaks->capacity() < 5) {
    breaks->reserve(5);
  }

  int& capacity = *remaining;

  if (item->identified) {
    const int* cards = item->cards;
    if (item->itemType == TYPE_ARMOR && item->IsApprenticeItem() == true && cards[3] == 1) {
      *cursor += item->Apprentice(*cursor, capacity, 1);
      breaks->push_back(*cursor);
    }

    if (cards[0] == 254 && cards[1] == 0) {
      if (item->refiningLevel > 0) {
        *cursor += item->Refine(*cursor, capacity, 1);
        breaks->push_back(*cursor);
      }
      if (0 < item->grade) {
        *cursor += item->Grade(*cursor, capacity, 1);
        breaks->push_back(*cursor);
      }

      if (g_serviceType != ServiceBrazil && g_serviceType != ServiceRussia) {
        const int bytes = item->Creator(*cursor, capacity, 1);
        if (bytes) {
          *creator = *cursor;
          *cursor += bytes;
          *creatorColor = 0xE04040;
        } else {
          g_windowMgr.RegisterWindow(this);
          const int error = strncpy_s(*cursor, *remaining, LookupMessage(MSI_NAMELESS_USER), _TRUNCATE);
          if (error == 0 || error == STRUNCATE) {
            const std::size_t bytes = strnlen_s(*cursor, *remaining);
            *cursor += bytes;
            *remaining -= bytes;
          }
          *creatorColor = 0x4040E0;
        }
        breaks->push_back(*cursor);
        *cursor += item->Element(*cursor, capacity, 1);
        breaks->push_back(*cursor);
        *cursor += item->GetIdDisplayName(*cursor, capacity, 1);
        breaks->push_back(*cursor);
      } else {
        *cursor += item->GetIdDisplayName(*cursor, capacity, 1);
        breaks->push_back(*cursor);
        *cursor += item->Element(*cursor, capacity, 1);
        breaks->push_back(*cursor);
        const int bytes = item->Creator(*cursor, capacity, 1);
        if (bytes) {
          *creator = *cursor;
          *cursor += bytes;
          *creatorColor = 0xE04040;
        } else {
          g_windowMgr.RegisterWindow(this);
          const int error = strncpy_s(*cursor, *remaining, LookupMessage(MSI_NAMELESS_USER), _TRUNCATE);
          if (error == 0 || error == STRUNCATE) {
            const std::size_t bytes = strnlen_s(*cursor, *remaining);
            *cursor += bytes;
            *remaining -= bytes;
          }
          *creatorColor = 0x4040E0;
        }
        breaks->push_back(*cursor);
      }
    } else if (item->IsEquipment()) {
      if (item->refiningLevel > 0) {
        *cursor += item->Refine(*cursor, capacity, 1);
        breaks->push_back(*cursor);
      }
      if (0 < item->grade) {
        *cursor += item->Grade(*cursor, capacity, 1);
        breaks->push_back(*cursor);
      }

      if (item->HasCards()) {
        *cursor += item->Prefixes(*cursor, capacity, 1);
        breaks->push_back(*cursor);
        *cursor += item->GetIdDisplayName(*cursor, capacity, 1);
        breaks->push_back(*cursor);
        *cursor += item->Suffixes(*cursor, capacity, 1);
        breaks->push_back(*cursor);
        if (withSlots == 1) {
          *cursor += item->Slots(*cursor, capacity, 1);
          breaks->push_back(*cursor);
        }
      } else if (item->HasSpecialCard()) {
        if (g_serviceType == ServiceBrazil) {
          *cursor += item->GetIdDisplayName(*cursor, capacity, 1);
          breaks->push_back(*cursor);
          *cursor += item->Element(*cursor, capacity, 1);
          breaks->push_back(*cursor);
          *cursor += item->Star(*cursor, capacity, 1);
          breaks->push_back(*cursor);
          *creator = *cursor;
          const int bytes = item->Creator(*cursor, capacity, 1);
          if (bytes) {
            *creator = *cursor;
            *cursor += bytes;
            *creatorColor = 0xE04040;
          } else {
            g_windowMgr.RegisterWindow(this);
            const int error = strncpy_s(*cursor, *remaining, LookupMessage(MSI_NAMELESS_USER), _TRUNCATE);
            if (error == 0 || error == STRUNCATE) {
              const std::size_t bytes = strnlen_s(*cursor, *remaining);
              *cursor += bytes;
              *remaining -= bytes;
            }
            *creatorColor = 0x4040E0;
          }
          breaks->push_back(*cursor);
          if (splitCreator) {
            breaks->push_back(*cursor);
          }
        } else if (g_serviceType == ServiceRussia) {
          *cursor += item->Star(*cursor, capacity, 1);
          breaks->push_back(*cursor);
          *cursor += item->GetIdDisplayName(*cursor, capacity, 1);
          breaks->push_back(*cursor);
          *cursor += item->Element(*cursor, capacity, 1);
          breaks->push_back(*cursor);
          *creator = *cursor;
          const int bytes = item->Creator(*cursor, capacity, 1);
          if (bytes) {
            *creator = *cursor;
            *cursor += bytes;
            *creatorColor = 0xE04040;
          } else {
            g_windowMgr.RegisterWindow(this);
            const int error = strncpy_s(*cursor, *remaining, LookupMessage(MSI_NAMELESS_USER), _TRUNCATE);
            if (error == 0 || error == STRUNCATE) {
              const std::size_t bytes = strnlen_s(*cursor, *remaining);
              *cursor += bytes;
              *remaining -= bytes;
            }
            *creatorColor = 0x4040E0;
          }
          breaks->push_back(*cursor);
          if (splitCreator) {
            breaks->push_back(*cursor);
          }
        } else {
          *cursor += item->Star(*cursor, capacity, 1);
          breaks->push_back(*cursor);
          *creator = *cursor;
          const int bytes = item->Creator(*cursor, capacity, 1);
          if (bytes) {
            *creator = *cursor;
            *cursor += bytes;
            *creatorColor = 0xE04040;
          } else {
            g_windowMgr.RegisterWindow(this);
            const int error = strncpy_s(*cursor, *remaining, LookupMessage(MSI_NAMELESS_USER), _TRUNCATE);
            if (error == 0 || error == STRUNCATE) {
              const std::size_t bytes = strnlen_s(*cursor, *remaining);
              *cursor += bytes;
              *remaining -= bytes;
            }
          }
          breaks->push_back(*cursor);
          if (splitCreator) {
            breaks->push_back(*cursor);
          }
          *cursor += item->Element(*cursor, capacity, 1);
          breaks->push_back(*cursor);
          *cursor += item->GetIdDisplayName(*cursor, capacity, 1);
          breaks->push_back(*cursor);
        }
      } else {
        *cursor += item->GetIdDisplayName(*cursor, capacity, 1);
        breaks->push_back(*cursor);
        if (withSlots == 1) {
          *cursor += item->Slots(*cursor, capacity, 1);
          breaks->push_back(*cursor);
        }
      }
    } else {
      *cursor += item->GetIdDisplayName(*cursor, capacity, 1);
      breaks->push_back(*cursor);
      if (withSlots == 1) {
        *cursor += item->Slots(*cursor, capacity, 1);
        breaks->push_back(*cursor);
      }
    }
  } else {
    *cursor += item->UnidentifiedName(*cursor, capacity, 1);
    breaks->push_back(*cursor);
  }
  return 1;
}

// OFFSET: 0x008D9420
// FUNCTION: fn_12133
bool UIItemCollectionWnd::WrapText(std::string text, int width, std::list<std::string>& lines) {
  if (width >= this->TextWidth(text.c_str(), 0, 0, 12, 0, 0)) {
    lines.push_back(text);
    return false;
  }

  auto start = text.begin();
  auto cursor = start;
  for (; cursor != text.end(); ++cursor) {
    if (*cursor == '\n') {
      lines.push_back(std::string(start, cursor));
      start = cursor + 1;
    } else if (cursor[0] < 0 && cursor[1] < 0) {
      if (width < this->TextWidth(std::string(start, cursor + 2).c_str(), 0, 0, 12, 0, 0)) {
        lines.push_back(std::string(start, cursor));
        start = cursor;
      }
      ++cursor;
    } else {
      if (width < this->TextWidth(std::string(start, cursor + 1).c_str(), 0, 0, 12, 0, 0)) {
        lines.push_back(std::string(start, cursor));
        start = cursor;
      }
    }
  }

  const std::string rest(start, text.end());
  if (!rest.empty()) {
    lines.push_back(rest);
  }
  return true;
}

// OFFSET: 0x008F8ED0
// FUNCTION: fn_12334
int UIChooseWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (g_windowMgr.rodexComposeWnd != nullptr) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RODEX_CHOOSEWND_FAILED)), 0x64FFFF, 0, 0, 0);
    return 0;
  }

  switch (message) {
  case UM_DOWNPUSH:
    this->m_list->SendMsg(nullptr, UM_DOWNPUSH, 0, 0, 0, 0);
    return 0;
  case UM_SETINFO: {
    this->m_placement = reinterpret_cast<ChooseWndInfo*>(a);
    if (!this->m_placement->IsValid()) {
      this->m_placement->Reset();
    }
    this->Move(this->m_placement->x, this->m_placement->y);
    return 0;
  }
  case UM_UPPUSH:
    this->m_list->SendMsg(nullptr, UM_UPPUSH, 0, 0, 0, 0);
    return 0;
  case UM_COMMAND: {
    this->RecordResponse(static_cast<int>(a), b, c, d);
    switch (a) {
    case ID_OK: {
      const std::uint32_t tick = GetTickCount();
      if (tick - g_session.m_itemSendTick >= 300) {
        g_session.m_itemSendTick = tick;
        if (this->m_items.empty()) {
          this->SendMsg(nullptr, UM_COMMAND, ID_CANCEL, 0, 0, 0);
          return 0;
        }
        if (this->m_list->selected != -1) {
          g_modeMgr.GetGameMode()->SendMsg(MM_CHOOSE_MENU, this->m_items[this->m_list->selected] + 1, this->m_npcAid, 0, 0);
          g_windowMgr.CloseWindow(WID_CHOOSEWND);
        }
      }
      break;
    }
    case ID_CANCEL:
      g_modeMgr.GetGameMode()->SendMsg(MM_RELEASE_QUEST, 0, 0, 0, 0);
      break;
    }
    return 0;
  }
  case UM_SETCHOOSE:
    if (a != 0) {
      const char* value = reinterpret_cast<const char*>(a);
      if (std::strstr(value, LookupMessage(MSI_REF_UNEQUIP)) == nullptr) {
        std::string text(value);
        int length = 0;
        int itemId = 0;
        if (ParseItemIdTag(value, value + std::strlen(value), length, itemId) == 1 && itemId > 0) {
          text = FindItemDescription(itemId).identifiedName;
        }
        this->m_list->AddLine(text.c_str());
        ++this->m_lastItemIndex;
        this->m_items.push_back(this->m_lastItemIndex);
        const int previousWidth = this->m_list->geometry.width;
        if (previousWidth < this->m_list->contentWidth + 15) {
          this->m_list->Resize(this->m_list->contentWidth + 15, this->m_list->geometry.height);
          const WindowGeometry& frame = this->geometry;
          this->Resize(frame.width + this->m_list->geometry.width - previousWidth, frame.height);
          this->m_okButton->Move(frame.width - 92, frame.height - 24);
          this->m_cancelButton->Move(frame.width - 46, frame.height - 24);
        }
      }
    }
    return 0;
  case UM_SETNAID:
    this->m_npcAid = static_cast<int>(a);
    return 0;
  case UM_REPLAY_FRAMED_DATA: {
    const unsigned char* records = reinterpret_cast<const unsigned char*>(a);
    ReplayTaggedRecordHeader header;
    std::memcpy(&header, records, sizeof(header));
    unsigned int position = sizeof(header);
    if (REPLAY_CHUNK_CHOOSE_BEGIN == header.id) {
      bool done = false;
      while (!done && static_cast<unsigned int>(b) > position) {
        std::memcpy(&header, records + position, sizeof(header));
        position += sizeof(header);
        switch (header.id) {
        case REPLAY_CHUNK_CHOOSE_END:
          done = true;
          break;
        case REPLAY_CHUNK_CHOOSE_LINE: {
          char text[260] = {};
          std::memcpy(text, records + position, header.bytes);
          position += header.bytes;
          this->SendMsg(nullptr, UM_SETCHOOSE, reinterpret_cast<std::intptr_t>(text), 0, 0, 0);
          break;
        }
        default:
          position += header.bytes;
          break;
        }
      }
      if (g_windowMgr.sayDialogWnd != nullptr) {
        g_windowMgr.sayDialogWnd->SendMsg(nullptr, UM_DISABLENEXTBUTTON, 0, 0, 0, 0);
      }
    }
    return 0;
  }
  case UM_CANCEL_NPC_CHOICE:
    if (CGameMode* mode = g_modeMgr.GetGameMode()) {
      mode->SendMsg(MM_CHOOSE_MENU, -1, this->m_npcAid, 0, 0);
    }
    return 0;
  default:
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }
}

// OFFSET: 0x008F8640
// FUNCTION: fn_12331
int UIChoose3Wnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  const char* text = reinterpret_cast<const char*>(a);
  if (message == UM_SETCHOOSE && text != nullptr) {
    int length;
    int itemId;
    const std::string_view value(text);
    if (!value.empty() && value != LookupMessage(MSI_REF_UNEQUIP)) {
      length = 0;
      itemId = 0;
      const char* line = text;
      if (ParseItemIdTag(text, text + value.size(), length, itemId) == 1 && itemId > 0) {
        line = FindItemDescription(itemId).identifiedName;
      }
      this->m_list->AddLine(line);
      ++this->m_lastItemIndex;
      this->m_items.push_back(this->m_lastItemIndex);
      UIListBox* list = this->m_list;
      const int scrollBarWidth = list->verticalBar ? list->verticalBar->geometry.width : 0;
      const int listWidth = list->geometry.width;
      const int overflowWidth = list->contentWidth + list->textInset * 2 - listWidth + scrollBarWidth;
      const int growWidth = std::max(0, overflowWidth);
      int growHeight;
      if (this->m_minimumLines < static_cast<int>(list->lines.size()) && list->LineCount() <= this->m_maximumLines) {
        growHeight = list->lineHeight;
      } else {
        growHeight = 0;
      }
      if (growWidth > 0 || growHeight > 0) {
        const int okX = this->geometry.width - this->m_okButton->geometry.x;
        const int okY = this->geometry.height - this->m_okButton->geometry.y;
        const int cancelX = this->geometry.width - this->m_cancelButton->geometry.x;
        const int cancelY = this->geometry.height - this->m_cancelButton->geometry.y;
        list->Resize(listWidth + growWidth, list->geometry.height + growHeight);
        this->Resize(this->geometry.width + growWidth, this->geometry.height + growHeight);
        this->m_okButton->Move(this->geometry.width - okX, this->geometry.height - okY);
        this->m_cancelButton->Move(this->geometry.width - cancelX, this->geometry.height - cancelY);
      }
      return 0;
    }
  }
  return this->UIChooseWnd::SendMsg(sender, message, a, b, c, d);
}

// OFFSET: 0x008D3720
// FUNCTION: fn_12103
void UITipboxWnd::Search(std::string& keyword) {
  const std::vector<int>& results = g_itemTagOwner->Search(keyword);
  this->searchResults->Clear();
  for (std::vector<int>::const_iterator it = results.begin(); it != results.end(); ++it) {
    std::string title = g_itemTagOwner->GetTip(*it).title;
    const std::size_t separator = title.find("#");
    if (separator != std::string::npos) {
      title = title.substr(0, separator);
    }
    if (title.size() != 0) {
      this->searchResults->AddLine(title.c_str(), *it);
    }
  }
  this->searchResults->Invalidate();
}

// INLINED
static unsigned char IsCurrentTipSearchable() {
  return g_itemTagOwner->m_currentEntry.searchable;
}

// OFFSET: 0x008D9FE0
// FUNCTION: fn_12140
void UITipboxWnd::RefreshTip() {
  this->UpdatePageText();
  this->BuildAnimations();
  this->searchResults->Show(WINDOW_HIDDEN);

  std::string title = g_itemTagOwner->m_currentEntry.title;
  this->TrimAt(title, "#");
  this->tagButton->Enable(IsCurrentTipSearchable());

  std::vector<std::string> lines;
  WrapPlainText(title.c_str(), lines, 30);

  constexpr int titleTextCount = sizeof(this->m_titleTexts) / sizeof(this->m_titleTexts[0]);
  for (int index = 0; index < titleTextCount; ++index) {
    this->m_titleTexts[index]->SetText("", 0);
    this->m_titleTexts[index]->Show(WINDOW_HIDDEN);
  }

  const unsigned count = static_cast<unsigned>(lines.size());
  if (count != 0) {
    const int shown = (count > 1 ? 1 : 0) + 1;
    for (int index = 0; index < shown; ++index) {
      this->m_titleTexts[index]->SetText(lines[index].c_str(), 0);
      this->m_titleTexts[index]->Show(WINDOW_VISIBLE);
    }

    if (count <= 1) {
      this->tipViewer->Move(250, 70);
      this->tipViewer->Resize(226, 245);
    } else {
      this->tipViewer->Move(250, 90);
      this->tipViewer->Resize(226, 225);
    }
    this->refreshPending = true;
  }
}

// OFFSET: 0x0090A240
// FUNCTION: fn_45715
inline void UITipboxWnd::SetPageButtonEnabled(PageButton pageButton, int enabled) {
  switch (pageButton) {
  case PageButton::Previous: {
    if (enabled == 1) {
      UIButton* button = this->previousButton;
      button->SetDisabled(0);
      button->Invalidate();
      this->previousButton->Invalidate();
    } else {
      UIButton* button = this->previousButton;
      button->SetDisabled(1);
      button->Invalidate();
      this->previousButton->Invalidate();
    }
    break;
  }
  case PageButton::Next: {
    if (enabled == 1) {
      UIButton* button = this->nextButton;
      button->SetDisabled(0);
      button->Invalidate();
      this->nextButton->Invalidate();
    } else {
      UIButton* button = this->nextButton;
      button->SetDisabled(1);
      button->Invalidate();
      this->nextButton->Invalidate();
    }
    break;
  }
  }
}

// OFFSET: 0x0090B3E0
// FUNCTION: fn_45760
inline void UITipboxWnd::SaveStartupPreference() const {
  WriteShowTipsAtStartup(this->showAtStartup);
}

// OFFSET: 0x00907050
// FUNCTION: fn_12386
int UITipboxWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  if (message != UM_COMMAND) {
    return UIFrameWnd::SendMsg(sender, message, a, b, c, d);
  }

  switch (a) {
  case ID_CHECK: {
    this->showAtStartup = static_cast<int>(b);
    g_window315Enabled = static_cast<int>(b);
    this->SaveStartupPreference();
    break;
  }
  case ID_NEXT: {
    const int page = g_itemTagOwner->paragraphIndex < 0 ? 0 : g_itemTagOwner->paragraphIndex;
    g_itemTagOwner->paragraphIndex = page + 1;
    if (g_itemTagOwner->IsLastTip() == true) {
      this->SetPageButtonEnabled(PageButton::Next, 0);
    }
    this->SetPageButtonEnabled(PageButton::Previous, 1);
    this->RefreshTip();
    return 0;
  }
  case ID_OK: {
    this->previousButton->Enable(1);
    this->nextButton->Enable(1);
    CTipBoxMgr* tips = g_itemTagOwner;
    tips->SelectTip(this->searchResults->lines.try_emplace(this->searchResults->selected).first->second.id);
    if (g_itemTagOwner->IsLastTip() == true) {
      this->SetPageButtonEnabled(PageButton::Next, 0);
    } else {
      this->SetPageButtonEnabled(PageButton::Next, 1);
    }
    this->SetPageButtonEnabled(PageButton::Previous, 0);
    this->RefreshTip();
    this->BuildAnimations();
    break;
  }
  case ID_CLOSE:
    g_windowMgr.CloseWindow(WID_TIPBOXWND);
    break;
  case ID_PREV: {
    const int page = g_itemTagOwner->paragraphIndex < 0 ? 0 : g_itemTagOwner->paragraphIndex;
    g_itemTagOwner->paragraphIndex = page - 1;
    this->SetPageButtonEnabled(PageButton::Next, 1);
    if (page == 1) {
      this->SetPageButtonEnabled(PageButton::Previous, 0);
    }
    this->RefreshTip();
    break;
  }
  case ID_CATCH_TIP_TAG:
    if (!g_windowMgr.GetHoverWindow()) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_TIPTAG_FOCUS_WARNING)), 0xFF, 0, 0, 0);
    } else {
      const int id = g_itemTagOwner->currentTipId;
      switch (g_windowMgr.GetHoverWindow()->geometry.id) {
      case ID_NPC_TEXT_EDIT:
        g_windowMgr.npcTextEditDialogWnd->InsertSkillTag(id);
        break;
      case ID_RODEX_COMPOSE_EDIT:
        g_windowMgr.rodexComposeWnd->InsertSkillTag(id);
        break;
      case ID_WHISPER_EDIT:
      case ID_CHAT_EDIT:
      case ID_CHATROOM_EDIT:
        static_cast<UIChatEditCtrl*>(g_windowMgr.GetHoverWindow())->InsertItemTag(id);
        break;
      }
    }
    break;
  case ID_FIND: {
    std::string keyword(this->searchEdit->Text());
    if (keyword.size() != 0) {
      this->searchResults->Show(WINDOW_VISIBLE);
      this->searchResults->Clear();
      this->tipViewer->Clear();
      constexpr int titleTextCount = sizeof(this->m_titleTexts) / sizeof(this->m_titleTexts[0]);
      for (int index = 0; index < titleTextCount; ++index) {
        this->m_titleTexts[index]->SetText("", 0);
      }
      this->m_pageText->SetText("", 0);
      this->m_pageTotalText->SetText("", 0);
      this->previousButton->Enable(0);
      this->nextButton->Enable(0);
      this->searchEdit->SetText("");
      this->m_animations.clear();
      this->m_dots.clear();
      this->Search(keyword);
      this->tagButton->Enable(0);
    }
    break;
  }
  case ID_REFRESH_TIP:
    if (g_itemTagOwner->IsLastTip() == true) {
      this->SetPageButtonEnabled(PageButton::Next, 0);
    } else {
      this->SetPageButtonEnabled(PageButton::Next, 1);
    }
    this->SetPageButtonEnabled(PageButton::Previous, 0);
    this->RefreshTip();
    this->BuildAnimations();
    break;
  }
  return 0;
}

// OFFSET: 0x008D7FF0
// FUNCTION: fn_45767
void UIFrameWnd::WrapTextSegments(
  int width, int maxLines, const std::vector<FrameTextSegment>& segments, FrameTextLines& lines
) {
  int lineWidth = 0;
  int lineCount = 1;
  auto line = lines.begin();
  for (const auto& segment : segments) {
    const char* begin = segment.text.c_str();
    const char* lineStart = begin;
    const char* next = begin;
    const char* end = segment.text.c_str() + segment.text.size();
    std::size_t offset = 0;
    int length;
    int measured;
    do {
      next = CharNextExA(static_cast<WORD>(g_textCodePage), next, 0);
      length = static_cast<int>(next - lineStart);
      measured = this->TextWidth(begin, length, 0, 12, 0, 0);
      if (measured + lineWidth > width) {
        FrameTextSegment piece;
        piece.text = segment.text.substr(offset, length);
        piece.color = segment.color;
        line->push_back(piece);
        ++line;
        ++lineCount;
        lineStart = next;
        offset = length;
        lineWidth = 0;
      }
    } while (next < end && lineCount < maxLines + 1);

    lineWidth += measured;
    if (lineCount > maxLines) {
      break;
    }
    if (next >= end) {
      FrameTextSegment piece;
      piece.text = segment.text.substr(offset, length);
      piece.color = segment.color;
      line->push_back(piece);
    }
  }
}

// OFFSET: 0x0090A2E0
// FUNCTION: fn_12415
void UIFrameWnd::DrawItemNameText(
  const void* info, const char* text, const char* highlight, std::uint32_t color, std::uint32_t highlightColor, int width,
  const std::vector<const char*>* breaks
) {
  struct ItemNameTextInfo {
    /* 0000 */ int x;
    /* 0004 */ int y;
    /* 0008 */ int height;
    /* 000C */ int family;
  };
  const ItemNameTextInfo* position = static_cast<const ItemNameTextInfo*>(info);

  const FrameTextKeyView keyView{text, static_cast<std::uint32_t>(width), color};
  const auto cached = this->m_textCache.find(keyView);
  if (cached != this->m_textCache.end()) {
    this->DrawTextLines(position->x, position->y, position->family, position->height, cached->second);
    return;
  }

  std::vector<FrameTextSegment> segments;
  this->SplitHighlightText(text, highlight, static_cast<int>(highlightColor), static_cast<int>(color), *breaks, segments);

  FrameTextLines lines(2);
  this->WrapTextSegments(width, 2, segments, lines);

  if (this->TextWidth(text, std::strlen(text), position->family, position->height, 0, 0) > width * 2) {
    this->FitLastTextLine(width, 2, position->family, position->height, lines);
  }

  this->m_textCache[keyView] = lines;
  this->DrawTextLines(position->x, position->y, position->family, position->height, lines);
}

// OFFSET: 0x00900D90
// FUNCTION: fn_12372
int UIProhibitListWnd::SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) {
  switch (message) {
  case UM_COMMAND: {
    switch (a) {
    case ID_COMMAND_MENU: {
      UIWindow* menu = g_windowMgr.EnsureWindow(WID_COMBOBOXWND);
      std::string feeding;
      std::string performance;
      std::string returnEgg;
      std::string accessoryOff;
      feeding = LookupMessage(MSI_PET_FEEDING);
      performance = LookupMessage(MSI_PET_PERFORMANCE);
      returnEgg = LookupMessage(MSI_PET_RETURN_EGG);
      accessoryOff = LookupMessage(MSI_PET_ACC_OFF);
      menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_APPEND_PROHIBIT)), 0, 0, 0);
      menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ERASE_PROHIBIT)), 0, 0, 0);
      menu->SendMsg(nullptr, UM_ADDITEM, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_REDUCE_PROHIBIT)), 0, 0, 0);
      menu->SendMsg(nullptr, UM_SETCURITEM, 0, 0, 0, 0);
      menu->Resize(130, 48);
      menu->SendMsg(nullptr, UM_SET_CALLER_WID, WID_PROHIBITLISTWND, 0, 0, 0);
      int x = 160;
      int y = 44;
      this->ToScreen(x, y);
      menu->Move(x, y);
      break;
    }
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_PROHIBITLISTWND);
      break;
    }

    break;
  }
  case UM_SETINFO:
    this->m_aid = static_cast<std::uint32_t>(a);

    break;
  case UM_COMBOBOX_SELECTED: {
    CGameMode* mode = g_modeMgr.GetGameMode();
    switch (a) {
    case PROHIBIT_ACTION_DECREASE_MANNER: {
      if (!IsMonsterJob(g_session.m_aid)) {
        return 0;
      }
      UICntWnd* counter = new UICntWnd();
      counter->SetSize(182, 46);
      counter->Move(UIWindowMgr::CenterOnViewportX(200), ScaleByScreenHeight(200));
      g_windowMgr.AddRendered(counter);
      counter->SendMsg(nullptr, UM_SET_TARGET, MM_REQ_GIVE_MANNER_POINT_MINUS, 0, 0, 0);
      counter->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GIVE_MINUS_MANNER_POINT)), 0, 0, 0);
      counter->SendMsg(nullptr, UM_SET_COUNT, 1, 0, 0, 0);
      break;
    }
    case PROHIBIT_ACTION_CLEAR_MANNER:
      if (IsAdminAccount(g_session.m_aid)) {
        mode->SendMsg(MM_REQ_GIVE_MANNER_POINT_PLUS, 30000, 0, 0, 0);
      }
      break;
    case PROHIBIT_ACTION_INCREASE_MANNER: {
      if (!IsAdminAccount(g_session.m_aid)) {
        return 0;
      }
      UICntWnd* counter = new UICntWnd();
      counter->SetSize(182, 46);
      counter->Move(UIWindowMgr::CenterOnViewportX(200), ScaleByScreenHeight(200));
      g_windowMgr.AddRendered(counter);
      counter->SendMsg(nullptr, UM_SET_TARGET, MM_REQ_GIVE_MANNER_POINT_PLUS, 0, 0, 0);
      counter->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_GIVE_PLUS_MANNER_POINT)), 0, 0, 0);
      counter->SendMsg(nullptr, UM_SET_COUNT, 1, 0, 0, 0);
      break;
    }
    }
    break;
  }
  }
  return 0;
}

// OFFSET: 0x008ED760
// FUNCTION: fn_12222
void UIExchangeWnd::Paint() {
  auto* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\titlebar_fix2.bmp")));
  this->DrawBitmap(0, 0, bitmap, false);
  bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve("유저인터페이스\\basic_interface\\exchange_bg2.bmp")));
  this->DrawBitmap(0, 17, bitmap, false);
  this->DrawOutlinedText(123, this->geometry.height - 20, LookupMessage(MSI_SCREENSHOT_FOR_EXCHANGE), 0, 0xFF, 0xFFFFFF, 0, 12, 1, 0);

  char title[128];
  std::sprintf(title, "%s : ", LookupMessage(MSI_EXCHANGE));
  this->DrawTextAt(13, 4, title, 0, 0, 12, 0xFFFFFF, 0, 0);
  this->DrawTextAt(12, 3, title, 0, 0, 12, 0, 0, 0);
  char partner[128];
  if (this->partnerId > 0) {
    if (g_serviceType == ServiceIndonesia) {
      std::sprintf(partner, "%s  Lv%d", this->partnerName.c_str(), this->partnerLevel);
    } else {
      const std::string identifier = g_session.ShortcutFilename(this->partnerId);
      std::sprintf(partner, "%s  Lv%d (%s)", this->partnerName.c_str(), this->partnerLevel, identifier.c_str());
    }
  } else {
    std::sprintf(partner, "%s", this->partnerName.c_str());
  }
  this->DrawTextAt(63, 4, partner, 0, 0, 12, 0xB4B4B4, 0, 0);
  this->DrawTextAt(62, 3, partner, 0, 0, 12, 0, 0, 0);

  const char* buttons[3] = {"ok", "exchange"};
  const std::string prefix = "유저인터페이스\\btn_";
  const int buttonX[3] = {3, 260};
  for (int index = 0; index < 2; ++index) {
    bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(Resolve((prefix + buttons[index] + "_dis.bmp").c_str())));
    this->DrawBitmap(buttonX[index], this->geometry.height - 23, bitmap, false);
  }
  for (int row = 0; row < 10; ++row) {
    this->DrawItemSlotFrame(12, this->m_rowHeight * row + 20);
    this->DrawItemSlotFrame(291, this->m_rowHeight * row + 20);
  }
  if (this->isLocalTrader != 0) {
    unsigned red;
    unsigned green;
    unsigned blue;
    g_skinInfo.PaletteChannels(10, 6, red, green, blue);
    this->FillRegion(4, 21, 272, 310, RGB(red, green, blue));
  }
  if (this->localConfirmed != 0) {
    unsigned red;
    unsigned green;
    unsigned blue;
    g_skinInfo.PaletteChannels(10, 6, red, green, blue);
    this->FillRegion(283, 21, 272, 310, RGB(red, green, blue));
  }
  int row = 0;
  int index = 0;
  for (auto it = this->m_myItems.begin(); it != this->m_myItems.end(); ++it, ++index) {
    if (index < 0) {
      continue;
    }
    if (g_session.IsPetEgg(std::atoi(it->itemId.c_str())) != 0 && it->damaged != 0) {
      continue;
    }
    const int y = this->m_rowHeight * row;
    this->DrawItemAndQuantity(16, y + 21, *it, 0, 0);
    this->DrawFittedItemName(48, y + 29, &*it, 0, 0, 12, 1);
    if (0 < it->grade) {
      this->DrawBitmap(
        16, y + 33,
        static_cast<CBitmapRes*>(
          ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\grade_icon%d.bmp", it->grade).c_str()))
        ),
        true
      );
    }
    if (row == 9) {
      break;
    }
    ++row;
  }
  int otherRow = 0;
  int otherIndex = 0;
  for (auto it = this->m_otherItems.begin(); it != this->m_otherItems.end(); ++it, ++otherIndex) {
    if (otherIndex < 0) {
      continue;
    }
    if (g_session.IsPetEgg(std::atoi(it->itemId.c_str())) != 0 && it->damaged != 0) {
      continue;
    }
    const int y = this->m_rowHeight * otherRow;
    this->DrawItemAndQuantity(295, y + 21, *it, 0, 0);
    this->DrawFittedItemName(327, y + 29, &*it, 0, 0, 12, 1);
    if (0 < it->grade) {
      this->DrawBitmap(
        295, y + 33,
        static_cast<CBitmapRes*>(
          ResourceMgr::Instance().Load(Resolve(FormatOwnedString("유저인터페이스\\grade_enchant\\grade_icon%d.bmp", it->grade).c_str()))
        ),
        true
      );
    }
    if (otherRow == 9) {
      break;
    }
    ++otherRow;
  }
  char grouped[32];
  char amount[128];
  int length = std::sprintf(amount, "%s", FormatGroupedInteger(g_session.exchangeMoney, grouped, sizeof(grouped)));
  PriceColors colors = PriceColor(g_session.exchangeMoney);
  COLORREF textColor = RGB(GetRValue(colors.primary), GetGValue(colors.primary), GetBValue(colors.primary));
  this->DrawRightAlignedText(219, 331, amount, length, 1, 16, textColor, 0);
  this->DrawRightAlignedText(220, 331, amount, length, 1, 16, textColor, 0);
  this->DrawRightAlignedText(220, 332, amount, length, 1, 16, 0x323232, 0);
  length = std::sprintf(amount, "%s", FormatGroupedInteger(g_session.otherExchangeMoney, grouped, sizeof(grouped)));
  colors = PriceColor(g_session.otherExchangeMoney);
  textColor = RGB(GetRValue(colors.primary), GetGValue(colors.primary), GetBValue(colors.primary));
  this->DrawRightAlignedText(499, 331, amount, length, 1, 16, textColor, 0);
  this->DrawRightAlignedText(500, 331, amount, length, 1, 16, textColor, 0);
  this->DrawRightAlignedText(500, 332, amount, length, 1, 16, 0x323232, 0);
}

// INLINED
inline bool UIItemCollectionWnd::MatchesItemCards(const ITEM_INFO& item) const {
  return item.itemId == this->m_item.itemId && item.refiningLevel == this->m_item.refiningLevel &&
         item.cards[0] == this->m_item.cards[0] && item.cards[1] == this->m_item.cards[1] &&
         item.cards[2] == this->m_item.cards[2] && item.cards[3] == this->m_item.cards[3];
}

// OFFSET: 0x008DA380
// FUNCTION: fn_45765
bool UIItemCollectionWnd::MatchesDisplayedItem(const ITEM_INFO& item) const {
  if (
    item.itemId != this->m_item.itemId || item.refiningLevel != this->m_item.refiningLevel || item.cards[0] != this->m_item.cards[0] ||
    item.cards[1] != this->m_item.cards[1] || item.cards[2] != this->m_item.cards[2] || item.cards[3] != this->m_item.cards[3]
  ) {
    return false;
  }
  return true;
}

// OFFSET: 0x008FB960
// FUNCTION: fn_12346
int UIItemCollectionWnd::SendMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  switch (message) {
  case UM_SETINFO: {
    this->m_placement = reinterpret_cast<ItemCollectionWndInfo*>(argument1);
    if (!this->m_placement->IsValid()) {
      this->m_placement->Reset();
      this->Move(UIWindowMgr::CenterOnViewportX(this->m_placement->x), ScaleByScreenHeight(this->m_placement->y));
      return 0;
    }
    this->Move(this->m_placement->x, this->m_placement->y);
    return 0;
  }
  case UM_COMMAND:
    switch (argument1) {
    case ID_CLOSE:
      g_windowMgr.CloseWindow(this->m_kind);
      return 0;
    case ID_CARDITEM: {
      UIWindow* window = g_windowMgr.EnsureWindow(WID_CARDITEMILLUSTWND);
      window->SendMsg(nullptr, UM_CARDITEMILLUSTRATE, reinterpret_cast<std::intptr_t>(this->m_item.itemId.c_str()), this->m_item.identified, 0, 0);
      return 0;
    }
    case ID_BOOKITEM:
    case ID_AUTOBOOKITEM: {
      char path[260];
      if (g_serviceType == ServiceGermany) {
        std::sprintf(path, "%sbook\\%s.txt", g_serverLanguage->servicePrefix.c_str(), this->m_item.itemId.c_str());
      } else {
        std::sprintf(path, "book\\%s.txt", this->m_item.itemId.c_str());
      }
      CFile file;
      if (!file.Open(path, 0, true, false)) {
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("책이 없습니다"), 0xFF, 0, 0, 0);
        return 0;
      }
      UIWindow* window = g_windowMgr.EnsureWindow(WID_BOOKWND);
      window->SendMsg(nullptr, UM_GETBOOKCONTENTS, reinterpret_cast<std::intptr_t>(this->m_item.itemId.c_str()), argument1, 0, 0);
      file.Close();
      break;
    }
    case ID_PREVIEW: {
      UIWindow* window = g_windowMgr.EnsureWindow(WID_PREVIEWEQUIPWND);
      if (window) {
        window->SendMsg(this, UM_REFRESHITEM, reinterpret_cast<std::intptr_t>(&this->m_item), 0, 0, 0);
        return 0;
      }
      break;
    }
    case ID_HELP: {
      UIWindow* window = g_windowMgr.EnsureWindow(WID_PROBABILITYTABLE);
      if (window) {
        static_cast<CUIProbabilityTable*>(window)->SetItem(this->m_item.GetItemId());
        window->PlaceBeside(this);
        return 0;
      }
      break;
    }
    }
    return 0;
  case UM_ITEMEXPLANATION: {
    const ITEM_INFO* item = reinterpret_cast<const ITEM_INFO*>(argument1);
    if (this->MatchesItemCards(*item) && argument2 == 0) {
      g_windowMgr.CloseWindow(this->m_kind);
      return 0;
    }
    this->m_petLevel = -1;
    g_session.IsPetEgg(std::atoi(item->itemId.c_str()));
    this->m_item = *item;
    this->m_helpButton->Enable(NEO_PACKAGEITEM::CPaidPackageItemMgr::GetInstance()->IsPaidItem(std::atoi(this->m_item.itemId.c_str())));
    CUIProbabilityTable* table = static_cast<CUIProbabilityTable*>(g_windowMgr.LookupWindow(WID_PROBABILITYTABLE));
    if (table && table->m_itemId != this->m_item.GetItemId()) {
      g_windowMgr.CloseWindow(WID_PROBABILITYTABLE);
    }
    this->m_cardTexts.clear();
    this->m_extraHeight = 0;
    if (this->m_item.identified == 1) {
      {
        const char* name;
        for (int index = 0; index < this->m_item.optionCount; ++index) {
          const auto id = this->m_item.options[index].id;
          if (0 == id) {
            continue;
          }
          if (g_itemOptionPlaceholderId == id) {
            std::list<std::string> lines = {LookupMessage(MSI_NEW_RANDOM_OPTION)};
            this->m_cardTexts.insert(std::make_pair(index, lines));
          } else {
            name = nullptr;
            if (g_session.m_hotkeyScript->Call("GetVarOptionName", "d>s", static_cast<int>(this->m_item.options[index].id), &name) && name) {
              std::list<std::string> lines;
              std::string text = FormatOwnedString(name, static_cast<int>(this->m_item.options[index].value), this->m_item.options[index].parameter);
              this->WrapText(text, 254, lines);
              this->m_cardTexts.insert(std::make_pair(index, lines));
            }
          }
        }
      }
      for (std::map<int, std::list<std::string>>::iterator card = this->m_cardTexts.begin(); card != this->m_cardTexts.end(); ++card) {
        this->m_extraHeight += static_cast<int>(card->second.size()) * 15 + 14;
      }
    }
    this->m_item.expireTime = item->expireTime;
    if (this->m_item.identified == 1 && !this->m_item.IsApprenticeItem() && this->m_item.IsEquipment() == true) {
      this->m_compare = true;
    } else {
      this->m_compare = false;
    }
    this->m_optionCount = this->m_item.optionCount;
    if (this->m_compare) {
      if (this->geometry.height != 144) {
        this->SetHeight(this->m_extraHeight + 149);
        this->RefreshSnap();
      }
    } else if (this->geometry.height != 120) {
      this->SetHeight(this->m_extraHeight + 120);
      this->RefreshSnap();
    }
    this->m_bitmapName = "유저인터페이스\\collection\\" + std::string(this->m_item.ResourcePath()) + ".bmp";
    const std::vector<const char*>& descriptions = this->m_item.Description();
    int viewY = IsItemCard(std::atoi(this->m_item.itemId.c_str())) * 100 - 94;
    if (argument2 != 0) {
      viewY = -100;
    }
    this->m_viewButton->Move(6, viewY);
    CGameMode* mode = g_modeMgr.GetGameMode();
    if (mode->HasInventoryItem(std::atoi(this->m_item.itemId.c_str()))) {
      const int offset = IsBookItem(std::atoi(this->m_item.itemId.c_str())) * 100;
      constexpr int readButtonCount = sizeof(this->m_readButtons) / sizeof(this->m_readButtons[0]);
      for (int index = 0; index < readButtonCount; ++index) {
        this->m_readButtons[index]->Move(this->m_readButtons[index]->FrameWidth(0, 0) * index + 6, offset - 94);
      }
      if (IsBookItem(std::atoi(this->m_item.itemId.c_str()))) {
        this->m_readButtons[1]->animate = 1;
        this->m_previewTick = timeGetTime();
      } else {
        this->m_readButtons[1]->animate = 0;
        this->m_previewTick = 0;
      }
    }
    this->m_viewer->Clear();
    char text[260];
    if (this->m_item.expireTime != 0) {
      char date[128];
      const std::tm* expiration = _localtime32(&this->m_item.expireTime);
      std::strftime(date, sizeof(date), LookupMessage(MSI_TIME_TYPE2), expiration);
      int color = 32;
      std::memset(text, 0, sizeof(text));
      if (g_inlineCharset) {
        StringFormat(text, sizeof(text), static_cast<std::size_t>(-1), "%s%s", g_serverLanguage->Prefix(true), date);
        StringFormat(text, sizeof(text), static_cast<std::size_t>(-1), LookupMessage(MSI_NOTICE_TO_DELETE_TIME), text);
      } else {
        std::sprintf(text, LookupMessage(MSI_NOTICE_TO_DELETE_TIME), date);
        if (g_serviceType == ServiceIndonesia) {
          color = 24;
        }
      }
      if (this->m_item.durationInHours) {
        StringFormat(
          text, sizeof(text), static_cast<std::size_t>(-1), LookupMessage(MSI_PACKAGEITEM_TIME), this->m_item.expireTime / 24, this->m_item.expireTime % 24
        );
      }
      this->m_viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text), color, 0, 0);
    }
    for (unsigned index = 0; index < descriptions.size(); ++index) {
      if (g_inlineCharset) {
        std::sprintf(text, "%s%s", g_serverLanguage->Prefix(true), *(descriptions.begin() + index));
        this->m_viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text), 26, 0, 0);
      } else {
        if (g_serviceType == ServiceIndonesia) {
          this->m_viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(*(descriptions.begin() + index)), 24, 0, 0);
        } else {
          this->m_viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(*(descriptions.begin() + index)), 26, 0, 0);
        }
      }
    }
    if (g_session.IsPetEgg(std::atoi(item->itemId.c_str())) == 1) {
      std::string state;
      const int* cards = item->cards;
      switch (cards[2]) {
      case PET_RELATIONSHIP_VERY_AWKWARD:
        state = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_WRITE_PET_RELATION_SHIP), LookupMessage(MSI_VERY_AWKWARD)));
        break;
      case PET_RELATIONSHIP_AWKWARD:
        state = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_WRITE_PET_RELATION_SHIP), LookupMessage(MSI_AWKWARD)));
        break;
      case PET_RELATIONSHIP_NORMAL:
        state = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_WRITE_PET_RELATION_SHIP), LookupMessage(MSI_NORMAL)));
        break;
      case PET_RELATIONSHIP_FRIENDLY:
        state = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_WRITE_PET_RELATION_SHIP), LookupMessage(MSI_FRIENDLY)));
        break;
      case PET_RELATIONSHIP_VERY_FRIENDLY:
        state = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_WRITE_PET_RELATION_SHIP), LookupMessage(MSI_VERY_FRIENDLY)));
        break;
      default:
        state = static_cast<const std::string&>(FormatOwnedString(LookupMessage(MSI_WRITE_PET_RELATION_SHIP), LookupMessage(MSI_PET_RELATION_SHIP_UNKNOWN)));
        break;
      }
      if (g_inlineCharset == 1) {
        std::memset(text, 0, sizeof(text));
        std::sprintf(text, "%s%s", g_serverLanguage->Prefix(true), state.c_str());
        this->m_viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(text), 26, 0, 0);
      } else {
        if (g_serviceType == ServiceIndonesia) {
          this->m_viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(state.c_str()), 24, 0, 0);
        } else {
          this->m_viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>(state.c_str()), 26, 0, 0);
        }
      }
    }
    this->Invalidate();
    g_windowMgr.Promote(this);
    if (argument2 != 0 && g_windowMgr.itemParamChangeDisplayWnd) {
      g_windowMgr.itemParamChangeDisplayWnd->SendMsg(
        nullptr, UM_PARAM, reinterpret_cast<std::intptr_t>(this->m_item.itemId.c_str()), this->m_item.identified, 0, 0
      );
    }
    if (this->m_kind == WID_ITEMCOLLECTIONWND) {
      ITEM_INFO* equipped = g_session.GetEquippedItem(&this->m_item);
      if (g_serviceOptions.Get(TT_ITEM_COMPARE_ON_OFF) && equipped && argument4 == 0) {
        UIWindow* window = g_windowMgr.EnsureWindow(WID_ITEMCOLLECTION_COMPARISONWND);
        if (window) {
          window->SendMsg(nullptr, UM_ITEMEXPLANATION, reinterpret_cast<std::intptr_t>(equipped), 1, 0, 0);
        }
      } else {
        g_windowMgr.CloseWindow(WID_ITEMCOLLECTION_COMPARISONWND);
      }
    }
    const int lineCount = static_cast<int>(this->m_viewer->lines.size());
    const int moveInfoId = FindItemMoveInfo(std::atoi(this->m_item.itemId.c_str())).itemId;
    const int moveHeight = this->m_moveInfo->geometry.height + 3;
    if (lineCount > 4) {
      if (moveInfoId != ITEMID_NONE && this->geometry.height != 120) {
        this->SetHeight((lineCount * 9 - 36) * 2 - moveHeight + this->geometry.height);
      } else {
        this->SetHeight(this->geometry.height + (lineCount - 4) * 18);
      }
    } else if (moveInfoId != ITEMID_NONE) {
      if (this->geometry.height == 120) {
        this->Resize(this->geometry.width, moveHeight + 120);
        UIItemMoveInfo* moveInfoWnd = this->m_moveInfo;
        moveInfoWnd->m_itemId = std::atoi(this->m_item.itemId.c_str());
        this->m_resizer->Move(this->m_resizer->geometry.x, this->m_resizer->geometry.y + moveHeight);
      } else {
        this->SetHeight(this->geometry.height + (lineCount * 9 - 36) * 2);
      }
    }
    if (this->m_withdrawButton) {
      this->RemoveChild(this->m_withdrawButton, 1);
      this->m_withdrawButton = nullptr;
    }
    switch (item->location) {
    case EQP_HEAD_LOW:
    case EQP_GARMENT:
    case EQP_HEAD_TOP:
    case EQP_HEAD_TOP | EQP_HEAD_LOW:
    case EQP_HEAD_MID:
    case EQP_HEAD_MID | EQP_HEAD_LOW:
    case EQP_HEAD_TOP | EQP_HEAD_MID:
    case EQP_HEAD_TOP | EQP_HEAD_MID | EQP_HEAD_LOW:
    case EQP_COSTUME_HEAD_TOP:
    case EQP_COSTUME_HEAD_MID:
    case EQP_COSTUME_HEAD_TOP | EQP_COSTUME_HEAD_MID:
    case EQP_COSTUME_HEAD_LOW:
    case EQP_COSTUME_HEAD_TOP | EQP_COSTUME_HEAD_LOW:
    case EQP_COSTUME_HEAD_MID | EQP_COSTUME_HEAD_LOW:
    case EQP_COSTUME_HEAD_TOP | EQP_COSTUME_HEAD_MID | EQP_COSTUME_HEAD_LOW:
    case EQP_COSTUME_GARMENT:
      break;
    default:
      return 0;
    }
    if (item->identified == 0 || item->sprite == 0) {
      return 0;
    }
    bool effectHat = false;
    g_session.m_hotkeyScript->Call(std::string("IsEffectHatItem", 15), "d>b", std::atoi(item->itemId.c_str()), &effectHat);
    if (effectHat == true) {
      return 0;
    }
    this->m_withdrawButton = new UIBasicButton();
    this->m_withdrawButton->Configure(77, LookupMessage(MSI_BUTTON_EQUIP_PREVIEW));
    this->m_withdrawButton->Move(9, 117);
    this->m_withdrawButton->SetId(ID_PREVIEW);
    this->m_withdrawButton->invalidateParent = 1;
    this->AddChild(this->m_withdrawButton);
    if (this->geometry.height < 172) {
      this->SetHeight(172);
    }
    this->Invalidate();
    return 0;
  }
  case UM_SETTEXT: {
    const std::vector<const char*>& descriptions = this->m_item.Description();
    std::vector<std::string> lines;
    char buffer[64];
    std::string text;
    if (this->m_petLevel != -1) {
      text = reinterpret_cast<const char*>(this->m_petName);
      lines.push_back(text);
      if (this->m_petRenamed) {
        text = "이름 변경됨";
      } else {
        text = "이름 변경되지않음";
      }
      lines.push_back(text);
      _itoa(this->m_petLevel, buffer, 10);
      text = "레벨 : ";
      text += buffer;
      lines.push_back(text);
      g_session.GetPetHungryStateString(this->m_petHunger, buffer);
      text = "만복도 : ";
      text += buffer;
      lines.push_back(text);
      g_session.GetPetFriendlyStateString(this->m_petFriendly, buffer);
      text = "친밀도 : ";
      text += buffer;
      lines.push_back(text);
      if (this->m_petAccessory) {
        text = "악세사리 : 장착됨";
      } else {
        text = "악세사리 : 장착안됨";
      }
      lines.push_back(text);
    }
    for (unsigned index = 0; index < descriptions.size(); ++index) {
      lines.push_back(descriptions[index]);
    }
    const int viewOffset = IsItemCard(std::atoi(this->m_item.itemId.c_str())) * 100;
    const int viewY = viewOffset - 94;
    this->m_viewButton->Move(6, viewY);
    CGameMode* mode = g_modeMgr.GetGameMode();
    if (mode->HasInventoryItem(std::atoi(this->m_item.itemId.c_str()))) {
      const int offset = IsBookItem(std::atoi(this->m_item.itemId.c_str())) * 100;
      constexpr int readButtonCount = sizeof(this->m_readButtons) / sizeof(this->m_readButtons[0]);
      for (int index = 0; index < readButtonCount; ++index) {
        this->m_readButtons[index]->Move(this->m_readButtons[index]->FrameWidth(0, 0) * index + 6, offset - 94);
      }
    }
    this->m_viewer->Clear();
    for (unsigned index = 0; index < lines.size(); ++index) {
      this->m_viewer->SendMsg(nullptr, UM_SETTEXT, reinterpret_cast<std::intptr_t>((lines.begin() + index)->c_str()), 26, 0, 0);
    }
    this->Invalidate();
    g_windowMgr.Promote(this);
    return 0;
  }
  case UM_RESIZE:
    if (argument1 == 7) {
      this->SetHeight(argument3);
    }
    return 0;
  default:
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }
}
