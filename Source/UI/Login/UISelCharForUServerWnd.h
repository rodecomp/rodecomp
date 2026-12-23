#ifndef RAGNAROK_SOURCE_UI_LOGIN_UISELCHARFORUSERVERWND_H
#define RAGNAROK_SOURCE_UI_LOGIN_UISELCHARFORUSERVERWND_H

#include "UI/Window/UIFrameWnd.h"
#include "UI/Login/UINewSelectCharWnd.h"

#include <cstdint>
#include <string>
#include <vector>

class UIBitmapButton;
class UICheckBox;
class UICharInfoBalloonText;
struct CharacterInfo;


class UISelCharForUServerWnd : public UIFrameWnd {
public:
  UISelCharForUServerWnd();
  ~UISelCharForUServerWnd() override;
  void OnCreate(int width, int height) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void OnMouseMove(int x, int y) override;
  void Paint() override;
  CharacterInfo* GetCharacterInfoAt(int x, int y);
  void UpdateCharInfoBalloon(int x, int y, std::uint32_t color);

protected:
  /* 00B4 */ CharSlotInfo m_slots[18];
  /* 192C */ int m_slotEnabled[18];
  /* 1974 */ short accessory2[18];
  /* 1998 */ std::uint32_t m_startTime;
  /* 199C */ UICheckBox* m_checkBoxes[18];
  /* 19E4 */ UIBitmapButton* confirmButton;
  /* 19E8 */ UICharInfoBalloonText* characterInfoBalloon;
  /* 19EC */ std::vector<std::string> characterInfoLines;
  /* 19F8 */ int m_checkedCount;
  /* 19FC */ int m_columns;
};

#endif
