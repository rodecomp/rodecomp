#include "UI/Edit/UIEditCtrl.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Buttons/UINaviLinkButton.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Window/UIEnums.h"

// OFFSET: 0x00861AB0
// FUNCTION: fn_10902
void UIEditCtrl3::UpdateScrollBar() {
  const int visible = this->geometry.height / this->lineHeight;
  const int total = this->lineCount;
  int maximum = total - visible;
  if (maximum == 1 && this->firstVisibleLine == 0) {
    this->scrollEnabled = false;
    maximum = 0;
  } else {
    if (maximum < 0) {
      maximum = 0;
    }
    this->scrollEnabled = maximum > 0;
  }

  if (maximum > 0) {
    this->scrollBar->SetRange(maximum, visible, total);
    this->scrollBar->SetPosition(this->firstVisibleLine);
  } else {
    this->scrollBar->SetRange(0, visible, total);
    this->firstVisibleLine = 0;
  }

  this->scrollBar->Invalidate();
}
