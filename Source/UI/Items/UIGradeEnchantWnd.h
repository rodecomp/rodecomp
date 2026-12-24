#ifndef RAGNAROK_SOURCE_UI_ITEMS_UIGRADEENCHANTWND_H
#define RAGNAROK_SOURCE_UI_ITEMS_UIGRADEENCHANTWND_H

#include "Contents/Items/ItemInfo.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Window/UIFrameWnd.h"
#include "Resource/MSGSTRINGID.h"

#include <cstddef>
#include <cstdint>
#include <vector>

enum GradeEnchantButtonId : int {
  GRADEENCHANT_BUTTON_PROBABILITY = 510,
};

enum GradeEnchantState : int {
  GRADEENCHANT_STATE_EMPTY = 0,
  GRADEENCHANT_STATE_READY = 1,
  GRADEENCHANT_STATE_RESULT = 2,
};

#pragma pack(push, 1)
struct GradeEnchantMaterial {
  /* 0000 */ std::uint32_t itemId;
  /* 0004 */ std::int32_t amount;
  /* 0008 */ std::int32_t zeny;
  /* 000C */ std::int32_t downgradeAmount;
  /* 0010 */ unsigned char breakOnFailure;
};
#pragma pack(pop)

struct GradeEnchantInfo {
  /* 0000 */ std::int32_t blessingItemId;
  /* 0004 */ std::int32_t blessingStepAmount;
  /* 0008 */ std::int32_t maxBlessingSteps;
  /* 000C */ std::int32_t bonusPerStep;
};

struct GradeEnchantOption {
  /* 0000 */ std::int32_t option;
  /* 0004 */ std::int32_t count;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(GradeEnchantMaterial) == 17);
static_assert(sizeof(GradeEnchantInfo) == 16);
#endif

class UIGradeEnchant_BtnStart : public UIBitmapButton {
public:
  UIGradeEnchant_BtnStart();
  ~UIGradeEnchant_BtnStart() override;
  void InitializeBitmaps();
  void Paint() override;
  void Enable(unsigned char value) override;
};

class UIGradeEnchant_BtnEnhancedUp : public UIBitmapButton {
public:
  UIGradeEnchant_BtnEnhancedUp();
  ~UIGradeEnchant_BtnEnhancedUp() override;
  void InitializeBitmaps();
  void Paint() override;
  void OnMouseHover(int x, int y) override;
  void Enable(unsigned char value) override;

  /* 0120 */ int tooltipValue;
  /* 0124 */ unsigned char tooltipEnabled;
};

class UIGradeEnchant_BtnEnhancedDown : public UIBitmapButton {
public:
  UIGradeEnchant_BtnEnhancedDown();
  ~UIGradeEnchant_BtnEnhancedDown() override;
  void InitializeBitmaps();
  void Paint() override;
  void Enable(unsigned char value) override;
};

class UIGradeEnchantWnd : public UIFrameWnd {
public:
  UIGradeEnchantWnd();
  ~UIGradeEnchantWnd() override;
  void DragAndDrop(int x, int y, std::intptr_t value) override;
  void OnCreate(int width, int height) override;
  void OnProcess() override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnLBtnDblClk(int x, int y) override;
  void OnMouseHover(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  void OnRBtnDown(int x, int y) override;
  void OnRBtnUp(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void ResetItem();
  int SelectedMaterialZeny();
  int MaterialRowAt(int x, int y);
  int SuccessRate();
  void UpdateEnchantMessages();
  void ShowResultMessage();
  void SetEnchantInfo(
    short index, int successRate, int materialCount, GradeEnchantInfo info, int enchantOption, int enchantOptionCount, const GradeEnchantMaterial* materials
  );
  void SetResult(int state, int result);

  /* 00B4 */ UIGradeEnchant_BtnStart* startButton;
  /* 00B8 */ UIGradeEnchant_BtnEnhancedUp* enhancedUpButton;
  /* 00BC */ UIGradeEnchant_BtnEnhancedDown* enhancedDownButton;
  /* 00C0 */ int state;
  /* 00C4 */ int result;
  /* 00C8 */ std::uint32_t itemFrameInterval;
  /* 00CC */ std::uint32_t wheelFrameInterval;
  /* 00D0 */ std::uint32_t stateTick;
  /* 00D4 */ std::uint32_t wheelTick;
  /* 00D8 */ int itemFrame;
  /* 00DC */ int wheelFrame;
  /* 00E0 */ std::uint32_t resultTick;
  /* 00E4 */ int selectedMaterial;
  /* 00E8 */ int hoverMaterial;
  /* 00EC */ std::vector<GradeEnchantMaterial> materials;
  /* 00F8 */ GradeEnchantInfo info;
  /* 0108 */ GradeEnchantOption enchantOption;
  /* 0110 */ unsigned char protect;
  /* 0111 */ unsigned char unknown_0111;
  /* 0114 */ int blessingAmount;
  /* 0118 */ int baseSuccessRate;
  /* 011C */ std::vector<MSGSTRINGID> messageIds;
  /* 0128 */ ITEM_INFO item;
  /* 0220 */ unsigned char requestPending;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(UIGradeEnchantWnd, unknown_0111) == 0x111);
#endif

#endif
