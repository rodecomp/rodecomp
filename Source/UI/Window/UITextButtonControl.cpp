#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Render/Text/FontCache.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Window/UIControl.h"

#include <string>
#include <windows.h>

// OFFSET: 0x009EC430
// FUNCTION: fn_14559
CUITextButton::CUITextButton()
    : CUIButton(), text(), displayText(), fullText(), fitText(false), orientation(0), horizontalAlign(0), verticalAlign(0), fontIndex(0), fontHeight(12),
      bold(0), textColors(), disabledTextColor(0x808080), shadow(0), shadowColor(0xFFFFFF), outline(0), outlineColor(0xFFFFFF), textX(0), textY(0),
      tooltipText() {
  this->textColors[0] = 0;
  this->textColors[1] = 0;
  this->textColors[2] = 0;
}

// OFFSET: 0x009EC930
// FUNCTION: fn_14561
void CUITextButton::ResizeToText(int) {
  if (this->orientation == 1) {
    const int height = this->VerticalTextHeight(this->displayText.c_str(), 0, this->fontIndex, this->fontHeight, this->bold
    );
    this->Resize(this->geometry.width, height);
    if (this->verticalAlign == TA_TOP) {
      this->textY = 0;
    } else if (this->verticalAlign == TA_CENTER) {
      this->textY = (this->geometry.height - height) / 2;
    } else if (this->verticalAlign == TA_BOTTOM) {
      this->textY = this->geometry.height - height;
    }
  } else {
    const int width = this->TextWidth(this->displayText.c_str(), 0, this->fontIndex, this->fontHeight, this->bold, 0
    );
    this->Resize(width, this->geometry.height);
    if (this->horizontalAlign == TA_LEFT) {
      this->textX = 0;
    } else if (this->horizontalAlign == TA_CENTER) {
      this->textX = (this->geometry.width - width) / 2;
    } else if (this->horizontalAlign == TA_RIGHT) {
      this->textX = this->geometry.width - width;
    }
  }
}

// OFFSET: 0x009ECA30
// FUNCTION: fn_14562
void CUITextButton::DrawLabel() {
  if (this->displayText.size() == 0) {
    return;
  }

  if (this->orientation == 1) {
    this->DrawVerticalLabel();
    return;
  }

  if (this->disabled) {
    this->DrawTextAt(this->textX, this->textY, this->displayText.c_str(), 0, this->fontIndex, this->fontHeight,
      this->disabledTextColor, this->bold, 0
    );
    return;
  }

  if (this->state == BUTTON_STATE_HOVER) {
    if (this->shadow) {
      this->DrawTextAt(this->textX, this->textY, this->displayText.c_str(), 0, this->fontIndex, this->fontHeight,
        this->shadowColor, this->bold, 0
      );
    }
    if (this->outline) {
      this->DrawOutlinedText(
        this->textX + 1, this->textY + 1, this->displayText.c_str(), 0, this->textColors[this->state], this->outlineColor, this->fontIndex,
        this->fontHeight, this->bold, 0
      );
      return;
    }
    this->DrawTextAt(this->textX + 1, this->textY + 1, this->displayText.c_str(), 0, this->fontIndex,
      this->fontHeight, this->textColors[this->state], this->bold, 0
    );
    return;
  }

  if (this->shadow) {
    this->DrawTextAt(this->textX + 1, this->textY + 1, this->displayText.c_str(), 0, this->fontIndex,
      this->fontHeight, this->shadowColor, this->bold, 0
    );
  }
  if (this->outline) {
    this->DrawOutlinedText(
      this->textX, this->textY, this->displayText.c_str(), 0, this->textColors[this->state], this->outlineColor, this->fontIndex,
      this->fontHeight, this->bold, 0
    );
    return;
  }
  this->DrawTextAt(this->textX, this->textY, this->displayText.c_str(), 0, this->fontIndex, this->fontHeight,
    this->textColors[this->state], this->bold, 0
  );
}

// OFFSET: 0x009ECCD0
// FUNCTION: fn_14563
void CUITextButton::DrawVerticalLabel() {
  if (this->disabled) {
    this->DrawVerticalText(this->textX, this->textY, this->displayText.c_str(), 0, this->fontIndex, this->fontHeight, this->disabledTextColor, this->bold);
    return;
  }

  if (this->state == BUTTON_STATE_HOVER) {
    if (this->shadow) {
      this->DrawVerticalText(this->textX + 1, this->textY + 1, this->displayText.c_str(), 0, this->fontIndex, this->fontHeight, this->shadowColor, this->bold);
    }
    if (this->outline) {
      this->DrawVerticalOutlinedText(
        this->textX, this->textY, this->displayText.c_str(), 0, this->textColors[this->state], this->outlineColor, this->fontIndex, this->fontHeight, this->bold
      );
      return;
    }
    this->DrawVerticalText(
      this->textX, this->textY, this->displayText.c_str(), 0, this->fontIndex, this->fontHeight, this->textColors[this->state], this->bold
    );
    return;
  }

  if (this->shadow) {
    this->DrawVerticalText(this->textX, this->textY, this->displayText.c_str(), 0, this->fontIndex, this->fontHeight, this->shadowColor, this->bold);
  }
  if (this->outline) {
    this->DrawVerticalOutlinedText(
      this->textX + 1, this->textY + 1, this->displayText.c_str(), 0, this->textColors[this->state], this->outlineColor, this->fontIndex, this->fontHeight,
      this->bold
    );
    return;
  }
  this->DrawVerticalText(
    this->textX + 1, this->textY + 1, this->displayText.c_str(), 0, this->fontIndex, this->fontHeight, this->textColors[this->state], this->bold
  );
}

// OFFSET: 0x009ECF40
// FUNCTION: fn_14564
void CUITextButton::Paint() {
  this->ClearSurface(0xFFFF00FF);
  this->DrawLabel();
}

// OFFSET: 0x009ECF60
// FUNCTION: fn_14565
void CUITextButton::OnMouseHover(int, int) {
  if (this->tooltipText.size() > 0) {
    int screenX = 0;
    int screenY = -20;
    this->ToScreen(screenX, screenY);
    g_modeMgr.currentMode->ShowTooltip(this->tooltipText.c_str(), screenX, screenY, 0xFFFFFFFFu, 0, 1);
  } else {
    int screenX = -6;
    int screenY = -4;
    this->ToScreen(screenX, screenY);
    g_modeMgr.currentMode->ShowTooltip(this->fullText.c_str(), screenX, screenY, 0xFFFFFFFFu, 0, 1);
  }
}

// OFFSET: 0x009ED010
// FUNCTION: fn_14566
void CUITextButton::UpdateText() {
  if (this->fitText) {
    if (this->orientation == 1) {
      this->displayText = this->FitVerticalDisplayText(this->geometry.height, this->text.c_str(), this->fontIndex, this->fontHeight, this->bold);
    } else {
      this->displayText = this->FitDisplayText(this->geometry.width, this->text.c_str(), this->fontIndex, this->fontHeight, this->bold);
    }
    if (this->displayText != this->text) {
      this->fullText = this->text;
    }
  } else {
    this->displayText = this->text;
    this->fullText.clear();
  }

  SIZE size;
  if (this->orientation == 1) {
    size = this->VerticalTextSize(this->displayText.c_str(), 0, this->fontIndex, this->fontHeight, this->bold, 0);
  } else {
    size = this->TextSize(this->displayText.c_str(), 0, this->fontIndex, this->fontHeight, this->bold, 0);
  }

  if (this->horizontalAlign == TA_LEFT) {
    this->textX = 0;
  } else if (this->horizontalAlign == TA_CENTER) {
    this->textX = (this->geometry.width - size.cx) / 2;
  } else if (this->horizontalAlign == TA_RIGHT) {
    this->textX = this->geometry.width - size.cx;
  }

  if (this->verticalAlign == TA_TOP) {
    this->textY = 0;
  } else if (this->verticalAlign == TA_CENTER) {
    this->textY = (this->geometry.height - size.cy) / 2;
  } else if (this->verticalAlign == TA_BOTTOM) {
    this->textY = this->geometry.height - size.cy;
  }

  this->Invalidate();
}

// OFFSET: 0x009ED2E0
// FUNCTION: fn_14567
void CUITextButton::SetAlign(int horizontal, int vertical) {
  this->horizontalAlign = horizontal;
  this->verticalAlign = vertical;
  this->UpdateText();
}

// OFFSET: 0x009ED300
// FUNCTION: fn_14568
void CUITextButton::SetOrientation(int value) {
  this->orientation = value;
  this->UpdateText();
}

// OFFSET: 0x009ED320
// FUNCTION: fn_14569
void CUITextButton::SetFitText(bool enabled) {
  this->fitText = enabled;
  this->UpdateText();
}

// OFFSET: 0x009ED340
// FUNCTION: fn_14570
void CUITextButton::SetBold(unsigned char enabled) {
  this->bold = enabled;
  this->UpdateText();
}

// OFFSET: 0x009ED360
// FUNCTION: fn_14571
void CUITextButton::SetTextColors(std::uint32_t normal, std::uint32_t hover, std::uint32_t pressed, std::uint32_t disabled) {
  this->textColors[BUTTON_STATE_NORMAL] = normal;
  this->textColors[BUTTON_STATE_HOVER] = hover;
  this->textColors[BUTTON_STATE_PRESSED] = pressed;
  this->disabledTextColor = disabled;
  this->Invalidate();
}

// OFFSET: 0x009ED3E0
// FUNCTION: fn_14572
void CUITextButton::SetFontHeight(int height) {
  this->fontHeight = height;
  this->UpdateText();
}

// OFFSET: 0x009ED400
// FUNCTION: fn_14573
void CUITextButton::SetFont(const std::string& name) {
  this->fontIndex = FallbackFontIndex(name);
  this->UpdateText();
}

// OFFSET: 0x009ED430
// FUNCTION: fn_14574
void CUITextButton::SetOutline(bool enabled, std::uint32_t color) {
  this->outline = enabled;
  this->outlineColor = color;
}

// OFFSET: 0x009ED450
// FUNCTION: fn_14575
void CUITextButton::SetShadow(bool enabled, std::uint32_t color) {
  this->shadow = enabled;
  this->shadowColor = color;
}

// OFFSET: 0x009ED470
// FUNCTION: fn_14576
void CUITextButton::SetText(const std::string& value) {
  this->text = value;
  this->UpdateText();
}
