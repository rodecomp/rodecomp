#include "UI/SelectPackageItemBox/UIPackageBoxNameList.h"
#include "UI/SelectPackageItemBox/SelectPackageItemBox.h"

// OFFSET: 0x0086E0C0
// FUNCTION: fn_11064
UIPackageBoxNameList::UIPackageBoxNameList() : UIListBox() {
}

// OFFSET: 0x00A6F3F0
// FUNCTION: fn_16771
SelectPackageItemBox::CUIItemInfo::CUIItemInfo() : image(nullptr), gameItem(nullptr), nameText(nullptr) {
}

// OFFSET: 0x00A6F580
// FUNCTION: fn_16773
SelectPackageItemBox::CUITabInfo::CUITabInfo() : nameText(nullptr) {
}

// OFFSET: 0x00A6F470
// FUNCTION: fn_16772
CUISelectPackageItemBox::CUISelectPackageItemBox()
    : title(nullptr), tabList(nullptr), itemList(nullptr), okButton(nullptr), cancelButton(nullptr), sourceIndex(-1), packageId(0) {
}
