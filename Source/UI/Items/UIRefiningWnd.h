#ifndef RAGNAROK_SOURCE_UI_ITEMS_UIREFININGWND_H
#define RAGNAROK_SOURCE_UI_ITEMS_UIREFININGWND_H

#include "Contents/Items/ItemInfo.h"

#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Window/UIFrameWnd.h"

#include <cstdint>
#include <string>
#include <vector>

extern const char g_gradeBLiteral[];

enum RefiningState : int {
  REFINING_STATE_WAIT = 0,
  REFINING_STATE_READY = 1,
  REFINING_STATE_PROCESS = 2,
  REFINING_STATE_SUCCESS = 3,
  REFINING_STATE_FAIL = 4,
  REFINING_STATE_DOWNGRADE = 5,
  REFINING_STATE_FAIL2 = 6,
};

enum RefiningButtonId : int {
  REFINING_BUTTON_PROBABILITY = 510,
  REFINING_BUTTON_RETURN = 519,
  REFINING_BUTTON_AGAIN = 520,
};

#pragma pack(push, 1)
struct RefiningMaterial {
  /* 0000 */ int itemId;
  /* 0004 */ unsigned char successRate;
  /* 0005 */ std::uint32_t cost;
};
#pragma pack(pop)

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(RefiningMaterial) == 9);
#endif

class UIRefining_BtnAgain : public UIBitmapButton {
public:
  UIRefining_BtnAgain();
  ~UIRefining_BtnAgain() override;
  void Paint() override;
  void Enable(unsigned char value) override;
  void SetSuccess(unsigned char value);
  void UpdateBitmaps();

  /* 0120 */ int cost;
  /* 0124 */ unsigned char success;
  /* 0125 */ unsigned char remainingCount;
};

class UIRefining_BtnRefining : public UIBitmapButton {
public:
  UIRefining_BtnRefining();
  ~UIRefining_BtnRefining() override;
  void InitializeBitmaps();
  void Paint() override;
  void Enable(unsigned char value) override;

  /* 0120 */ int cost;
};

class UIRefining_BtnReturn : public UIBitmapButton {
public:
  UIRefining_BtnReturn();
  ~UIRefining_BtnReturn() override;
  void Paint() override;
  void SetHighlighted(unsigned char value);
  void UpdateBitmaps();

  /* 0120 */ unsigned char highlighted;
};

struct RefiningNoticeText {
  // INLINED
  RefiningNoticeText() : highlight(0) {}

  /* 0000 */ std::string text;
  /* 0018 */ unsigned char highlight;
};

class UIRefining_Notice : public UIStaticText {
public:
  // OFFSET: 0x007F4B90
  // FUNCTION: fn_46539
  UIRefining_Notice() : UIStaticText(), expireTick(0), autoShown(0), highlight(0) {}
  ~UIRefining_Notice() override;
  void OnProcess() override;
  void Paint() override;
  __declspec(noinline) void SetNotice(const char* value, int duration, unsigned char highlight);
  void SetNoticeInline(const char* value, int duration, unsigned char highlight);

  /* 00D8 */ RefiningNoticeText saved;
  /* 00F4 */ std::uint32_t expireTick;
  /* 00F8 */ unsigned char autoShown;
  /* 00F9 */ unsigned char highlight;
};

class UIRefiningWnd : public UIFrameWnd {
public:
  UIRefiningWnd();
  ~UIRefiningWnd() override;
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
  int SlotAt(int x, int y);
  void Reset();
  std::uint32_t SelectedMaterialValue();
  int SelectedMaterialSuccessRate();
  void ApplyResult();
  void SetState(int state, int result);
  void ApplyItem(int id, int count, const RefiningMaterial* materials, int catalystCount);

  /* 00B4 */ UIRefining_BtnRefining* refiningButton;
  /* 00B8 */ UIRefining_BtnReturn* returnButton;
  /* 00BC */ UIRefining_BtnAgain* againButton;
  /* 00C0 */ UIButton* cancelButton;
  /* 00C4 */ UIRefining_Notice* notice;
  /* 00C8 */ int state;
  /* 00CC */ int result;
  /* 00D0 */ int frameInterval;
  /* 00D4 */ std::uint32_t stateTick;
  /* 00D8 */ int frame;
  /* 00DC */ int selectedMaterial;
  /* 00E0 */ std::vector<RefiningMaterial> materials;
  /* 00EC */ unsigned char catalystEnabled;
  /* 00F0 */ int catalystItemId;
  /* 00F4 */ int catalystCount;
  /* 00F8 */ ITEM_INFO item;
  /* 01F0 */ unsigned char requestPending;
  /* 01F4 */ std::vector<RefiningMaterial> nextMaterials;
  /* 0200 */ int nextCatalystCount;
  /* 0208 */ ITEM_INFO nextItem;
};

#endif
