#include "UI/Dialogs/UIChooseWnd.h"
#include "UI/AdventureGuide/UIAdventureGuide.h"

// OFFSET: 0x008CA740
// FUNCTION: fn_11995
UIChooseWnd::~UIChooseWnd() {
  this->m_items.clear();
}

// OFFSET: 0x008C74C0
// FUNCTION: fn_11932
UIChooseWnd::UIChooseWnd()
    : UIFrameWnd(0), m_list(nullptr), m_okButton(nullptr), m_cancelButton(nullptr) {
  this->m_lastItemIndex = -1;
  this->m_placement = nullptr;
}

// OFFSET: 0x009D8E30
// FUNCTION: fn_14272
CUIAdventureGuide::CUIAdventureGuide()
    : background(nullptr), titleBar(nullptr), characterInfo(nullptr), titleText(nullptr), intro(nullptr), quest(nullptr), monster(nullptr), item(nullptr),
      tabs(nullptr) {
}

// OFFSET: 0x009D9080
// FUNCTION: fn_14275
AdventureGuide::CUIItem::CUIItem()
    : CUIPage(), itemList(nullptr), findButton(nullptr), navigationButton(nullptr), navigationTarget(), location(-1) {
}

// OFFSET: 0x009D9220
// FUNCTION: fn_14277
AdventureGuide::CUIMonster::CUIMonster() : CUIPage(), monsterList(nullptr), navigationButton(nullptr), navigationTarget() {
}

// OFFSET: 0x009D9360
// FUNCTION: fn_14279
AdventureGuide::CUIQuest::CUIQuest() : CUIPage(), questList(nullptr), findButton(nullptr), navigationButton(nullptr), navigationTarget() {
}
