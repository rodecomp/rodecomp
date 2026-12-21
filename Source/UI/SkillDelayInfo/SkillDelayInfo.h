#ifndef RAGNAROK_SOURCE_UI_SKILLDELAYINFO_SKILLDELAYINFO_H
#define RAGNAROK_SOURCE_UI_SKILLDELAYINFO_SKILLDELAYINFO_H

#include "UI/Window/FrameSkin.h"
#include "UI/Lists/UIListBoxTemplate.h"
#include "UI/Window/UIControl.h"
#include "Utility/Cipher/XorBytes.h"

#include <cstddef>
#include <cstdint>
#include <map>
#include <vector>

class CUIStaticText;

namespace SkillDelayInfo {
class CUITime;

class CDelayItemData {
public:
  // INLINED
  CDelayItemData(int levelIndex, const std::map<int, long>& delayTimes) : levelIndex(levelIndex), delayTimes(delayTimes) {
  }

  // OFFSET: 0x00A77660
  // FUNCTION: fn_48627
  ~CDelayItemData() = default;
  CDelayItemData(const CDelayItemData&) = default;
  CDelayItemData(CDelayItemData&&) = default;
  CDelayItemData& operator=(const CDelayItemData&) = default;
  CDelayItemData& operator=(CDelayItemData&&) = default;

  /* 0000 */ int levelIndex;
  /* 0004 */ std::map<int, long> delayTimes;
};

class CUIDelayItem : public CUIListItem {
public:
  __declspec(noinline) CUIDelayItem();
  CUITime* AddTime();
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Paint() override;

  /* 00E8 */ CUIStaticText* level;
  /* 00EC */ std::vector<CUITime*> times;
  /* 00F8 */ std::uint32_t backgroundColor;
  /* 00FC */ std::uint32_t borderColor;
};

class CUITime : public CUIControl {
public:
  __declspec(noinline) CUITime();
  ~CUITime() override;
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Paint() override;

  __declspec(noinline) void SetTime(int milliseconds);

  /* 0080 */ CUIStaticText* text;
};
}

class CUITitleBar;
class CUITextViewer;

class CUISkillDelayInfo : public CUIFrameWnd {
public:
  __declspec(noinline) CUISkillDelayInfo();
  ~CUISkillDelayInfo() override;
  void OnCreate(int width, int height) override;
  void OnInit() override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  virtual void Initialize();

  void OnButtonClick();
  void OnClose();
  void OnSelectItem(SkillDelayInfo::CUIDelayItem* item, const SkillDelayInfo::CDelayItemData& data);
  void OnUpdateItem(SkillDelayInfo::CUIDelayItem* item, const SkillDelayInfo::CDelayItemData& data);
  void SetSkill(void* skill);

  /* 00D8 */ CUITitleBar* titleBar;
  /* 00DC */ CUIStaticText* skillNameText;
  /* 00E0 */ CUIStaticText* labels[3];
  /* 00EC */ CUIStaticText* columns[4];
  /* 00FC */ CUIListBoxEx<SkillDelayInfo::CUIDelayItem, SkillDelayInfo::CDelayItemData>* delayList;
  /* 0100 */ CUITextViewer* description;
  /* 0104 */ std::uint32_t backgroundColor;
  /* 0108 */ std::uint32_t borderColor;
  /* 010C */ int skillId;
};

template <>
void CUIListBoxEx<SkillDelayInfo::CUIDelayItem, SkillDelayInfo::CDelayItemData>::Paint();
template <>
void CUIListBoxEx<SkillDelayInfo::CUIDelayItem, SkillDelayInfo::CDelayItemData>::OnWheel(int value);
template <>
void CUIListBoxEx<SkillDelayInfo::CUIDelayItem, SkillDelayInfo::CDelayItemData>::OnScroll(int position);
template <>
void CUIListBoxEx<SkillDelayInfo::CUIDelayItem, SkillDelayInfo::CDelayItemData>::AddNewItem();
template <>
void CUIListBoxEx<SkillDelayInfo::CUIDelayItem, SkillDelayInfo::CDelayItemData>::LoadSkin(bool resolveSkin);
template <>
void CUIListBoxEx<SkillDelayInfo::CUIDelayItem, SkillDelayInfo::CDelayItemData>::Resize(int width, int height);

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(SkillDelayInfo::CDelayItemData) == 0x0C);
#endif

#endif
