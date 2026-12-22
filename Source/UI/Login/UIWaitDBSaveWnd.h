#ifndef RAGNAROK_SOURCE_UI_LOGIN_UIWAITDBSAVEWND_H
#define RAGNAROK_SOURCE_UI_LOGIN_UIWAITDBSAVEWND_H

#include "UI/Window/UIWindow.h"

#include <cstdint>

class CActRes;
class CSprRes;

class CWaitTimer {
public:
  CWaitTimer();
  static bool CreateInstance();
  static void DestroyInstance();
  std::uint32_t RemainingTime();
  void Start(std::uint32_t duration);

  /* 0000 */ bool m_initialized;
  /* 0001 */ bool unknown_0001;
  /* 0004 */ std::uint32_t unknown_0004;
  /* 0008 */ std::uint32_t m_duration;
  /* 000C */ std::uint32_t m_remainingTime;
  /* 0010 */ std::uint32_t m_endTime;
};

static_assert(sizeof(CWaitTimer) == 0x14);

extern CWaitTimer* g_waitTimer;

class UIWaitDBSaveWnd : public UIWindow {
public:
  UIWaitDBSaveWnd();
  UIWaitDBSaveWnd(const char* sprite, const char* action);
  ~UIWaitDBSaveWnd() override;
  void OnCreate(int width, int height) override;
  void OnDestroy() override;
  void OnProcess() override;
  void Paint() override;
  void OnMouseMove(int x, int y) override;

  /* 007C */ int m_animation;
  /* 0080 */ int m_frame;
  /* 0084 */ unsigned int m_loopLimit;
  /* 0088 */ CSprRes* m_sprite;
  /* 008C */ CActRes* m_action;
  /* 0090 */ std::uint32_t m_startTime;
  /* 0094 */ unsigned int m_loop;
  /* 0098 */ std::uint32_t m_closeTime;
};

#endif
