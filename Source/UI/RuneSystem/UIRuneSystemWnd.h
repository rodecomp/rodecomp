#ifndef RAGNAROK_SOURCE_UI_RUNESYSTEM_UIRUNESYSTEMWND_H
#define RAGNAROK_SOURCE_UI_RUNESYSTEM_UIRUNESYSTEMWND_H

#include "Client/Input/InputCharset.h"
#include "Client/Session/Session.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIRadioBtn.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Window/UIFrameWnd.h"
#include "UI/Window/UIWindow.h"

#include <algorithm>
#include <bit>
#include <cstdlib>
#include <cstdint>
#include <format>
#include <string>
#include <timeapi.h>
#include <vector>

enum RuneSystemButtonId : int {
  RUNE_BUTTON_UNEQUIP = 344,
  RUNE_BUTTON_DECOMPOSE = 407,
  RUNE_BUTTON_GRADE = 509,
  RUNE_BUTTON_ACTIVATE = 572,
  RUNE_BUTTON_REWARD_1 = 590,
  RUNE_BUTTON_REWARD_2 = 591,
  RUNE_BUTTON_REWARD_3 = 592,
  RUNE_BUTTON_REWARD_4 = 593,
  RUNE_BUTTON_REWARD_5 = 594,
  RUNE_BUTTON_REWARD_6 = 595,
  RUNE_BUTTON_REWARD_7 = 596,
};

enum RuneSystemTab : std::uint32_t {
  RUNESYSTEM_TAB_RUNESET = 0,
  RUNESYSTEM_TAB_RUNE = 1,
  RUNESYSTEM_TAB_DECOMPOSE = 2,
};

class Decom_ItemInfo;
class RuneData;
class RuneSetData;

extern const int g_runeSetSlotX[6];
extern const int g_runeSetSlotY[6];

class UIRuneSetReWard : public UIBitmapButton {
public:
  UIRuneSetReWard();
  ~UIRuneSetReWard() override;

  void Paint() override;
  void OnMouseHover(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  void OnRBtnDown(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  /* 0120 */ int m_itemId;
  /* 0124 */ int m_state;
  /* 0128 */ std::string m_texts[3];
};

class UIRuneSystemTab : public UIWindow {
public:
  UIRuneSystemTab();
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  /* 007C */ int m_count;
  /* 0080 */ std::string m_bitmapFormat;
};

class UIEquipRuneSetWnd : public UIWindow {
public:
  UIEquipRuneSetWnd();
  ~UIEquipRuneSetWnd() override;

  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnLBtnDblClk(int x, int y) override;
  void OnMouseHover(int x, int y) override;
};

class UIRuneSystem_tagListWnd : public UIWindow {
public:
  UIRuneSystem_tagListWnd();
  ~UIRuneSystem_tagListWnd() override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  int TagIndexAt(int x) const;
  void OnMouseHover(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  /* 007C */ UIBitmapButton* m_leftButton;
  /* 0080 */ UIBitmapButton* m_rightButton;
  /* 0084 */ int m_firstTag;
  /* 0088 */ int m_visibleCount;
};

class UIRuneSetList : public UIScrollBar {
public:
  UIRuneSetList();
  ~UIRuneSetList() override;

  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnMouseHover(int x, int y) override;
  void OnWheel(int delta) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void DrawScrollBar(bool drawLine);
  void ScrollBy(int delta);
  void SetScrollPosition(int value);
  void Select(int index);
  void Create(int width, int height);
  void ResetSelection();
  __declspec(noinline) void DrawRuneIcon(int x, int y, const char* name, bool active);

  /* 00B4 */ int m_itemHeight;
  /* 00B8 */ int m_slotSpacing;
  /* 00BC */ int m_selected;
};

class UIRuneList : public UIRuneSetList {
public:
  UIRuneList();
  ~UIRuneList() override;

  void Paint() override;
  void OnMouseHover(int x, int y) override;
};

class UIDecomlist : public UIRuneSetList {
public:
  UIDecomlist();
  ~UIDecomlist() override;

  void Paint() override;
  void OnMouseHover(int x, int y) override;
};

struct RuneSetInfoLine {
  RuneSetInfoLine();
  RuneSetInfoLine(std::string value, std::uint32_t lineColor, bool lineBold, int lineX);
  ~RuneSetInfoLine() = default;

  /* 0000 */ std::string text;
  /* 0018 */ std::uint32_t color;
  /* 001C */ bool bold;
  /* 0020 */ int x;
};

class UIRuneSetinfoList : public UIRuneSetList {
public:
  UIRuneSetinfoList();
  ~UIRuneSetinfoList() override;

  void Paint() override;
  __declspec(noinline) void AddLine(std::string text, std::uint32_t color, bool bold);
  __declspec(noinline) void ClearLines();
  __forceinline void UpdateScroll();

  /* 00C0 */ std::vector<RuneSetInfoLine> m_lines;
};

class UIGage_Circle : public UIWindow {
public:
  __declspec(noinline) UIGage_Circle();

  void Paint() override;

  /* 007C */ int m_textY;
  /* 0080 */ int m_value;
  /* 0084 */ bool m_max;
  /* 0088 */ std::string m_emptyBitmap;
  /* 00A0 */ std::string m_fullBitmap;
  /* 00B8 */ std::string m_maxBitmap;
};

class UIRuneSystem_ActiveWnd : public UIWindow {
public:
  UIRuneSystem_ActiveWnd();
  ~UIRuneSystem_ActiveWnd() override;

  void Paint() override;
  void OnMouseHover(int x, int y) override;
  void OnRBtnDown(int x, int y) override;
  int HitTestItem(int x, int y);
  __declspec(noinline) void DrawCount(int x, int y, int count, int total, std::uint32_t color, int fontHeight);

  /* 007C */ int m_columns;
  /* 0080 */ int m_rows;
  /* 0084 */ int m_listId;
};

class UIRuneSystem_DecomItemWnd : public UIRuneSystem_ActiveWnd {
public:
  UIRuneSystem_DecomItemWnd();
  ~UIRuneSystem_DecomItemWnd() override;
  void Paint() override;
};

class UIRuneSystem_Decom_RadioBtn : public UIRadioBtn {
public:
  UIRuneSystem_Decom_RadioBtn();
  ~UIRuneSystem_Decom_RadioBtn() override;

  void Paint() override;

  // INLINED
  void SetBitmaps(std::string checked, std::string unchecked) {
    this->checkedBitmap = checked;
    this->uncheckedBitmap = unchecked;
    this->Invalidate();
  }

  // INLINED
  void SetDisabledBitmap(std::string bitmap) {
    this->m_disabledBitmap = bitmap;
    this->Invalidate();
  }

  /* 00F0 */ std::string m_disabledBitmap;
};

class UIRuneSet_Info : public UIWindow {
public:
  UIRuneSet_Info();
  ~UIRuneSet_Info() override;

  void OnCreate(int width, int height) override;
  void OnProcess() override;
  void Paint() override;
  void OnLBtnDblClk(int x, int y) override;
  void OnMouseHover(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  __declspec(noinline) void UpdateRewards();
  __declspec(noinline) void Refresh();
  __declspec(noinline) void RefreshDescription();
  int SlotAt(int x, int y) const;
  void SetRuneSet(RuneSetData* runeSet);

  /* 007C */ RuneSetData* m_runeSet;
  /* 0080 */ UIRuneSystem_ActiveWnd* m_activeWnd;
  /* 0084 */ UIBitmapButton* m_activateButton;
  /* 0088 */ UIBitmapButton* m_equipButton;
  /* 008C */ UIBitmapButton* m_unequipButton;
  /* 0090 */ UIRuneSystemTab* m_tab;
  /* 0094 */ UIGage_Circle* m_gauge;
  /* 0098 */ UIStaticText* m_gradeText;
  /* 009C */ UIRuneSystem_ActiveWnd* m_gradeItems;
  /* 00A0 */ UIBitmapButton* m_gradeButton;
  /* 00A4 */ UIRuneSetinfoList* m_infoList;
  /* 00A8 */ UIRuneSetReWard* m_rewards[7];
};

class UIRune_Info : public UIWindow {
public:
  UIRune_Info();
  ~UIRune_Info() override;

  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  __declspec(noinline) void UpdateActivation();
  void SetRune(RuneData* rune);

  /* 007C */ RuneData* m_rune;
  /* 0080 */ UIRuneSystem_ActiveWnd* m_activeWnd;
  /* 0084 */ UIBitmapButton* m_activateButton;
};

class UIRune_Decom : public UIWindow {
public:
  UIRune_Decom();
  ~UIRune_Decom() override;

  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnMouseHover(int x, int y) override;
  void OnRBtnDown(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  __declspec(noinline) void Reset();
  int HitTestItem(int x, int y);
  void SelectDecomType(unsigned int type);
  __declspec(noinline) void SetItem(int itemId);

  /* 007C */ std::string m_itemName;
  /* 0094 */ std::string m_itemImagePath;
  /* 00AC */ unsigned int m_ownedCount;
  /* 00B0 */ std::vector<Decom_ItemInfo>* m_decomList;
  /* 00B4 */ int m_itemId;
  /* 00B8 */ UIBitmapButton* m_decomButton;
  /* 00BC */ unsigned int m_decomType;
  /* 00C0 */ UIRuneSystem_Decom_RadioBtn* m_radioButtons[2];
};

class UIRune_ViewInfo : public UIWindow {
public:
  UIRune_ViewInfo();
  ~UIRune_ViewInfo() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  void UpdateGauge();

  /* 007C */ UIGage_Circle* m_gauge;
};

#pragma pack(push, 1)
struct RuneSystemOpenPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ unsigned char open;
};

struct RuneSetEquipPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t tagId;
  /* 0004 */ int runeId;
};

struct RuneDecomRequestPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ int itemId;
  /* 0006 */ std::uint32_t itemIndex;
  /* 000A */ int decomType;
};

struct RuneDecomResultPacket {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ int itemIds[8];
  /* 0022 */ std::int16_t counts[8];
};
#pragma pack(pop)

class UIRuneSystem_DecomResultWnd : public UIFrameWnd {
public:
  UIRuneSystem_DecomResultWnd();
  ~UIRuneSystem_DecomResultWnd() override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

  /* 00B4 */ int m_total;
  /* 00B8 */ int m_itemIds[8];
  /* 00D8 */ int m_counts[8];
};

class UIRuneSystemWnd : public UIFrameWnd {
public:
  UIRuneSystemWnd();
  ~UIRuneSystemWnd() override;
  void OnCreate(int width, int height) override;
  void OnProcess() override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  __declspec(noinline) void SelectTab();
  void PlayRewardEffect(int index);
  void SetNextTick(std::int64_t delay);
  bool AcquireNextTick(std::int64_t delay);

  /* 00B4 */ int padding_00B4;
  /* 00B8 */ std::int64_t m_nextTick;
  /* 00C0 */ UIRuneSystemTab* m_tab;
  /* 00C4 */ UIEquipRuneSetWnd* m_equipRuneSet;
  /* 00C8 */ UIRuneSystem_tagListWnd* m_tagList;
  /* 00CC */ UIRuneSetList* m_lists[3];
  /* 00D8 */ UIRuneSet_Info* m_runeSetInfo;
  /* 00DC */ UIRune_Info* m_runeInfo;
  /* 00E0 */ UIRune_Decom* m_runeDecom;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(RuneSetInfoLine) == 0x24);
static_assert(sizeof(RuneSystemOpenPacket) == 3);
static_assert(sizeof(RuneSetEquipPacket) == 8);
static_assert(sizeof(RuneDecomRequestPacket) == 0x0E);
static_assert(sizeof(RuneDecomResultPacket) == 0x32);
#endif

#endif
