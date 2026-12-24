#ifndef RAGNAROK_SOURCE_CONTENTS_USERDATA_NORMALITEMSLOTS_H
#define RAGNAROK_SOURCE_CONTENTS_USERDATA_NORMALITEMSLOTS_H

#include <cstddef>
#include <cstdint>

namespace Json {
  class Value;
}

#pragma pack(push, 1)
struct NormalItemSlot {
  /* 0000 */ std::uint8_t enabled;
  /* 0001 */ std::uint32_t itemId;
  /* 0005 */ std::int16_t value;
};
#pragma pack(pop)
static_assert(sizeof(NormalItemSlot) == 7);
static_assert(offsetof(NormalItemSlot, itemId) == 1);
static_assert(offsetof(NormalItemSlot, value) == 5);

struct NormalItemSlotWindow {
  /* 0000 */ int x;
  /* 0004 */ int y;
  /* 0008 */ int width;
  /* 000C */ int height;
  /* 0010 */ int show;
  void Reset();
  int IsValid() const;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(NormalItemSlotWindow, x) == 0x0000);
static_assert(offsetof(NormalItemSlotWindow, y) == 0x0004);
static_assert(offsetof(NormalItemSlotWindow, width) == 0x0008);
static_assert(offsetof(NormalItemSlotWindow, height) == 0x000C);
static_assert(offsetof(NormalItemSlotWindow, show) == 0x0010);
#endif

struct WindowPlacement {
  /* 0000 */ int x;
  /* 0004 */ int y;
  /* 0008 */ int width;
  /* 000C */ int height;
};

struct SkillListWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct StatusWndInfo : WindowPlacement {
  /* 0010 */ int expandedHeight;
  /* 0014 */ int visible;
  /* 0018 */ int extended;

  void Reset();
  int IsValid() const;
};

struct SubChatHisWndInfo : WindowPlacement {
  void Reset(int side);
  int IsValid() const;
};

struct AdvenPartyBoardWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct ApplyForPartyWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct RegisterPartyWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct WhisperWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct MacroReporterWndInfo {
  /* 0000 */ int width;
  /* 0004 */ int height;
  /* 0008 */ int x;
  /* 000C */ int y;

  void Reset();
  bool IsValid() const;
};

struct PreviewEquipWndInfo {
  /* 0000 */ int x;
  /* 0004 */ int y;

  void Reset();
  bool IsValid() const;
};

struct SwapEquipmentWndInfo : WindowPlacement {
  void Reset();
  bool IsValid() const;
};

struct ShortenItemWndInfo : WindowPlacement {
  /* 0010 */ int visible;

  void Reset();
  int IsValid() const;
};

struct UnusedWndInfoD : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct AchTracingWndInfo {
  /* 0000 */ int x;
  /* 0004 */ int y;

  void Reset();
  int IsValid() const;
};

struct BasicInfoWndInfo : WindowPlacement {
  // INLINED
  BasicInfoWndInfo() : expanded(1) {
  }

  /* 0010 */ unsigned char mode;
  /* 0011 */ unsigned char padding_0011;
  /* 0012 */ unsigned char expanded;
  /* 0013 */ unsigned char padding_0013;

  void Reset();
  int IsValid();
};

struct CashEmotionListWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct ChatRoomWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct ChooseWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct ClanWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct CombinedCardItemCollectionWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct DetailLevelWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct EmotionWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct EquipWndInfo : WindowPlacement {
  /* 0010 */ int contentHeight;
  /* 0014 */ int visible;

  void Reset();
  int IsValid() const;
};

struct ExchangeAcceptWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct FriendOptionWndInfo : WindowPlacement {
  void Reset();
  __declspec(noinline) int IsValid() const;
};

struct GuildHelperWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct GuildWndInfo : WindowPlacement {
  /* 0010 */ int tab;

  void Reset();
  int IsValid() const;
};

struct HomunInfoWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct ItemCollectionWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct ItemCompositionWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct ItemStoreFindWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct ItemIdentifyWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct ItemParamChangeDisplayWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct ItemPurchaseWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct ItemSellWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct ItemShopWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct ItemStoreFindListInfo : WindowPlacement {
  /* 0010 */ int openTabs;

  void Reset();
  int IsValid() const;
};

struct ItemStoreFindSlotInfo : WindowPlacement {
  struct Position {
    /* 0000 */ int x;
    /* 0004 */ int y;
  };

  void Reset(int index);
  int IsValid() const;
};

struct NavigationWindowInfo {
  /* 0000 */ int x;
  /* 0004 */ int y;
  /* 0008 */ int width;
  /* 000C */ int height;
  /* 0010 */ unsigned char expanded;

  void Reset();
  int IsValid() const;
  void Clamp();
};

struct ItemWndInfo : WindowPlacement {
  /* 0010 */ int expandedHeight;
  /* 0014 */ int selectedTab;
  /* 0018 */ int usableFilter;
  /* 001C */ int equipmentFilter;
  /* 0020 */ int miscFilter;
  /* 0024 */ int visible;

  void Reset();
  int IsValid() const;
};

struct EntryQueueWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct MiniMapWndInfo {
  /* 0000 */ int memoX;
  /* 0004 */ int memoY;
  /* 0008 */ int x;
  /* 000C */ int y;
  /* 0010 */ int width;
  /* 0014 */ int height;
  /* 0018 */ int showQuests;
  /* 001C */ int showTowns;
  /* 0020 */ int showMembers;

  void Reset();
  int IsValid() const;
};

struct MerInfoWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct MerchantItemMyShopWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct MerchantItemPurchaseWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct MerchantItemShopWndInfo : WindowPlacement {
  void Reset(bool wide);
  int IsValid(bool wide) const;
};

struct MerchantItemWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct MerchantMirrorItemWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct MerchantShopMakeWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct MessengerGroupWndInfo : WindowPlacement {
  /* 0010 */ int visible;
  /* 0014 */ int mode;
  /* 0018 */ int sizeMode;

  void Reset();
  int IsValid() const;
};

struct NCashWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct OptionWndInfo : WindowPlacement {
  /* 0010 */ int defaultHeight;
  /* 0014 */ int visible;

  void Reset();
  int IsValid() const;
};

struct SeekPartyWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct SeekPartyListWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct SeekPartyMBWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct JobListWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct PartySettingWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct PetInfoWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct QuestDisplayInfo {
  /* 0000 */ int visible;

  void Reset();
  int IsValid() const;
};

struct QuestWndInfo : WindowPlacement {
  /* 0010 */ int expandedHeight;
  /* 0014 */ int selectedTab;
  /* 0018 */ int visible;

  void Reset();
  int IsValid() const;
};

struct QuickSlotWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct ReplayRECControlWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

struct SayDialogWndInfo : WindowPlacement {
  void Reset();
  int IsValid() const;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(WindowPlacement, height) == 0x000C);
static_assert(sizeof(WindowPlacement) == 0x10);
static_assert(sizeof(BasicInfoWndInfo) == 0x14);
static_assert(sizeof(EquipWndInfo) == 0x18);
static_assert(sizeof(ItemStoreFindListInfo) == 0x14);
static_assert(sizeof(ItemWndInfo) == 0x28);
static_assert(sizeof(MiniMapWndInfo) == 0x24);
static_assert(sizeof(MessengerGroupWndInfo) == 0x1C);
static_assert(sizeof(GuildWndInfo) == 0x14);
static_assert(sizeof(OptionWndInfo) == 0x18);
static_assert(sizeof(StatusWndInfo) == 0x1C);
static_assert(sizeof(ShortenItemWndInfo) == 0x14);
static_assert(sizeof(QuestWndInfo) == 0x1C);
#endif

extern int g_defaultPlacementWidth;
extern int g_defaultPlacementHeight;


#endif
