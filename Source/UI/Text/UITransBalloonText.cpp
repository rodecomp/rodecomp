#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Text/TextContext.h"
#include "UI/Text/ColoredText.h"
#include "UI/Text/UITransBalloonText.h"
#include "UI/Window/WindowBorder.h"

#include <cstring>

// OFFSET: 0x00850810
// FUNCTION: fn_10680
UITransBalloonText::UITransBalloonText() : UIBalloonText(), m_borderColor(6052956) {
}

// OFFSET: 0x00851030
// FUNCTION: fn_51318
UIAchBalloonText::~UIAchBalloonText() = default;

// OFFSET: 0x0084E8D0
// FUNCTION: fn_10647
UIAchBalloonText::UIAchBalloonText() : UITransBalloonText(), m_fontFamily(TEXT_FONT_FAMILY_DEFAULT) {
}

// OFFSET: 0x00865D10
// FUNCTION: fn_45627
void UIAchBalloonText::SetFontFamily(int mode) {
  switch (mode) {
  case TEXT_FONT_STYLE_RIX_LOVEANGEL:
    this->m_fontFamily = TEXT_FONT_FAMILY_RIX_LOVEANGEL;
    return;
  case TEXT_FONT_STYLE_RIX_SQUIRREL:
    this->m_fontFamily = TEXT_FONT_FAMILY_RIX_SQUIRREL;
    return;
  case TEXT_FONT_STYLE_RIX_NHCGOGO:
    this->m_fontFamily = TEXT_FONT_FAMILY_RIX_NHCGOGO;
    return;
  case TEXT_FONT_STYLE_RIX_DIARY:
    this->m_fontFamily = TEXT_FONT_FAMILY_RIX_DIARY;
    return;
  case TEXT_FONT_STYLE_RIX_MINI_HEART:
    this->m_fontFamily = TEXT_FONT_FAMILY_RIX_MINI_HEART;
    return;
  case TEXT_FONT_STYLE_RIX_FRESHMAN:
    this->m_fontFamily = TEXT_FONT_FAMILY_RIX_FRESHMAN;
    return;
  case TEXT_FONT_STYLE_RIX_KID:
    this->m_fontFamily = TEXT_FONT_FAMILY_RIX_KID;
    return;
  case TEXT_FONT_STYLE_RIX_MAGIC:
    this->m_fontFamily = TEXT_FONT_FAMILY_RIX_MAGIC;
    return;
  case TEXT_FONT_STYLE_RIX_JJANGU:
    this->m_fontFamily = TEXT_FONT_FAMILY_RIX_JJANGU;
    return;
  }
}

// OFFSET: 0x00851F40
// FUNCTION: fn_10700
UITransBalloonText::~UITransBalloonText() = default;

// OFFSET: 0x008533B0
// FUNCTION: fn_10738
void UITransBalloonText::AddText(const char* text) {
  this->m_lines.push_back(text);
  this->FitText();
}

// OFFSET: 0x008534F0
// FUNCTION: fn_10739
void UITransBalloonText::AddLine(const char* text, std::uint32_t color) {
  this->AddText(text);
  this->m_lineColors.push_back(color);
}

// OFFSET: 0x00868280
// FUNCTION: fn_10957
void UITransBalloonText::SetLine(const char* text, std::uint32_t color) {
  this->m_lines.clear();
  this->m_lineColors.clear();
  this->AddText(text);
  this->m_lineColors.push_back(color);
}

// OFFSET: 0x00853EA0
// FUNCTION: fn_10744
void UITransBalloonText::ChangeText(const char* text, int line) {
  if (this->m_lines.empty()) {
    return;
  }

  constexpr int lastLineSelector = -1;
  if (line == lastLineSelector) {
    line = static_cast<int>(this->m_lines.size()) - 1;
  }

  std::string& target = this->m_lines[line];
  if (!target.empty()) {
    target = text;
    this->Invalidate();
  }
}

// OFFSET: 0x008632D0
// FUNCTION: fn_10907
void UITransBalloonText::Resize(int width, int height) {
  this->UIWindow::Resize(width, height);
  this->m_rectangle.width = this->geometry.width;
  this->m_rectangle.height = this->geometry.height;
}

// OFFSET: 0x0085AA10
// FUNCTION: fn_10781
void UITransBalloonText::Move(int x, int y) {
  this->UIWindow::Move(x, y);
  this->m_rectangle.x = this->geometry.x;
  this->m_rectangle.y = this->geometry.y;
}

// OFFSET: 0x00858F00
// FUNCTION: fn_10770
bool UITransBalloonText::GetTransBoxInfo(void* output) {
  std::memcpy(output, &this->m_rectangle, sizeof(this->m_rectangle));
  return true;
}

// OFFSET: 0x0085AFB0
// FUNCTION: fn_10790
void UITransBalloonText::OnCreate(int, int) {
  constexpr std::uint32_t defaultBackgroundColor = 0x66000000u;
  this->m_rectangle.x = this->geometry.x;
  this->m_rectangle.y = this->geometry.y;
  this->m_rectangle.width = this->geometry.width;
  this->m_rectangle.height = this->geometry.height;
  this->m_rectangle.borderStyle = 0;
  this->m_rectangle.color = defaultBackgroundColor;
  this->m_rectangle.flags = 0;
  this->m_fontMode = TEXT_FONT_STYLE_DEFAULT;
}

// OFFSET: 0x008697E0
// FUNCTION: fn_10970
void UITransBalloonText::SetBackground(std::uint32_t color) {
  this->m_rectangle.color = color;
}

// OFFSET: 0x0085E080
// FUNCTION: fn_10823
void UITransBalloonText::Paint() {
  constexpr int horizontalTextPadding = 6;
  constexpr int topTextPadding = 4;
  constexpr int lineSpacing = 4;
  if (this->m_lines.empty()) {
    return;
  }

  this->ClearSurface(0xFFFF00FF);
  this->DrawRoundedOutline(0, 0, this->geometry.width, this->geometry.height, this->m_borderColor);
  std::uint32_t color = this->m_textColor;
  int y = topTextPadding;
  int height = this->m_fontHeight;
  int family = TEXT_FONT_FAMILY_DEFAULT;
  const std::int16_t mode = this->m_fontMode;
  if (mode != TEXT_FONT_STYLE_DEFAULT) {
    height = 12;
  }
  if (mode == TEXT_FONT_STYLE_RIX_LOVEANGEL) {
    family = TEXT_FONT_FAMILY_RIX_LOVEANGEL;
  } else if (mode == TEXT_FONT_STYLE_RIX_SQUIRREL) {
    family = TEXT_FONT_FAMILY_RIX_SQUIRREL;
  } else if (mode == TEXT_FONT_STYLE_RIX_NHCGOGO) {
    family = TEXT_FONT_FAMILY_RIX_NHCGOGO;
  } else if (mode == TEXT_FONT_STYLE_RIX_DIARY) {
    family = TEXT_FONT_FAMILY_RIX_DIARY;
  } else if (mode == TEXT_FONT_STYLE_RIX_MINI_HEART) {
    family = TEXT_FONT_FAMILY_RIX_MINI_HEART;
  } else if (mode == TEXT_FONT_STYLE_RIX_FRESHMAN) {
    family = TEXT_FONT_FAMILY_RIX_FRESHMAN;
  } else if (mode == TEXT_FONT_STYLE_RIX_KID) {
    family = TEXT_FONT_FAMILY_RIX_KID;
  } else if (mode == TEXT_FONT_STYLE_RIX_MAGIC) {
    family = TEXT_FONT_FAMILY_RIX_MAGIC;
  } else if (mode == TEXT_FONT_STYLE_RIX_JJANGU) {
    family = TEXT_FONT_FAMILY_RIX_JJANGU;
  }

  for (std::size_t index = 0; index < this->m_lines.size(); ++index) {
    color = index < this->m_lineColors.size() && this->m_lineColors[index] != 0 ? this->m_lineColors[index] : this->m_textColor;

    if (this->m_richText != 0) {
      this->DrawColoredText(horizontalTextPadding, y, this->m_lines[index].c_str(), 0, color, family, height, true);
    } else {
      this->DrawShadowedText(horizontalTextPadding, y, this->m_lines[index].c_str(), 0, color, this->m_outlineColor, family, height, 0);
    }

    y += this->TextHeight(this->m_lines[index].c_str(), 0, TEXT_FONT_FAMILY_DEFAULT, this->m_fontHeight, 0, 0) + lineSpacing;
  }
}

// OFFSET: 0x0085CBA0
// FUNCTION: fn_10805
void UIColorTransBalloonText::Paint() {
  constexpr int horizontalTextPadding = 6;
  constexpr int topTextPadding = 4;
  this->ClearSurface(0xFFFF00FF);
  std::uint32_t color = 0xFFFFFF;
  this->DrawColoredText(horizontalTextPadding, topTextPadding, this->m_lines[0].c_str(), 0, color, TEXT_FONT_FAMILY_DEFAULT, 12, false);
}

// OFFSET: 0x0085B010
// FUNCTION: fn_10792
void UIAchBalloonText::Paint() {
  this->ClearSurface(0xFFFF00FF);
  if (this->m_lines.empty()) {
    return;
  }

  constexpr int lineSpacing = 4;
  const int count = static_cast<int>(this->m_lines.size());
  const std::string& first = this->m_lines.front();
  const int textHeight =
    this->TextHeight(first.c_str(), static_cast<unsigned>(first.size()), this->m_fontFamily, this->m_fontHeight, 1, 0
    );
  const int top = (this->geometry.height - (textHeight + lineSpacing) * count + lineSpacing) / 2;

  for (int index = 0; index < count; ++index) {
    const std::string& line = this->m_lines[index];
    const int width = this->TextWidth(line.c_str(), static_cast<unsigned>(line.size()), this->m_fontFamily, this->m_fontHeight, 1, 0
    );
    int y;
    if (index == 0) {
      y = top;
    } else {
      y = top - lineSpacing + (textHeight + lineSpacing) * index;
    }
    this->DrawShadowedText(
      (this->geometry.width - width) / 2, y, this->m_lines[index].c_str(), 0, this->m_textColor, this->m_outlineColor, this->m_fontFamily, this->m_fontHeight, 1
    );
  }
}
