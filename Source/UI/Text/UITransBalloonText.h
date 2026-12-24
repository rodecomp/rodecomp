#ifndef RAGNAROK_SOURCE_UI_TEXT_UITRANSBALLOONTEXT_H
#define RAGNAROK_SOURCE_UI_TEXT_UITRANSBALLOONTEXT_H

#include "UI/Text/BalloonRectangle.h"
#include "UI/Text/UIBalloonText.h"

#include <cstddef>

class UITransBalloonText : public UIBalloonText {
  friend class CGameMode;

public:
  UITransBalloonText();
  ~UITransBalloonText() override;

  void Resize(int width, int height) override;
  void Move(int x, int y) override;
  bool GetTransBoxInfo(void* output) override;
  void OnCreate(int width, int height) override;
  void Paint() override;

  // INLINED
  void SetRichText(unsigned char value) {
    this->m_richText = value;
  }
  // INLINED
  void SetColors(std::uint32_t text, std::uint32_t outline) {
    this->m_textColor = text;
    this->m_outlineColor = outline;
  }
  void SetBackground(std::uint32_t color);
  __declspec(noinline) void AddText(const char* text);
  void AddLine(const char* text, std::uint32_t color);
  void SetLine(const char* text, std::uint32_t color);
  void ChangeText(const char* text, int line);

private:
  /* 00A0 */ BalloonRectangle m_rectangle;
  /* 00BC */ std::vector<std::uint32_t> m_lineColors;
  /* 00C8 */ std::uint32_t m_borderColor;
};

// VTABLE: vt_00945
class UIColorTransBalloonText : public UITransBalloonText {
public:
  // INLINED
  UIColorTransBalloonText() : UITransBalloonText() {}
  void Paint() override;
};

class UIAchBalloonText : public UITransBalloonText {
public:
  UIAchBalloonText();
  ~UIAchBalloonText() override;
  void Paint() override;
  void SetFontFamily(int mode);

protected:
  /* 00CC */ int m_fontFamily;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(UITransBalloonText) == 0xCC);
#endif

#endif
