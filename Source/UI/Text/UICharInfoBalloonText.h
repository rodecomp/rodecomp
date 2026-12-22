#ifndef RAGNAROK_SOURCE_UI_TEXT_UICHARINFOBALLOONTEXT_H
#define RAGNAROK_SOURCE_UI_TEXT_UICHARINFOBALLOONTEXT_H

#include "UI/Text/UITransBalloonText.h"

class UICharInfoBalloonText : public UITransBalloonText {
public:
  // OFFSET: 0x009111F0
  // FUNCTION: fn_45714
  UICharInfoBalloonText() : UITransBalloonText() {}
  ~UICharInfoBalloonText() override;
  void Paint() override;
};

#endif
