#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Items/UIItemStoreComboBox.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIWindow.h"

#include <cstdio>
#include <string>

template <>
// OFFSET: 0x0086F690
// FUNCTION: fn_49419
inline std::map<int, ExtendedListLine>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x0086D530
// FUNCTION: fn_11047
UIItemStoreComboBox::UIItemStoreComboBox()
    : UIComboBoxEx(), pink(false) {
}

// OFFSET: 0x00886200
// FUNCTION: fn_11325
void UIItemStoreComboBoxWnd::OnCreate(int, int) {
  std::string path = "유저인터페이스\\basic_interface\\";
  const char* pressed = this->pink != 1 ? "combo_btn_b" : "combo_btn_pink_b";
  const char* disabled = this->pink != 1 ? "combo_btn_c" : "combo_btn_pink_c";

  this->button = new UIBitmapButton();
  this->button->SetBitmap((path + "combo_btn_a" + ".bmp").c_str(), 0, 0);
  this->button->SetBitmap((path + pressed + ".bmp").c_str(), 1, 0);
  this->button->SetBitmap((path + disabled + ".bmp").c_str(), 2, 0);
  this->button->SetSize(this->button->BitmapWidth(), this->button->BitmapHeight());
  this->button->Move(this->geometry.width - this->button->BitmapWidth(), this->geometry.height - this->button->BitmapHeight());
  this->button->SetId(ID_OPEN_MEMBER_POS_COMBO);
  this->AddChild(this->button);

  UIItemStoreComboBox* items = new UIItemStoreComboBox();
  this->list = items;
  items->pink = this->pink != 0;
  this->list->SetSize(62, 45);
  this->list->Move(0, 0);
  this->list->Show(WINDOW_HIDDEN);
  this->AddChild(this->list);

  {
    char text[12] = {};
    std::sprintf(text, "(NO SELECT)");
    this->label = new UIStaticText();
    this->label->SetSize(this->geometry.width - this->button->BitmapWidth(), this->button->BitmapHeight());
    this->label->SetText(text, 0);
    this->label->Move(2, 3);
    this->label->shadow = 1;
    this->AddChild(this->label);
  }
}

// OFFSET: 0x0086D590
// FUNCTION: fn_11048
UIItemStoreComboBoxWnd::UIItemStoreComboBoxWnd() : UIComboBoxDefWnd(), pink(0) {
}

// OFFSET: 0x00870C40
// FUNCTION: fn_51267
UIItemStoreComboBox::~UIItemStoreComboBox() = default;

// OFFSET: 0x00870CE0
// FUNCTION: fn_51355
UIItemStoreComboBoxWnd::~UIItemStoreComboBoxWnd() = default;
