#include "UI/Window/UIControl.h"
#include "UI/Buttons/UIRadioButton.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/Obfuscate.h"

#include <functional>
#include <string>

// OFFSET: 0x009E8430
// FUNCTION: fn_14492
CUICheckBox::CUICheckBox() : CUIImageButton(CUIImageButton::InlineInit), checked(false), onCheck() {
}

// OFFSET: 0x009E89B0
// FUNCTION: fn_14495
bool CUIRadioItem::IsChecked() {
  return this->radioButton->checked;
}

// OFFSET: 0x009E9120
// FUNCTION: fn_45737
void CUIRadioItem::SetChecked(bool checked, bool notify) {
  this->radioButton->SetChecked(checked, notify);
}

// OFFSET: 0x009E9160
// FUNCTION: fn_52329
void CUIRadioItem::SetButtonImages(const std::string& normal, const std::string& hover, const std::string& pressed, const std::string& disabled) {
  this->radioButton->SetImages(normal, hover, pressed, disabled);
}

// OFFSET: 0x009E90A0
// FUNCTION: fn_49260
__forceinline void CUIRadioItem::OnSelect(CUIRadioButton*) {
  if (this->parent) {
    for (UIWindow* child : this->parent->m_children) {
      CUIRadioItem* item = dynamic_cast<CUIRadioItem*>(child);
      if (item) {
        item->SetChecked(this == item, false);
      }
    }
  }
  if (this->onSelect) {
    this->onSelect(this);
  }
}

// OFFSET: 0x009E89C0
// FUNCTION: fn_45573
void CUIRadioItem::OnCreate(int width, int height) {
  this->radioButton = new CUIRadioButton(CUIRadioButton::CheckBoxInit);
  this->radioButton->SetSize(12, 12);
  this->radioButton->SetOnSelect([this](CUIRadioButton* button) { this->OnSelect(button); });
  CUIRadioButton* button = this->radioButton;
  button->disabled = 0;
  button->Invalidate();
  {
    // GLOBAL: gl_25961
    // GLOBAL: gl_25962
    // GLOBAL: gl_25963
    // GLOBAL: gl_25964
    this->radioButton->SetImages(
      std::string(OBFUSCATE_KEY_TEXT("유저인터페이스\\radiobtn_off.bmp", 0x2BAD156DE3E1F9D9ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\radiobtn_on.bmp", 0xF161095D0DE18F95ULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\radiobtn_off.bmp", 0xEDC74F6D13DF71EFULL)),
      std::string(OBFUSCATE_TEXT("유저인터페이스\\radiobtn_off.bmp", 0x758F1D0B4F7705B9ULL))
    );
  }
  this->SetChecked(true, false);
  this->AddChild(this->radioButton);
}
