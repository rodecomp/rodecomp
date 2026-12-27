#include "UI/Items/UIItemMoveInfo.h"
#include "UI/Items/UIEquipmentPropertiesWnd.h"

// OFFSET: 0x0086D4D0
// FUNCTION: fn_11046
UIItemMoveInfo::UIItemMoveInfo()
    : UITextButton(), m_item() {
}

// OFFSET: 0x00A0EAF0
// FUNCTION: fn_15151
CUIEquipmentPropertiesWnd::CUIEquipmentPropertiesWnd()
    : titleBar(nullptr), list(nullptr), tabs(nullptr), resizer(nullptr), currentTab(-1) {
}

// OFFSET: 0x00A0EBF0
// FUNCTION: fn_15152
EquipmentPropertiesWnd::CUIItemEquipmentPropertiesLine::CUIItemEquipmentPropertiesLine()
    : CUIListItem(), labelText(nullptr), valueText(nullptr), evenRowColor(0), oddRowColor(0) {
}

