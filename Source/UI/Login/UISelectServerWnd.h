#ifndef RAGNAROK_SOURCE_UI_LOGIN_UISELECTSERVERWND_H
#define RAGNAROK_SOURCE_UI_LOGIN_UISELECTSERVERWND_H

#include "UI/Window/UIFrameWnd.h"
#include <string>

class UIListBox;
class UIServerListBox;

class UISelectServerWnd : public UIFrameWnd {
public:
  UISelectServerWnd();
  ~UISelectServerWnd() override;

  void OnCreate(int width, int height) override;
  void OnDestroy() override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;
  void LoadServerSelection(const char* valueName);
  void SaveServerSelection(const char* valueName);

  /* 00B4 */ UIServerListBox* m_serverList;
  /* 00B8 */ UIWindow* m_okButton;
  /* 00BC */ std::string m_valueName;
  /* 00D4 */ int m_selectedServer;
  /* 00D8 */ int m_event;
};

#endif
