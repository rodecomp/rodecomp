#ifndef RAGNAROK_SOURCE_UI_CASHEMOTION_UICASHEMOTIONSPRBTN_H
#define RAGNAROK_SOURCE_UI_CASHEMOTION_UICASHEMOTIONSPRBTN_H

#include "UI/Buttons/UISpriteButton.h"

class UICashEmotionSprBtn : public UISpriteButton2 {
  friend class UICashEmotionPiece;

public:
  UICashEmotionSprBtn(UIWindow* target);

  // OFFSET: 0x007CC8D0
  // FUNCTION: fn_51367
  ~UICashEmotionSprBtn() override {
  }

  void Paint() override;
  void OnMouseHover(int x, int y) override;

  void SetSelected(bool selected);

protected:
  void PaintSelected();

  /* 0118 */ bool m_selected;
};

#endif
