#ifndef RAGNAROK_SOURCE_UI_GAUGES_UIPCGAGE_H
#define RAGNAROK_SOURCE_UI_GAUGES_UIPCGAGE_H

#include "UI/Window/UIWindow.h"

#include <cstddef>
#include <cstdint>
#include <functional>

class UIGage : public UIWindow {
public:
  UIGage();
  ~UIGage() override;
  bool CanHitTest() override;
  void SetColor(std::uint32_t color);

  /* 007C */ std::uint32_t colors[8];
};

class UIPcGage : public UIGage {
public:
  UIPcGage();
  ~UIPcGage() override;
  void Paint() override;
  void SetValues(int current, int maximum);
  void SetLimits(int first, int second);

  /* 009C */ int displayMode;
  /* 00A0 */ int current;
  /* 00A4 */ int maximum;
  /* 00A8 */ int secondaryValue;
  /* 00AC */ int secondaryMaximum;
};

class UIRechargeGage : public UIGage {
public:
  // INLINED
  ~UIRechargeGage() override {
  }
  UIRechargeGage();
  void Paint() override;
  void SetValues(int current, int maximum);

  /* 009C */ int current;
  /* 00A0 */ int maximum;
};

class UIPlayerGage : public UIGage {
public:
  // OFFSET: 0x008715A0
  // FUNCTION: fn_11107
  ~UIPlayerGage() override {
  }
  UIPlayerGage();
  bool NeedsFrameRefresh() override;
  void Paint() override;
  void SetWarningColor(std::uint32_t color);
  void SetFirstValues(std::function<std::int64_t()> current, std::function<std::int64_t()> maximum);
  void SetSecondValues(std::function<std::int64_t()> current, std::function<std::int64_t()> maximum);
  void SetThirdValues(std::function<std::int64_t()> current, std::function<std::int64_t()> maximum);
  void SetFourthValues(std::function<std::int64_t()> current, std::function<std::int64_t()> maximum);

  /* 009C */ int actorKind;
  /* 00A0 */ std::function<std::int64_t()> m_firstCurrent;
  /* 00C8 */ std::function<std::int64_t()> m_firstMaximum;
  /* 00F0 */ std::function<std::int64_t()> m_secondCurrent;
  /* 0118 */ std::function<std::int64_t()> m_secondMaximum;
  /* 0140 */ std::function<std::int64_t()> m_thirdCurrent;
  /* 0168 */ std::function<std::int64_t()> m_thirdMaximum;
  /* 0190 */ std::function<std::int64_t()> m_fourthCurrent;
  /* 01B8 */ std::function<std::int64_t()> m_fourthMaximum;
};

class UIMonsterGage : public UIPcGage {
public:
  UIMonsterGage();
  ~UIMonsterGage() override;
  void Paint() override;
  void SetMode(int mode);

  /* 00B0 */ int m_threshold;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(UIGage, colors) == 0x7C);
static_assert(offsetof(UIPcGage, current) == 0xA0);
static_assert(sizeof(UIPcGage) == 0xB0);
#endif

#endif
