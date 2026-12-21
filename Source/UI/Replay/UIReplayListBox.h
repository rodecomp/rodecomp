#ifndef RAGNAROK_SOURCE_UI_REPLAY_UIREPLAYLISTBOX_H
#define RAGNAROK_SOURCE_UI_REPLAY_UIREPLAYLISTBOX_H

#include "UI/Lists/UIListBox.h"

class UIReplayListBox : public UIListBox {
public:
  // OFFSET: 0x008A44A0
  // FUNCTION: fn_49675
  UIReplayListBox() : UIListBox() {
  }
  ~UIReplayListBox() override;

  void OnLBtnDown(int x, int y) override;
};

#endif
