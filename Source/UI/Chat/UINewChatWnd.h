#ifndef RAGNAROK_SOURCE_UI_CHAT_UINEWCHATWND_H
#define RAGNAROK_SOURCE_UI_CHAT_UINEWCHATWND_H

#include "UI/Window/UIFrameWnd.h"
#include "UI/Window/UIWindowMgr.h"

#include <cstdint>
#include <vector>

class UIChatHisBox;
class UITabControl;
class UIEditCtrl;
class UIChatEditCtrl;
class UIWhisperEditCtrl;
class UIResizer;
class UIBitmapButton;

enum ChatMessageCategory : std::intptr_t {
  CHAT_MESSAGE_STANDARD = 0,
  CHAT_MESSAGE_GENERAL = 1,
  CHAT_MESSAGE_WHISPER = 2,
  CHAT_MESSAGE_PARTY = 3,
  CHAT_MESSAGE_GUILD = 4,
  CHAT_MESSAGE_ALLY = 5,
  CHAT_MESSAGE_ITEM_PICKUP = 6,
  CHAT_MESSAGE_EQUIP = 7,
  CHAT_MESSAGE_STATUS_CHANGE = 8,
  CHAT_MESSAGE_PARTY_ITEM_PICKUP = 9,
  CHAT_MESSAGE_PARTY_STATUS_CHANGE = 10,
  CHAT_MESSAGE_SKILL_FAILURE = 11,
  CHAT_MESSAGE_PARTY_SETUP = 12,
  CHAT_MESSAGE_EQUIPMENT_DAMAGE = 13,
  CHAT_MESSAGE_SIEGE_INFO = 14,
  CHAT_MESSAGE_SEEK_PARTY = 15,
  CHAT_MESSAGE_COMBAT = 16,
  CHAT_MESSAGE_PARTY_COMBAT = 17,
  CHAT_MESSAGE_EXP_GAIN = 18,
  CHAT_MESSAGE_QUEST_INFO = 19,
  CHAT_MESSAGE_BATTLEFIELD_INFO = 20,
  CHAT_MESSAGE_CLAN = 21,
  CHAT_MESSAGE_CALL_NOTIFY = 22,
  CHAT_MESSAGE_GUILD_EXP_TRIBUTE = 23,
  CHAT_MESSAGE_EQUIPMENT_PROPERTIES = 24,
  CHAT_MESSAGE_ALL_TABS = 25,
};

class UINewChatWnd : public UIFrameWnd {
public:
  int HandleCase_detachdrag(UIWindow* sender, std::intptr_t a, UIWindow* window);

  UINewChatWnd();
  ~UINewChatWnd() override;

  static void SaveChatWndInfo();

  void Resize(int width, int height) override;
  void OnCreate(int width, int height) override;
  void Move(int x, int y) override;
  void StoreInfo() override;
  void Show(int visible) override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnMouseMove(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  bool GetCustomTransBoxInfo(void* output) override;
  void DrawTransBox() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  void SaveChatLogs();
  void RefreshTabs(bool arrange);
  UIChatHisBox* TabWithOption(int option);
  std::string ConvertChat(const std::string& text);
  bool SuggestionsVisible() const;
  void ShowSuggestions(std::uint8_t visible);
  void ApplyInputLayout();
  void ApplyHeaderLayout();
  void ResizeRows(int count);
  void SetStickOn(unsigned char enabled);
  void ToggleInput();

  /* 00B4 */ UIEditCtrl* m_inputEdit;
  /* 00B8 */ UIResizer* m_inputResizer;
  /* 00BC */ UIChatEditCtrl* m_chatEdit;
  /* 00C0 */ UIWhisperEditCtrl* m_whisperEdit;
  /* 00C4 */ int m_inputX;
  /* 00C8 */ int m_inputY;
  /* 00CC */ int m_listWidth;
  /* 00D0 */ int m_listHeight;
  /* 00D4 */ std::uint32_t m_listBorderStyle;
  /* 00D8 */ std::uint32_t m_listColor;
  /* 00DC */ std::uint32_t m_listFlags;
  /* 00E0 */ UIBitmapButton* m_inputButtons[3];
  /* 00EC */ unsigned char padding_00EC[0x4];
  /* 00F0 */ int m_menuMode;
  /* 00F4 */ std::vector<UIChatHisBox*> m_tabs;
  /* 0100 */ UIBitmapButton* m_headerButtons[2];
  /* 0108 */ int m_lockButtonX;
  /* 010C */ int m_chatModeX;
  /* 0110 */ int m_maxTabs;
  /* 0114 */ int m_currentTab;
  /* 0118 */ int m_savedRowCount;
  /* 011C */ int m_inputOffsetY;
  /* 0120 */ int m_tabWidth;
  /* 0124 */ int m_inputAreaHeight;
  /* 0128 */ UIBitmapButton* m_headerButton;
  /* 012C */ UIBitmapButton* m_chatModeButton;
  /* 0130 */ unsigned char padding_0130[0x8];
  /* 0138 */ UITabControl* m_tabControl;
  /* 013C */ UIWindow* m_suggestions;
};

// INLINED
inline UINewChatWnd* ChatWindow() {
  return g_windowMgr.chatWnd;
}

extern const std::string s_chatItemLinkOpening;

#endif
