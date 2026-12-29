#include "UI/Text/UIStaticTextControl.h"

// OFFSET: 0x009F0E50
// FUNCTION: fn_14680
void CUIStaticText::SetText(std::string_view value) {
  this->text.assign(value.data(), value.size());
  this->UpdateText();
}

