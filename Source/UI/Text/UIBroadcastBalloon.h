#ifndef RAGNAROK_SOURCE_UI_TEXT_UIBROADCASTBALLOON_H
#define RAGNAROK_SOURCE_UI_TEXT_UIBROADCASTBALLOON_H

#include "UI/Window/UIWindow.h"

#include <__msvc_chrono.hpp>
#include <cstddef>
#include <cstdint>
#include <list>
#include <map>
#include <string>

enum BroadcastBalloonCategory : int {
  BROADCAST_BALLOON_NOTICE = 2,
};

struct BroadcastBalloonLine {
  BroadcastBalloonLine(const std::string& text, std::uint32_t color, std::uint32_t outlineColor = 0) : text(text), color(color), outlineColor(outlineColor) {}

  /* 0000 */ std::string text;
  /* 0018 */ std::uint32_t color;
  /* 001C */ std::uint32_t outlineColor;
};

struct BroadcastBalloonMessage {
  // OFFSET: 0x00D040D0
  // FUNCTION: fn_21554
  __declspec(noinline) BroadcastBalloonMessage() : duration(20), fontHeight(12), backgroundColor(0x40000000), width(0), height(0) {
    this->start = std::chrono::system_clock::now();
  }
  // INLINED
  explicit BroadcastBalloonMessage(int seconds) : duration(seconds), fontHeight(12), backgroundColor(0x40000000), width(0), height(0) {
    this->start = std::chrono::system_clock::now();
  }

  /* 0000 */ std::list<BroadcastBalloonLine> lines;
  /* 0008 */ std::chrono::system_clock::time_point start;
  /* 0010 */ std::chrono::seconds duration;
  /* 0018 */ int fontHeight;
  /* 001C */ std::uint32_t backgroundColor;
  /* 0020 */ int width;
  /* 0024 */ int height;

  // OFFSET: 0x007C25D0
  // FUNCTION: fn_09329
  BroadcastBalloonMessage(const BroadcastBalloonMessage& other) = default;
  BroadcastBalloonMessage(BroadcastBalloonMessage&& other) = default;
  BroadcastBalloonMessage& operator=(const BroadcastBalloonMessage& other) = default;
  BroadcastBalloonMessage& operator=(BroadcastBalloonMessage&& other) = default;
};

class UIBroadcastBalloon : public UIWindow {
public:
  UIBroadcastBalloon();
  ~UIBroadcastBalloon() override;
  void Paint() override;
  bool CanHitTest() override;
  void OnProcess() override;
  bool GetCustomTransBoxInfo(void* output) override;
  void DrawTransBox() override;

  void AddMessage(int category, const BroadcastBalloonMessage& message);
  static unsigned int GetMessageLimit(int category);
  void UpdateLayout(BroadcastBalloonMessage& message);

protected:
  /* 007C */ std::map<int, std::list<BroadcastBalloonMessage>> m_messages;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(BroadcastBalloonLine) == 0x20);
static_assert(offsetof(BroadcastBalloonMessage, start) == 0x08);
static_assert(offsetof(BroadcastBalloonMessage, height) == 0x24);
static_assert(sizeof(BroadcastBalloonMessage) == 0x28);
#endif

#endif
