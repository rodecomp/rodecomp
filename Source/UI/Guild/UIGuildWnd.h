#ifndef RAGNAROK_SOURCE_UI_GUILD_UIGUILDWND_H
#define RAGNAROK_SOURCE_UI_GUILD_UIGUILDWND_H

#include "UI/Window/UIFrameWnd.h"

#include "Client/Application/Launcher.h"
#include "Client/Input/Mouse.h"
#include "Contents/Emblems/EmblemDataMgr.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Guild/GuildInfo.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Skills/SkillInfo.h"
#include "File/File.h"
#include "File/FileEnumeration.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Renderer.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/SpritePixels.h"
#include "Render/Textures/Texture.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Party/UIMiniPartyWnd.h"
#include "UI/Text/UITextViewer.h"
#include "UI/Window/WindowBorder.h"

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <list>
#include <map>
#include <string>
#include <vector>

class UIBitmapButton;
class UIButton;
class UICheckBox;
class UIEditCtrl;
class UIListBoxAgit;
class UIListBoxAgitMenu;
class UIScrollBar;
class UIStaticText;
struct GuildWndInfo;
struct ForbiddenWords;

enum GuildTab : int {
  GUILD_TAB_INFO = 0,
  GUILD_TAB_MEMBERS = 1,
  GUILD_TAB_POSITIONS = 2,
  GUILD_TAB_SKILLS = 3,
  GUILD_TAB_BANISHED = 4,
  GUILD_TAB_NOTICE = 5,
  GUILD_TAB_TOTAL_INFO = 6,
};

enum class GuildSortOrder {
  None,
  Ascending,
  Descending,
};

enum GuildMemberColumn : int {
  GUILD_MEMBER_COLUMN_NAME = 0,
  GUILD_MEMBER_COLUMN_POSITION = 1,
  GUILD_MEMBER_COLUMN_JOB = 2,
  GUILD_MEMBER_COLUMN_LEVEL = 3,
  GUILD_MEMBER_COLUMN_EXP_RATIO = 4,
  GUILD_MEMBER_COLUMN_EXP = 5,
};

bool CompareWideText(const char* left, const char* right);
void RequestGuildInfo();

class UIGuildWnd : public UIFrameWnd {
public:
  UIGuildWnd();
  ~UIGuildWnd() override;
  void StoreInfo() override;
  void OnCreate(int width, int height) override = 0;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  virtual int Tab() = 0;

protected:
  void CreateTabs();
  __forceinline void DrawTabs(int tab);
  std::string StripNamelessTag(const std::string& name);

  /* 00B4 */ GuildWndInfo* m_saved;
  /* 00B8 */ UIStaticText* m_tabs[6];
};

class UIGuildBanishedMemberWnd : public UIGuildWnd {
public:
  UIGuildBanishedMemberWnd();
  ~UIGuildBanishedMemberWnd() override;
  int Tab() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnWheel(int delta) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void UpdateScroll();

protected:
  GuildInfo::BannedMember BanishedMemberAt(int index, int* found);
  int MemberIndexAt(int x, int y);

  /* 00D0 */ UIStaticText* m_names[11];
  /* 00FC */ UIStaticText* m_reasons[11];
  /* 0128 */ UIScrollBar* m_scrollBar;
  /* 012C */ int m_scrollTop;
  /* 0130 */ int m_hoverRow;
  /* 0134 */ int m_columns;
  /* 0138 */ int m_visibleRows;
  /* 013C */ int m_scrollable;
};

class UIGuildInfoManageWnd : public UIGuildWnd {
public:
  UIGuildInfoManageWnd();
  ~UIGuildInfoManageWnd() override;
  int Tab() override;
  void OnCreate(int width, int height) override;
  void OnProcess() override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnRBtnDown(int x, int y) override;
  void OnRBtnUp(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

protected:
  void ReleaseEmblemData();
  void DrawEmblem();
  void RefreshEmblemFiles();
  void CompressEmblem(const char* name);

  void RefreshAgitList();
  void HideAgitMenu();
  void ShowAgitMenu(int x, int y);

  /* 00D0 */ UIBitmapButton* m_editButton;
  /* 00D4 */ UIBitmapButton* m_disbandButton;
  /* 00D8 */ std::list<std::string> emblemFiles;
  /* 00E0 */ std::vector<MiniPartyInfoEntry> emblemMenuEntries;
  /* 00EC */ unsigned char* m_emblemData;
  /* 00F0 */ unsigned long m_emblemSize;
  /* 00F4 */ std::uint32_t m_guildId;
  /* 00F8 */ int m_allyRow;
  /* 00FC */ int m_hostileRow;
  /* 0100 */ UIListBoxAgit* m_agitList;
  /* 0104 */ UIListBoxAgitMenu* m_agitMenu;
};

class UIGuildMemberManageWnd : public UIGuildWnd {
public:
  ~UIGuildMemberManageWnd() override;
  UIGuildMemberManageWnd();
  int Tab() override;
  void OnCreate(int width, int height) override;
  void OnProcess() override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnRBtnDown(int x, int y) override;
  void OnRBtnUp(int x, int y) override;
  void OnWheel(int delta) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void UpdateScroll();

protected:
  int MemberIndexAt(int x, int y);

  bool DrawMember(GuildInfo::Member& member, int& index, int row);
  bool GetMember(int index, GuildInfo::Member& member);
  void SortMembers(int column);
  void ReverseSortOrder();

  /* 00D0 */ UIStaticText* m_rowTexts[4][6];
  /* 0130 */ UIBitmapButton* m_rowButtons[6];
  /* 0148 */ UIScrollBar* m_scrollBar;
  /* 014C */ UIBitmapButton* m_button;
  /* 0150 */ std::vector<MiniPartyInfoEntry> memberMenuEntries;
  /* 015C */ int m_scrollTop;
  /* 0160 */ int m_hoverRow;
  /* 0164 */ int m_columns;
  /* 0168 */ int m_visibleRows;
  /* 016C */ int selectedMemberRow;
  /* 0170 */ int m_scrollable;
  /* 0174 */ int m_rowSpacing;
  /* 0178 */ std::list<GuildInfo::Member> m_members;
  /* 0180 */ std::map<int, GuildMemberManageEntry> membersByCharacterId;
  /* 0188 */ int m_sortColumn;
  /* 018C */ std::map<int, GuildSortOrder> m_sortOrders;
  /* 0194 */ UICheckBox* m_onlineCheck;
  /* 0198 */ std::uint32_t m_buttonTime;
};

class UIGuildNoticeWnd : public UIGuildWnd {
public:
  UIGuildNoticeWnd();
  ~UIGuildNoticeWnd() override;
  // OFFSET: 0x00957D60
  // FUNCTION: fn_13047
  int Tab() override {
    return 5;
  }
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;

protected:
  /* 00D0 */ UIEditCtrl* m_titleEdit;
  /* 00D4 */ UIEditCtrl* m_bodyEdit;
  /* 00D8 */ UIBitmapButton* m_sendButton;
};

class UIGuildPositionManageWnd : public UIGuildWnd {
public:
  UIGuildPositionManageWnd();
  ~UIGuildPositionManageWnd() override;
  // OFFSET: 0x00957D70
  // FUNCTION: fn_13048
  int Tab() override {
    return 2;
  }
  void OnCreate(int width, int height) override;
  void OnProcess() override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnRBtnDown(int x, int y) override;
  void Invalidate() override;
  void OnWheel(int delta) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void UpdateScroll();

protected:
  int PositionIndexAt(int x, int y);
  GuildPositionEntry& PositionAt(int index, int* found);

  /* 00D0 */ UICheckBox* inviteChecks[11];
  /* 00FC */ UICheckBox* expelChecks[11];
  /* 0128 */ UICheckBox* storageChecks[11];
  /* 0154 */ UIEditCtrl* taxEdits[11];
  /* 0180 */ UIEditCtrl* positionNameEdits[11];
  /* 01AC */ UIStaticText* taxLabels[11];
  /* 01D8 */ UIStaticText* positionNameLabels[11];
  /* 0204 */ UIScrollBar* m_scrollBar;
  /* 0208 */ UIBitmapButton* m_button;
  /* 020C */ int m_scrollTop;
  /* 0210 */ int m_hoverIndex;
  /* 0214 */ int m_columns;
  /* 0218 */ int m_visibleRows;
  /* 021C */ int m_scrollable;
  /* 0220 */ std::list<GuildPositionEntry> m_positions;
  /* 0228 */ std::map<int, GuildPositionEntry> m_positionMap;
  /* 0230 */ std::uint32_t m_buttonTime;
};

class UIGuildSkillWnd : public UIGuildWnd {
public:
  UIGuildSkillWnd();
  ~UIGuildSkillWnd() override;
  int Tab() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnRBtnDown(int x, int y) override;
  void OnRBtnUp(int x, int y) override;
  void OnWheel(int delta) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void UpdateScroll();

protected:
  int SkillIndexAt(int x, int y);
  CSkillInfo SkillAt(int index);
  CSkillInfo VisibleSkillAt(int row);
  void UpdateSkillButtons();

  /* 00D0 */ unsigned char padding_00D0[0x04];
  /* 00D4 */ UIScrollBar* m_scrollBar;
  /* 00D8 */ UIBitmapButton* m_actionButtons[2];
  /* 00E0 */ UIBitmapButton* m_nextButtons[7];
  /* 00FC */ UIBitmapButton* m_previousButtons[7];
  /* 0118 */ UIBitmapButton* m_levelUpButtons[7];
  /* 0134 */ int m_hoverIndex;
  /* 0138 */ int m_scrollTop;
  /* 013C */ int m_columns;
  /* 0140 */ int m_visibleRows;
  /* 0144 */ int m_scrollable;
  /* 0148 */ std::list<CSkillInfo> m_skills;
  /* 0150 */ std::vector<MiniPartyInfoEntry> m_menuItems;
};

class UIGuildTotalInfoWnd : public UIGuildWnd {
public:
  UIGuildTotalInfoWnd();
  ~UIGuildTotalInfoWnd() override;
  int Tab() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  void OnLBtnDown(int x, int y) override;
  void OnWheel(int delta) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void UpdateScroll();

protected:
  GuildTotalInfoEntry GuildAt(int index, int* found);
  int GuildIndexAt(int x, int y);

  /* 00D0 */ UIStaticText* m_rows[12];
  /* 0100 */ UIScrollBar* m_scrollBar;
  /* 0104 */ int m_scrollTop;
  /* 0108 */ int m_hoverRow;
  /* 010C */ int m_columns;
  /* 0110 */ int m_visibleRows;
  /* 0114 */ int m_scrollable;
};

#endif
