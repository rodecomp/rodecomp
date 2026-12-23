#ifndef RAGNAROK_SOURCE_UI_GUILD_UIGUILD_STORAGE_LOG_H
#define RAGNAROK_SOURCE_UI_GUILD_UIGUILD_STORAGE_LOG_H

#include "Contents/Items/ItemInfo.h"
#include "UI/Window/UIFrameWnd.h"

#include <cstdint>
#include <string>
#include <vector>

struct GuildStorageLogEntry;
class UIStaticText;
class UITabControl;

struct GuildStorageLogItem {
  /* 0000 */ ITEM_INFO item;
  /* 00F8 */ unsigned char category;

  GuildStorageLogItem(const ITEM_INFO& itemValue, const unsigned char& categoryValue)
      : item(itemValue), category(categoryValue) {}
};

class UIGuild_Storage_Log : public UIFrameWnd {
public:
  UIGuild_Storage_Log();
  ~UIGuild_Storage_Log() override;
  void OnCreate(int width, int height) override;
  void Paint() override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d) override;

protected:
  /* 00B4 */ UIStaticText* m_dateTexts[10];
  /* 00DC */ UIStaticText* m_nameTexts[10];
  /* 0104 */ UIStaticText* m_itemTexts[10];
  /* 012C */ UIStaticText* m_countTexts[10];
  /* 0154 */ int m_category;
  /* 0158 */ UITabControl* m_tabs;
  /* 015C */ unsigned m_page;
  /* 0160 */ unsigned m_pageCounts[3];
  /* 016C */ unsigned m_offset;
  /* 0170 */ int m_state;
  /* 0174 */ int m_logTextHeight;
  /* 0178 */ std::uint32_t m_categoryCounts[3];
  /* 0184 */ std::vector<int> m_rowFlags;

  void FillLogRows(const std::vector<GuildStorageLogEntry>& logs, int index);
  void FillRows();
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(GuildStorageLogItem) == 0x100);
#endif

#endif
