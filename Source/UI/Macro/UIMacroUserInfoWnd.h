#ifndef RAGNAROK_SOURCE_UI_MACRO_UIMACROUSERINFOWND_H
#define RAGNAROK_SOURCE_UI_MACRO_UIMACROUSERINFOWND_H

#include "Contents/UserData/NormalItemSlots.h"
#include "UI/Window/UIFrameWnd.h"

#include <string>
#include <utility>
#include <vector>

class UIBitmapButton;
class UIButton;
class UICheckBox;
class UIEditCtrl;
class UIRadioBtn;
class UIScrollBar;
class UITextButton;

class UIMacroUserInfoWnd : public UIFrameWnd {
public:
  UIMacroUserInfoWnd();
  ~UIMacroUserInfoWnd() override;
  bool IsTransmitMouseInput() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(
    UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
  ) override;
  __forceinline void SetUser(std::string name, unsigned short job);

  /* 00B4 */ std::string m_name;
  /* 00CC */ std::string m_message;
};

struct ActorPickInfo;

struct MacroReporterEntry {
  MacroReporterEntry() = default;
  MacroReporterEntry(std::string name, int id, short reportValue);

  /* 0000 */ std::string name;
  /* 0018 */ unsigned int id;
  /* 001C */ short reportValue;

  MacroReporterEntry(const MacroReporterEntry& other) = default;
  // OFFSET: 0x007EE8F0
  // FUNCTION: fn_09830
  MacroReporterEntry(MacroReporterEntry&& other) = default;
  MacroReporterEntry& operator=(const MacroReporterEntry& other) = default;
  MacroReporterEntry& operator=(MacroReporterEntry&& other) = default;
};

enum MacroReportMode : int {
  MACRO_REPORT_MODE_CHARACTER = 0,
  MACRO_REPORT_MODE_CELL = 1,
  MACRO_REPORT_MODE_MAP = 2,
  MACRO_REPORT_MODE_QUIZ = 3,
};

class UIMacroReporterWnd : public UIFrameWnd {
public:
  UIMacroReporterWnd();
  ~UIMacroReporterWnd() override;
  void StoreInfo() override;
  void OnCreate(int width, int height) override;
  void OnProcess() override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  void OnWheel(int delta) override;
  int SendMsg(
    UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
  ) override;

  void UpdateScrollBar();
  bool ValidateTarget(unsigned char notify);
  bool ValidateNames(unsigned char notify);
  void AddPickedActor(ActorPickInfo* pick);
  void AddActorByAID(int aid);
  void AddActorRow(int aid, std::string name);
  std::string EllipsizeText(int maxWidth, const char* text, int font, int height, unsigned char bold);
  void SendMacroUserInfoPacket(std::uint16_t first, std::uint16_t second, std::uint8_t third);

  /* 00B4 */ std::vector<std::pair<UIBitmapButton*, UITextButton*>> m_rows;
  /* 00C0 */ UIScrollBar* m_scrollBar;
  /* 00C4 */ bool m_scrollable;
  /* 00C8 */ int scrollBarWidth;
  /* 00CC */ int m_firstRow;
  /* 00D0 */ int m_visibleRows;
  /* 00D4 */ UICheckBox* activeCheckBox;
  /* 00D8 */ UIBitmapButton* m_reportButton;
  /* 00DC */ UIRadioBtn* m_tabs[4];
  /* 00EC */ int m_mode;
  /* 00F0 */ UIEditCtrl* m_edit;
  /* 00F4 */ int reportCount;
  /* 00F8 */ int maxReportCount;
  /* 00FC */ MacroReporterState* m_state;
  /* 0100 */ std::vector<MacroReporterEntry> m_entries;
  /* 010C */ bool activeOnly;
  /* 0110 */ std::vector<UIButton*> m_removedRows;
  /* 011C */ UIEditCtrl* m_fields[10];
  /* 0144 */ std::string m_names[10];
  /* 0234 */ std::string m_target;
  /* 024C */ bool m_namesValid;
  /* 024D */ bool m_targetValid;
  /* 0250 */ int m_nameCount;
};

#endif
