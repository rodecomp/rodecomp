#include "UI/Text/UICharInfoBalloonText.h"
#include "UI/Text/UINameBalloonText.h"
#include "UI/Text/ColoredText.h"

// OFFSET: 0x0092BCE0
// FUNCTION: fn_12661
void UICharInfoBalloonText::Paint() {
  constexpr int topTextPadding = 6;
  constexpr int leftColumnX = 6;
  constexpr int rightColumnX = 50;
  constexpr int rowSpacing = 4;
  this->ClearSurface(0xFFFF00FF);

  int y = topTextPadding;
  for (unsigned int i = 0; i < this->m_lines.size(); ++i) {
    const unsigned int rightColumn = i & 1;
    int x = leftColumnX;
    if (rightColumn) {
      x = rightColumnX;
    }
    this->DrawShadowedText(x, y, this->m_lines[i].c_str(), 0, this->m_textColor, this->m_outlineColor, TEXT_FONT_FAMILY_DEFAULT, this->m_fontHeight, 0);
    if (rightColumn) {
      y += this->TextHeight(this->m_lines[i].c_str(), 0, TEXT_FONT_FAMILY_DEFAULT, this->m_fontHeight, 0, 0) + rowSpacing;
    }
  }
}

// OFFSET: 0x00914000
// FUNCTION: fn_51312
UICharInfoBalloonText::~UICharInfoBalloonText() = default;

// OFFSET: 0x0084FED0
// FUNCTION: fn_10668
UINameBalloonText::UINameBalloonText() : UIBalloonText(), monsterType(MONSTER_BALLOON_NO_ICON), framed(0) {
  this->m_textColor = 0xFFFFFF;
  this->m_outlineColor = 0;
  this->nameWidth = 0;
  this->textFlags = 0;
}

