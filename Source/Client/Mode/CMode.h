#ifndef RAGNAROK_SOURCE_CLIENT_MODE_CMODE_H
#define RAGNAROK_SOURCE_CLIENT_MODE_CMODE_H

#include <cstddef>
#include <cstdint>
#include <string>

class CActRes;
class CSprRes;
class CTexture;
class UITransBalloonText;
struct TextureRegion;
struct tagRECT;

enum CursorAction : int {
  CURSOR_ACTION_DEFAULT = 0,
  CURSOR_ACTION_INTERACT = 1,
  CURSOR_ACTION_BUTTON = 2,
  CURSOR_ACTION_WORLD_POINTER = 3,
  CURSOR_ACTION_ROTATE_CAMERA = 4,
  CURSOR_ACTION_ATTACK = 5,
  CURSOR_ACTION_WARP = 7,
  CURSOR_ACTION_PICKUP = 9,
  CURSOR_ACTION_SKILL = 10,
  CURSOR_ACTION_SKILL_TARGET = 11,
  CURSOR_ACTION_MOVE_BLOCKED = 13,
};

class CMode {
public:
  /* 0004 */ int cursorType;
  /* 0008 */ std::uint32_t cursorFrame;
  /* 000C */ int pendingCursorType;
  /* 0010 */ int fadeInRequested;
  /* 0014 */ int running;
  /* 0018 */ int connectionReady;
  /* 001C */ UITransBalloonText* tooltip;
  /* 0020 */ std::uint32_t tooltipTick;
  /* 0024 */ std::uint32_t cursorTick;
  /* 0028 */ int lockOnMouse;
  /* 002C */ int screenshotRequested;
  /* 0030 */ float cursorOffsetX;
  /* 0034 */ float cursorOffsetY;
  /* 0038 */ std::string screenshotName;
  /* 0050 */ int cursorAction;
  /* 0054 */ unsigned cursorActionFrame;

  virtual ~CMode();
  virtual int Run();
  virtual void Initialize(const char* name);
  virtual void End();
  virtual void Update();
  virtual void OnUpdateEx(int value);
  virtual int SendMsg(int event, int argument1, int argument2, int argument3, int argument4);
  virtual void OnChangeState(int value);

  CMode();
  void ClearTooltip();
  void ExpireTooltip();
  void PollInput();
  std::uint32_t FadeOutMode(int showLogo);
  void ShowTooltip(const char* value, int x, int y, std::uint32_t color, unsigned char option, unsigned char convert);
  void SetCursorAction(int action);
  void TakeScreenshot();
  void DrawCursor();
  void DrawQuitBlockedIcon();
  void DrawFadeIn();
  void DrawTexture(const tagRECT& rect, int angle, float rhw, std::uint32_t color, CTexture* texture, TextureRegion region);
  void DrawActionSprite(
    int x, int y, const CActRes* action, const CSprRes* sprite, int animation, int frame, float scale, float angle, std::uint32_t color, int flags
  );
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(CMode, cursorType) == 0x4);
static_assert(offsetof(CMode, tooltip) == 0x1C);
static_assert(offsetof(CMode, tooltipTick) == 0x20);
static_assert(offsetof(CMode, screenshotName) == 0x38);
static_assert(sizeof(CMode) == 0x58);
#endif

#endif
