#ifndef RAGNAROK_SOURCE_UI_DIALOGS_UINOTEWND_H
#define RAGNAROK_SOURCE_UI_DIALOGS_UINOTEWND_H

#include "UI/Lists/UIScrollWnd.h"
#include "UI/Window/UIFrameWnd.h"

class UIStaticText_LF;

class UINoteWnd_Scroll : public UIScrollWnd {
public:
  // OFFSET: 0x00946D60
  // FUNCTION: fn_46567
  UINoteWnd_Scroll(int width, int height) : UIScrollWnd(width, height, 0), m_text(nullptr) {
    this->CreateWithSize(width, height);
  }
  ~UINoteWnd_Scroll() override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  void OnWheel(int delta) override;
  void SetNote(std::string text);

  /* 00B0 */ UIStaticText_LF* m_text;
};

class UINoteWnd : public UIFrameWnd {
public:
  UINoteWnd();
  ~UINoteWnd() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

protected:
  /* 00B4 */ UINoteWnd_Scroll* m_scroll;
};

#endif
