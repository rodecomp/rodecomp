#include "UI/Text/UICharInfoBalloonText.h"
#include "UI/Text/ColoredText.h"

// OFFSET: 0x0092BCE0
// FUNCTION: fn_12661
void UICharInfoBalloonText::Paint() {
  this->ClearSurface(0xFFFF00FF);

  int y = 6;
  for (unsigned int i = 0; i < this->m_lines.size(); ++i) {
    const unsigned int rightColumn = i & 1;
    int x = 6;
    if (rightColumn) {
      x = 50;
    }
    this->DrawShadowedText(x, y, this->m_lines[i].c_str(), 0, this->m_textColor, this->m_outlineColor, TEXT_FONT_FAMILY_DEFAULT, this->m_fontHeight, 0);
    if (rightColumn) {
      y += this->TextHeight(this->m_lines[i].c_str(), 0, TEXT_FONT_FAMILY_DEFAULT, this->m_fontHeight, 0, 0) + 4;
    }
  }
}

// OFFSET: 0x00914000
// FUNCTION: fn_51312
UICharInfoBalloonText::~UICharInfoBalloonText() = default;

