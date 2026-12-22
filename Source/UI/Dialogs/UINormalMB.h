#ifndef RAGNAROK_SOURCE_UI_DIALOGS_UINORMALMB_H
#define RAGNAROK_SOURCE_UI_DIALOGS_UINORMALMB_H

#include "UI/Window/UIFrameWnd.h"

#include <map>
#include <string>

class UITextViewer;

class UINormalMB : public UIFrameWnd {
  friend class UICashEmotionListWnd;

public:
  UINormalMB();
  ~UINormalMB() override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  // OFFSET: 0x00CFE370
  // FUNCTION: fn_21431
  __declspec(noinline) void SetAction(int id, void (*action)()) {
    this->m_actions[id] = action;
  }
  void Create(UIWindow* owner, const char* text, int type, bool defaultAccept, const char* title, int width, int height, const char* icon);

protected:
  /* 00B4 */ UIWindow* m_owner;
  /* 00B8 */ UITextViewer* m_viewer;
  /* 00BC */ std::string m_message;
  /* 00D4 */ std::string m_title;
  /* 00EC */ unsigned char m_keepOpen;
  /* 00F0 */ std::map<int, void (*)()> m_actions;

private:
  void AddButton(const char* normal, const char* hover, const char* pressed, int x, int y, int id);
};

#endif
