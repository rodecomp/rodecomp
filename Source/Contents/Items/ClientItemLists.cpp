#include "Network/Packets/NoticeEnums.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Items/ItemId.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Actors/ActorEnums.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/CombatTypes.h"
#include "Contents/Items/InventoryType.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/Pc.h"
#include "Contents/ClientState.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Guild/GuildInfo.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"
#include "Contents/Messenger/MessengerMember.h"
#include "Contents/Pet/PetEvolutionMgr.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/World/World.h"
#include "UI/Items/UIEquipWnd.h"
#include "UI/Items/UIItemStoreWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Text/FormatString.h"
#include "Resource/MSGSTRINGID.h"
#include "UI/Items/UIItemParamChangeDisplayWnd.h"
#include "UI/Items/UIItemWnd.h"
#include "UI/Shop/UIBartermarketWnd.h"
#include "UI/Shop/UIMerchantItemWnd.h"
#include "UI/Shop/UIMerchantMirrorItemWnd.h"
#include "UI/Shop/UIMerchantShopMakeWnd.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <list>
#include <new>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {
  struct EquipSlotDecoder {
    EquipSlots Decode(int mask) const;
  };

#pragma pack(push, 1)
  using ItemRandomOption = ItemOptionRecord;

  struct ItemRandomOptions {
    /* 0000 */ ItemRandomOption values[5];
  };

  struct ItemAddPacket {
    /* 0000 */ std::int16_t id;
    /* 0002 */ std::int16_t index;
    /* 0004 */ int amount;
    /* 0008 */ int itemId;
    /* 000C */ unsigned char type;
    /* 000D */ unsigned char identified;
    /* 000E */ unsigned char damaged;
    /* 000F */ unsigned char refine;
    /* 0010 */ std::uint32_t cards[4];
  };

  struct ItemAddOptionsPacket {
    /* 0000 */ std::int16_t id;
    /* 0002 */ std::int16_t index;
    /* 0004 */ int amount;
    /* 0008 */ int itemId;
    /* 000C */ unsigned char type;
    /* 000D */ unsigned char identified;
    /* 000E */ unsigned char damaged;
    /* 000F */ unsigned char refine;
    /* 0010 */ std::uint32_t cards[4];
    /* 0020 */ ItemRandomOptions options;
  };

  struct ItemAddGradePacket {
    /* 0000 */ std::int16_t id;
    /* 0002 */ std::int16_t index;
    /* 0004 */ int amount;
    /* 0008 */ int itemId;
    /* 000C */ unsigned char type;
    /* 000D */ unsigned char identified;
    /* 000E */ unsigned char damaged;
    /* 000F */ std::uint32_t cards[4];
    /* 001F */ ItemRandomOptions options;
    /* 0038 */ unsigned char refine;
    /* 0039 */ unsigned char grade;
  };

  struct ItemSlotPacket {
    /* 0000 */ std::int16_t id;
    /* 0002 */ int slot;
    /* 0006 */ unsigned char type;
    /* 0007 */ int itemId;
    /* 000B */ unsigned char identified;
    /* 000C */ unsigned char damaged;
    /* 000D */ unsigned char refine;
    /* 000E */ std::uint32_t cards[4];
  };

  struct ItemSlotOptionsPacket {
    /* 0000 */ std::int16_t id;
    /* 0002 */ int slot;
    /* 0006 */ unsigned char type;
    /* 0007 */ int itemId;
    /* 000B */ unsigned char identified;
    /* 000C */ unsigned char damaged;
    /* 000D */ unsigned char refine;
    /* 000E */ std::uint32_t cards[4];
    /* 001E */ ItemRandomOption options[5];
  };

  struct FriendNoticePacket {
    /* 0000 */ std::int16_t id;
    /* 0002 */ std::int16_t result;
    /* 0004 */ int accountId;
    /* 0008 */ int characterId;
    /* 000C */ char name[24];
  };

  struct ItemListRecord {
    /* 0000 */ std::int16_t index;
    /* 0002 */ int itemId;
    /* 0006 */ unsigned char type;
    /* 0007 */ std::int16_t amount;
    /* 0009 */ int location;
    /* 000D */ std::uint32_t cards[4];
    /* 001D */ int expireTime;
    /* 0021 */ unsigned char identified : 1;
    /* 0021 */ unsigned char placeEtcTab : 1;
  };
#pragma pack(pop)

  // INLINED
  bool IsSameItem(const ITEM_INFO& value, const ITEM_INFO& item) {
    const auto* valueCards = value.cards;
    const auto* itemCards = item.cards;

    if (value.itemId != item.itemId || valueCards[0] != itemCards[0] || valueCards[1] != itemCards[1] ||
        valueCards[2] != itemCards[2] || valueCards[3] != itemCards[3] || value.identified != item.identified ||
        value.refiningLevel != item.refiningLevel || value.grade != item.grade) {
      return false;
    }

    const int count = item.optionCount;

    if (value.optionCount != count || value.optionCount >= 5) {
      return false;
    }

    if (value.optionCount != 0) {
      for (int index = 0; index < count; ++index) {
        if (value.options[index].id != item.options[index].id || value.options[index].value != item.options[index].value ||
            value.options[index].parameter != item.options[index].parameter) {
          return false;
        }
      }
    }

    return true;
  }
}

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(ItemRandomOption) == 5);
static_assert(sizeof(ItemAddPacket) == 0x20);
static_assert(sizeof(ItemAddOptionsPacket) == 0x39);
static_assert(sizeof(ItemAddGradePacket) == 0x3A);
static_assert(sizeof(ItemListRecord) == 0x22);
#endif

// OFFSET: 0x00AA6440
// FUNCTION: fn_17229
void __fastcall RefreshItemWindows(UIWindowMgr* mgr) {
  if (mgr->itemWnd) {
    static_cast<UIWindow*>(mgr->itemWnd)->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
  if (mgr->shortCutWnd) {
    mgr->shortCutWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
  if (UIWindow* window = mgr->LookupWindow(WID_QUIKSLOTWND)) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
  if (mgr->barterMarketWnd) {
    mgr->barterMarketWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// INLINED
static int CountItemOptions(const ItemRandomOption* options) {
  int count = 0;
  for (int index = 0; index < 5; ++index) {
    if (0 != options[index].id) {
      ++count;
    }
  }
  return count;
}

// INLINED
static __forceinline void AddCartPacketItem(std::int16_t index, int amount, int itemId, unsigned char type,
                                            unsigned char identified, unsigned char damaged, unsigned char refine,
                                            std::uint32_t card1, std::uint32_t card2, std::uint32_t card3,
                                            std::uint32_t card4, ItemRandomOptions options, std::int16_t grade) {
  ITEM_INFO item;
  item.itemIndex = index;
  item.quantity = amount;
  item.SetItemId(itemId);
  item.identified = identified;
  item.damaged = damaged;
  item.refiningLevel = refine;
  item.itemType = type;
  std::uint32_t* cards = item.cards;
  cards[0] = card1;
  cards[1] = card2;
  cards[2] = card3;
  cards[3] = card4;
  item.optionCount = CountItemOptions(options.values);
  for (int index = 0; index < item.optionCount; ++index) {
    item.options[index] = options.values[index];
  }
  item.grade = grade;
  g_session.AddCartItem(item, 1);
}

// INLINED
static __forceinline void AddMerchantShopPacketItem(std::int16_t index, int amount, int itemId, unsigned char type,
                                                    unsigned char identified, unsigned char damaged,
                                                    unsigned char refine, std::uint32_t card1, std::uint32_t card2,
                                                    std::uint32_t card3, std::uint32_t card4,
                                                    ItemRandomOptions options, std::int16_t grade) {
  ITEM_INFO item;
  item.itemIndex = index;
  item.quantity = amount;
  item.SetItemId(itemId);
  item.identified = identified;
  item.damaged = damaged;
  item.refiningLevel = refine;
  item.itemType = type;
  std::uint32_t* cards = item.cards;
  cards[0] = card1;
  cards[1] = card2;
  cards[2] = card3;
  cards[3] = card4;
  item.optionCount = CountItemOptions(options.values);
  for (int index = 0; index < item.optionCount; ++index) {
    item.options[index] = options.values[index];
  }
  item.grade = grade;
  g_session.AddMerchantShopItem(item);
}

// OFFSET: 0x00D1F5A0
// FUNCTION: fn_21640
void CGameMode::ReceiveItem1738Add(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ItemAddPacket*>(data);
  ItemRandomOptions options = {0};
  AddCartPacketItem(packet->index, packet->amount, packet->itemId, packet->type, packet->identified, packet->damaged,
                          packet->refine, packet->cards[0], packet->cards[1], packet->cards[2], packet->cards[3],
                          options, 0);
}

#pragma pack(push, 1)
  struct ItemAddSlotPacket {
    /* 0000 */ std::int16_t id;
    /* 0002 */ int itemId;
    /* 0006 */ unsigned char type;
    /* 0007 */ int slot;
    /* 000B */ unsigned char identified;
    /* 000C */ unsigned char damaged;
    /* 000D */ unsigned char refine;
    /* 000E */ std::uint32_t cards[4];
  };

  struct ItemAddSlotOptionsPacket {
    /* 0000 */ std::int16_t id;
    /* 0002 */ int itemId;
    /* 0006 */ unsigned char type;
    /* 0007 */ int slot;
    /* 000B */ unsigned char identified;
    /* 000C */ unsigned char damaged;
    /* 000D */ unsigned char refine;
    /* 000E */ std::uint32_t cards[4];
    /* 001E */ ItemRandomOptions options;
  };
#pragma pack(pop)

// INLINED
static __forceinline void AddExchangePacketItem(int itemId, unsigned char type, int slot, unsigned char identified,
                                                unsigned char damaged, unsigned char refine, std::uint32_t card1,
                                                std::uint32_t card2, std::uint32_t card3, std::uint32_t card4,
                                                ItemRandomOptions options) {
  if (slot < 0) {
    g_modeMgr.currentMode->SendMsg(MM_CANCEL_EXCHANGE_ITEM, 0, 0, 0, 0);
  }

  if (itemId == ITEMID_NONE) {
    g_session.SetOtherExchangeMoney(slot);
    return;
  }

  ITEM_INFO item;
  item.itemType = type;
  item.SetItemId(itemId);
  item.damaged = damaged;
  item.identified = identified;
  item.refiningLevel = refine;
  std::uint32_t* cards = item.cards;
  cards[0] = card1;
  cards[1] = card2;
  cards[2] = card3;
  cards[3] = card4;
  item.itemIndex = 0xFFFFFFFF;
  item.quantity = slot;
  item.optionCount = CountItemOptions(options.values);
  for (int index = 0; index < item.optionCount; ++index) {
    item.options[index] = options.values[index];
  }
  g_session.AddItemSlot(item);
}

// OFFSET: 0x00D1F770
// FUNCTION: fn_21641
void CGameMode::ReceiveItemSlot(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ItemAddSlotPacket*>(data);
  ItemRandomOptions options = {0};
  AddExchangePacketItem(packet->itemId, packet->type, packet->slot, packet->identified, packet->damaged,
                        packet->refine, packet->cards[0], packet->cards[1], packet->cards[2], packet->cards[3],
                        options);
}

// OFFSET: 0x00D1F970
// FUNCTION: fn_21642
void CGameMode::ReceiveItemSlotOptions(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ItemAddSlotOptionsPacket*>(data);
  AddExchangePacketItem(packet->itemId, packet->type, packet->slot, packet->identified, packet->damaged,
                        packet->refine, packet->cards[0], packet->cards[1], packet->cards[2], packet->cards[3],
                        packet->options);
}

// OFFSET: 0x00D1FBA0
// FUNCTION: fn_21643
void CGameMode::ReceiveFriendAddResult(const unsigned char* data) {
  const FriendNoticePacket* packet = reinterpret_cast<const FriendNoticePacket*>(data);
  char name[25];
  std::memcpy(name, packet->name, 24);
  name[24] = '\0';

  g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);

  char buffer[128];
  switch (packet->result) {
    case FRIEND_ADD_FALSE:
      std::sprintf(buffer, LookupMessage(MSI_FRIEND_ADD_FALSE), name);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(buffer), 0xFF, 0, 0, 0);
      break;
    case FRIEND_ADD_SUCCEED: {
      std::sprintf(buffer, LookupMessage(MSI_FRIEND_ADD_SUCCEED), name);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(buffer), 0xFFFF00, 0, 0, 0);

      MessengerMember member;
      member.name = name;
      member.accountId = packet->accountId;
      member.characterId = packet->characterId;
      member.offline = 0;
      g_session.AddFriend(member);
      g_session.RefreshMessengerGroupWindow();
      break;
    }
    case FRIEND_ADD_ME_OVERSIZE:
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_FRIEND_ADD_ME_OVERSIZE)), 0xFF, 0, 0, 0);
      break;
    case FRIEND_ADD_OTHER_OVERSIZE:
      std::sprintf(buffer, LookupMessage(MSI_FRIEND_ADD_OTHER_OVERSIZE), name);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(buffer), 0xFF, 0, 0, 0);
      break;
    case 4:
      std::sprintf(buffer, LookupMessage(MSI_FAILED_FRIEND_ADD__ALREADY_REQUEST), name);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(buffer), 0xFF, 0, 0, 0);
      break;
    case 6:
      std::sprintf(buffer, LookupMessage(MSI_FRIEND_ALREADY_FRIEND), name);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(buffer), 0xFF, 0, 0, 0);
      break;
    case 7:
      std::sprintf(buffer, LookupMessage(MSI_FRIEND_CAN_NOT_FIND), name);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(buffer), 0xFF, 0, 0, 0);
      break;
    case 8:
      std::sprintf(buffer, LookupMessage(MSI_FRIEND_ALREADY_JOINING), name);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(buffer), 0xFF, 0, 0, 0);
      break;
  }
}

// OFFSET: 0x00D1FDA0
// FUNCTION: fn_21644
void CGameMode::ReceiveItem1740Add(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ItemAddPacket*>(data);
  ItemRandomOptions options = {0};
  AddMerchantShopPacketItem(packet->index, packet->amount, packet->itemId, packet->type, packet->identified,
                            packet->damaged, packet->refine, packet->cards[0], packet->cards[1], packet->cards[2],
                            packet->cards[3], options, 0);
}

// OFFSET: 0x00D1FF70
// FUNCTION: fn_21645
void CGameMode::ReceiveItem1740AddOptions(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ItemAddOptionsPacket*>(data);
  AddMerchantShopPacketItem(packet->index, packet->amount, packet->itemId, packet->type, packet->identified,
                            packet->damaged, packet->refine, packet->cards[0], packet->cards[1], packet->cards[2],
                            packet->cards[3], packet->options, 0);
}

// OFFSET: 0x00D20180
// FUNCTION: fn_21646
void CGameMode::ReceiveItem1740AddGrade(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ItemAddGradePacket*>(data);
  AddMerchantShopPacketItem(packet->index, packet->amount, packet->itemId, packet->type, packet->identified,
                            packet->damaged, packet->refine, packet->cards[0], packet->cards[1], packet->cards[2],
                            packet->cards[3], packet->options, packet->grade);
}

// OFFSET: 0x00D204B0
// FUNCTION: fn_21647
void CGameMode::ReceiveItem1738AddOptions(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ItemAddOptionsPacket*>(data);
  AddCartPacketItem(packet->index, packet->amount, packet->itemId, packet->type, packet->identified, packet->damaged,
                    packet->refine, packet->cards[0], packet->cards[1], packet->cards[2], packet->cards[3],
                    packet->options, 0);
}

// OFFSET: 0x00D206C0
// FUNCTION: fn_21648
void CGameMode::ReceiveItem1738AddGrade(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ItemAddGradePacket*>(data);
  AddCartPacketItem(packet->index, packet->amount, packet->itemId, packet->type, packet->identified, packet->damaged,
                    packet->refine, packet->cards[0], packet->cards[1], packet->cards[2], packet->cards[3],
                    packet->options, packet->grade);
}

namespace {
#pragma pack(push, 1)
  struct EquipItemListHeader {
    /* 0000 */ std::int16_t id;
    /* 0002 */ std::int16_t length;
    /* 0004 */ unsigned char listType;
  };

  struct EquipItemListRecord {
    /* 0000 */ std::int16_t index;
    /* 0002 */ int itemId;
    /* 0006 */ unsigned char type;
    /* 0007 */ std::uint32_t location;
    /* 000B */ std::uint32_t wearState;
    /* 000F */ std::uint32_t cards[4];
    /* 001F */ std::uint32_t expireTime;
    /* 0023 */ std::uint16_t bindOnEquip;
    /* 0025 */ std::uint16_t sprite;
    /* 0027 */ unsigned char optionCount;
    /* 0028 */ ItemRandomOptions options;
    /* 0041 */ unsigned char refine;
    /* 0042 */ unsigned char grade;
    /* 0043 */ unsigned char identified : 1;
    /* 0043 */ unsigned char damaged : 1;
    /* 0043 */ unsigned char placeEtcTab : 1;
  };
#pragma pack(pop)

  static_assert(sizeof(EquipItemListHeader) == 5);
  static_assert(sizeof(EquipItemListRecord) == 0x44);

  // INLINED
  __forceinline void AddStorageEquipItem(
    unsigned char type, std::uint32_t location, std::int16_t index, std::uint32_t wearState, std::uint32_t card1, std::uint32_t card2, std::uint32_t card3,
    std::uint32_t card4, int itemId, unsigned char identified, unsigned char damaged, unsigned char refine, std::uint32_t expireTime,
    std::uint16_t bindOnEquip, std::uint16_t sprite, unsigned char placeEtcTab, ItemRandomOptions options, std::int16_t grade
  ) {
    if (location == EQP_AMMO) {
      return;
    }

    ITEM_INFO item;
    item.itemType = type;
    item.location = location;
    item.itemIndex = index;
    item.wearLocation = wearState;
    item.quantity = 1;
    std::uint32_t* cards = item.cards;
    cards[0] = card1;
    cards[1] = card2;
    cards[2] = card3;
    cards[3] = card4;
    item.SetItemId(itemId);
    item.identified = identified;
    item.damaged = damaged;
    item.refiningLevel = refine;
    item.expireTime = expireTime;
    item.bindOnEquip = bindOnEquip;
    item.sprite = sprite;
    item.placeEtcTab = placeEtcTab;
    item.optionCount = CountItemOptions(options.values);
    item.grade = grade;
    for (int index = 0; index < item.optionCount; ++index) {
      item.options[index] = options.values[index];
    }
    g_session.AddCartItem(item, 0);
  }

  // INLINED
  __forceinline void AddInventoryEquipItem(
    unsigned char type, std::uint32_t location, std::int16_t index, std::uint32_t wearState, std::uint32_t card1, std::uint32_t card2, std::uint32_t card3,
    std::uint32_t card4, int itemId, unsigned char identified, unsigned char damaged, unsigned char refine, std::uint32_t expireTime,
    std::uint16_t bindOnEquip, std::uint16_t sprite, unsigned char placeEtcTab, ItemRandomOptions options, std::int16_t grade
  ) {
    ITEM_INFO item;
    item.itemType = type;
    item.location = location;
    item.itemIndex = index;
    item.wearLocation = wearState;
    item.quantity = 1;
    std::uint32_t* cards = item.cards;
    cards[0] = card1;
    cards[1] = card2;
    cards[2] = card3;
    cards[3] = card4;
    item.SetItemId(itemId);
    item.identified = identified;
    item.damaged = damaged;
    item.refiningLevel = refine;
    item.expireTime = expireTime;
    item.bindOnEquip = bindOnEquip;
    item.sprite = sprite;
    item.placeEtcTab = placeEtcTab;
    item.optionCount = CountItemOptions(options.values);
    item.grade = grade;
    for (int index = 0; index < item.optionCount; ++index) {
      item.options[index] = options.values[index];
    }

    if (g_session.IsPetEgg(std::atoi(item.itemId.c_str())) && item.damaged) {
      g_session.petEggIndex = item.itemIndex;
    }

    if (item.wearLocation != 0) {
      if (g_session.IsCostumeLocation(item.wearLocation)) {
        char equipped = 1;
        g_session.EquipCostumeItem(item, &equipped);
      } else {
        char equipped = 1;
        g_session.EquipInventoryItem(item, &equipped);
      }
    } else {
      g_session.AddInventoryItem(item, 0);
      g_session.UpdateInventoryItem(item, 0);
    }

    if (g_session.IsPetEgg(std::atoi(item.itemId.c_str())) && item.damaged) {
      const int petEgg = std::atoi(g_session.LookupClientItemByIdentity(g_session.petEggIndex).itemId.c_str());
      if (!g_petEvolutionMgr->IsAutoFeeding(petEgg) && g_session.m_petAutoFeed == true) {
        g_session.SendPetAutoFeedOption(0);
      }

      EquipmentProperties::CEquipmentPropertiesMgr* manager = g_equipmentPropertiesMgr;
      if (manager == nullptr) {
        manager = new (std::nothrow) EquipmentProperties::CEquipmentPropertiesMgr;
        g_equipmentPropertiesMgr = manager;
      }

      const int itemId = std::atoi(item.itemId.c_str());
      const int kind = EQUIP_EXPANSION_PET;
      manager->AddExpansion(kind, itemId, false);
    }
  }

  // INLINED
  __forceinline void AddCartEquipItem(
    unsigned char type, std::uint32_t location, std::int16_t index, std::uint32_t wearState, std::uint32_t card1, std::uint32_t card2, std::uint32_t card3,
    std::uint32_t card4, int itemId, unsigned char identified, unsigned char damaged, unsigned char refine, std::uint32_t expireTime,
    std::uint16_t bindOnEquip, std::uint16_t sprite, unsigned char placeEtcTab, ItemRandomOptions options, std::int16_t grade
  ) {
    ITEM_INFO item;
    item.itemType = type;
    item.location = location;
    item.itemIndex = index;
    item.wearLocation = wearState;
    item.quantity = 1;
    std::uint32_t* cards = item.cards;
    cards[0] = card1;
    cards[1] = card2;
    cards[2] = card3;
    cards[3] = card4;
    item.SetItemId(itemId);
    item.identified = identified;
    item.damaged = damaged;
    item.refiningLevel = refine;
    item.expireTime = expireTime;
    item.bindOnEquip = bindOnEquip;
    item.sprite = sprite;
    item.placeEtcTab = placeEtcTab;
    item.optionCount = CountItemOptions(options.values);
    item.grade = grade;
    for (int index = 0; index < item.optionCount; ++index) {
      item.options[index] = options.values[index];
    }
    g_session.AddMerchantShopItem(item);
  }
}


namespace {
#pragma pack(push, 1)
struct PartyMemberInfoPacket {
  /* 0000 */ std::uint16_t id;
  /* 0002 */ std::uint32_t accountId;
  /* 0006 */ std::int32_t leader;
  /* 000A */ unsigned char position[4];
  /* 000E */ unsigned char offline;
  /* 000F */ char partyName[24];
  /* 0027 */ char memberName[24];
  /* 003F */ char mapName[16];
};
#pragma pack(pop)

static_assert(sizeof(PartyMemberInfoPacket) == 0x4F);
}

// OFFSET: 0x00D20900
// FUNCTION: fn_21650
void CGameMode::ReceivePartyMemberInfo(const unsigned char* data) {
  const PartyMemberInfoPacket* packet = reinterpret_cast<const PartyMemberInfoPacket*>(data);
  char name[25];
  name[24] = '\0';
  std::memcpy(name, packet->memberName, sizeof(packet->memberName));
  char partyName[25];
  std::strncpy(partyName, packet->partyName, sizeof(packet->partyName));
  partyName[24] = '\0';
  if (g_forbiddenWords.Contains(partyName)) {
    std::string masked("");
    g_forbiddenWords.Mask(partyName, &masked);
  }
  g_session.partyName = partyName;

  char map[17];
  map[16] = '\0';
  std::memcpy(map, packet->mapName, sizeof(packet->mapName));
  MessengerMember member;
  member.name = name;
  member.accountId = packet->accountId;
  member.map = map;
  member.leader = packet->leader;
  member.offline = packet->offline;

  if (member.accountId == g_session.m_aid) {
    if (member.leader == 0) {
      g_session.partyLeader = 1;
    }
  } else if (member.offline == 1) {
    this->SendMsg(MM_DELETEPARTYPOS, packet->accountId, 0, 0, 0);
  } else {
    std::string memberMap = member.map;
    std::string currentMap = this->mapName;
    if (memberMap.size() > 4) {
      memberMap.resize(memberMap.size() - 3);
    }
    if (currentMap.size() > 4) {
      currentMap.resize(currentMap.size() - 3);
    }
    if (memberMap != currentMap) {
      this->SendMsg(MM_DELETEPARTYPOS, packet->accountId, 0, 0, 0);
    }
  }

  g_session.AddPartyMember(member);
  RefreshPartyWindows(&g_session);
}

// OFFSET: 0x00D43940
// FUNCTION: fn_21832
void CGameMode::ReceiveEquipItemList(const unsigned char* packet) {
  const EquipItemListHeader* header = reinterpret_cast<const EquipItemListHeader*>(packet);
  const std::int64_t count = (header->length - sizeof(EquipItemListHeader)) / sizeof(EquipItemListRecord);
  const EquipItemListRecord* records = reinterpret_cast<const EquipItemListRecord*>(packet + sizeof(EquipItemListHeader));
  switch (header->listType) {
  case INVTYPE_STORAGE:
  case INVTYPE_GUILD_STORAGE:
    for (std::int64_t i = 0; i < count; ++i) {
      const EquipItemListRecord& record = records[i];
      AddStorageEquipItem(
        record.type, record.location, record.index, record.wearState, record.cards[0], record.cards[1], record.cards[2], record.cards[3], record.itemId,
        record.identified, record.damaged, record.refine, record.expireTime, record.bindOnEquip, record.sprite, record.placeEtcTab, record.options, record.grade
      );
    }
    break;
  case INVTYPE_INVENTORY:
    for (std::int64_t i = 0; i < count; ++i) {
      const EquipItemListRecord& record = records[i];
      AddInventoryEquipItem(
        record.type, record.location, record.index, record.wearState, record.cards[0], record.cards[1], record.cards[2], record.cards[3], record.itemId,
        record.identified, record.damaged, record.refine, record.expireTime, record.bindOnEquip, record.sprite, record.placeEtcTab, record.options, record.grade
      );
    }
    break;
  case INVTYPE_CART:
    for (std::int64_t i = 0; i < count; ++i) {
      const EquipItemListRecord& record = records[i];
      AddCartEquipItem(
        record.type, record.location, record.index, record.wearState, record.cards[0], record.cards[1], record.cards[2], record.cards[3], record.itemId,
        record.identified, record.damaged, record.refine, record.expireTime, record.bindOnEquip, record.sprite, record.placeEtcTab, record.options, record.grade
      );
    }
    break;
  }
}

// OFFSET: 0x00D443F0
// FUNCTION: fn_21833
void CGameMode::ReceiveItemListPart(unsigned char listType, int count, const unsigned char* data) {
  const ItemListRecord* record = reinterpret_cast<const ItemListRecord*>(data);
  for (int i = 0; i < count; ++i, ++record) {
    ITEM_INFO item;
    item.itemType = record->type;
    item.itemIndex = record->index;
    item.wearLocation = record->location;
    item.location = 0;
    item.quantity = record->amount;
    std::memcpy(item.cards, record->cards, sizeof(record->cards));
    item.SetItemId(record->itemId);
    item.damaged = 0;
    item.identified = record->identified;
    item.expireTime = record->expireTime;
    item.refiningLevel = 0;
    item.placeEtcTab = record->placeEtcTab;
    switch (listType) {
    case INVTYPE_STORAGE:
    case INVTYPE_GUILD_STORAGE:
      g_session.AddCartItem(item, 0);
      break;
    case INVTYPE_INVENTORY:
      g_session.UpdateInventoryItem(item, 0);
      break;
    case INVTYPE_CART:
      g_session.AddMerchantShopItem(item);
      break;
    }
  }
}

// OFFSET: 0x00D44580
// FUNCTION: fn_21834
void CGameMode::RefreshItemListWindow(unsigned char listType, bool partial) {
  if (partial) {
    return;
  }

  switch (listType) {
  case INVTYPE_STORAGE:
  case INVTYPE_GUILD_STORAGE:
    if (UIWindow* window = g_windowMgr.itemStoreWnd) {
      window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      static_cast<UIItemStoreWnd*>(window)->m_hideCapacity = 1;
    }
    break;
  case INVTYPE_INVENTORY:
    RefreshItemWindows(&g_windowMgr);
    break;
  case INVTYPE_CART:
    g_session.RefreshItem1740Window();
    break;
  }
}

// OFFSET: 0x00DD43A0
// FUNCTION: fn_23232
__declspec(noinline) EquipSlots EquipSlotDecoder::Decode(int mask) const {
  int remaining = mask;
  std::vector<int> slots;

  for (int index = 0; index < 10; ++index) {
    if (remaining & 1) {
      slots.push_back(index);
    }
    remaining >>= 1;
  }

  if (slots.empty()) {
    return {-1, -1, -1};
  }
  if (slots.size() == 1) {
    return {slots[0], -1, -1};
  }
  if (slots.size() == 2) {
    return {slots[0], slots[1], -1};
  }
  return {slots[0], slots[1], slots[2]};
}

// OFFSET: 0x00DD7030
// FUNCTION: fn_23282
__declspec(noinline) bool CSession::AddInventoryItem(const ITEM_INFO& item, unsigned char refresh) {
  for (ITEM_INFO& value : this->m_inventoryItems) {
    if (value.itemIndex == item.itemIndex) {
      value.quantity += item.quantity;
      value.selected = item.selected;
      value.placeEtcTab = item.placeEtcTab;
      if (refresh) {
        RefreshItemWindows(&g_windowMgr);
      }
      return false;
    }
  }

  this->m_inventoryItems.push_back(item);
  if (refresh) {
    RefreshItemWindows(&g_windowMgr);
  }
  return true;
}

// OFFSET: 0x00DD7210
// FUNCTION: fn_23284
bool CSession::AddMerchantPurchaseSavedItem(const ITEM_INFO& item, unsigned char alternate, unsigned char refresh) {
  for (ITEM_INFO& value : this->m_merchantPurchaseSavedItems) {
    if (value.itemIndex == item.itemIndex) {
      if (!alternate) {
        value.quantity += item.quantity;
        if (refresh == 1) {
          if (UIWindow* window = static_cast<UIWindow*>(g_windowMgr.merchantShopMakeWnd)) {
            window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
          }
        }
      }
      return false;
    }
  }

  this->m_merchantPurchaseSavedItems.push_back(item);
  if (refresh == 1) {
    UIWindow* window = static_cast<UIWindow*>(alternate ? g_windowMgr.buyingShopMakeWnd : g_windowMgr.merchantShopMakeWnd);
    if (window) {
      window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    }
  }
  return true;
}

// OFFSET: 0x00DD72C0
// FUNCTION: fn_23285
bool CSession::AddMerchantShopItem(const ITEM_INFO& item) {
  for (ITEM_INFO& value : this->m_merchantShopItems) {
    if (value.itemIndex == item.itemIndex) {
      value.quantity += item.quantity;
      if (UIWindow* window = static_cast<UIWindow*>(g_windowMgr.merchantItemWnd)) {
        window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      }
      return false;
    }
  }

  this->m_merchantShopItems.push_back(item);
  if (UIWindow* window = static_cast<UIWindow*>(g_windowMgr.merchantItemWnd)) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
  return true;
}

// OFFSET: 0x00DD7350
// FUNCTION: fn_23286
bool CSession::AddMerchantMyShopItem(const ITEM_INFO& item, int type, unsigned char refresh) {
  for (ITEM_INFO& value : this->m_merchantMyShopItems) {
    if (value.itemIndex == item.itemIndex) {
      value.quantity += item.quantity;
      if (refresh == 1) {
        UIWindow* window;
        if (type == MERCHANT_MIRROR_BUYING) {
          window = g_windowMgr.buyingShopMirrorItemWnd;
        } else {
          window = type == MERCHANT_MIRROR_PURCHASE ? g_windowMgr.purchaseMirrorItemWnd : g_windowMgr.merchantMirrorItemWnd;
        }
        if (window) {
          window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
        }
      }
      return false;
    }
  }

  this->m_merchantMyShopItems.push_back(item);
  if (refresh == 1) {
    UIWindow* window;
    if (type == MERCHANT_MIRROR_BUYING) {
      window = g_windowMgr.buyingShopMirrorItemWnd;
    } else {
      window = type == MERCHANT_MIRROR_PURCHASE ? g_windowMgr.purchaseMirrorItemWnd : g_windowMgr.merchantMirrorItemWnd;
    }
    if (window) {
      window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    }
  }
  return true;
}

// OFFSET: 0x00DD7420
// FUNCTION: fn_23287
void CSession::AddMerchantPurchaseItem(const ITEM_INFO& item) {
  for (ITEM_INFO& value : this->m_merchantPurchaseItems) {
    if (value.itemIndex == item.itemIndex) {
      value.quantity += item.quantity;
      return;
    }
  }

  this->m_merchantPurchaseItems.push_back(item);
}

// OFFSET: 0x00DD7470
// FUNCTION: fn_23288
void CSession::AddMerchantHopeToSellItem(const ITEM_INFO& item) {
  for (ITEM_INFO& value : this->m_merchantHopeToSellItems) {
    if (value.itemIndex == item.itemIndex) {
      value.quantity += item.quantity;
      return;
    }
  }

  this->m_merchantHopeToSellItems.push_back(item);
}

// OFFSET: 0x00DD74C0
// FUNCTION: fn_23289
void CSession::AddMerchantMirrorItem(const ITEM_INFO& item) {
  for (ITEM_INFO& value : this->m_merchantMirrorItems) {
    if (value.itemIndex == item.itemIndex) {
      value.quantity += item.quantity;
      return;
    }
  }

  this->m_merchantMirrorItems.push_back(item);
}

// OFFSET: 0x00DD7510
// FUNCTION: fn_23290
bool CSession::Equip(const ITEM_INFO& item) {
  const EquipSlots slots = g_session.GetEquipSlots(item.wearLocation);
  const int order[3] = {std::get<0>(slots), std::get<1>(slots), std::get<2>(slots)};

  for (int index = 0; index < 3; ++index) {
    const int slot = order[index];
    if (slot != -1) {
      this->alternateEquippedItems[slot] = item;
      this->alternateEquippedItems[slot].quantity = 1;
      this->alternateEquippedItems[slot].expireTime = item.expireTime;
      this->alternateEquippedItems[slot].bindOnEquip = item.bindOnEquip;
      this->alternateEquippedItems[slot].sprite = item.sprite;
    }
  }

  return true;
}

// OFFSET: 0x00DD75C0
// FUNCTION: fn_23291
void CSession::AddShopItem(const RawItemBasic& item, int quantity, std::uint16_t priceFactor) {
  ITEM_INFO value;
  value.AssignBasic(item);
  value.quantity = quantity;
  value.priceFactor = priceFactor;
  value.refiningLevel = 0;
  value.damaged = 0;
  value.SetItemId(std::atoi(value.itemId.c_str()));
  this->m_shopItems.push_back(value);
}

// OFFSET: 0x00DD76C0
// FUNCTION: fn_23292
void CSession::AppendShopItem(const ITEM_INFO& item) {
  this->m_shopItems.push_back(item);
}

// OFFSET: 0x00DD76D0
// FUNCTION: fn_23293
void CSession::MergeItem1718ByName(const ITEM_INFO& item) {
  for (auto it = this->m_shopItems.begin(); it != this->m_shopItems.end(); ++it) {
    if (it->itemId == item.itemId) {
      it->quantity = it->quantity == -1 ? -1 : it->quantity + item.quantity;
      return;
    }
  }

  this->m_shopItems.push_back(item);
}

// OFFSET: 0x00DD7770
// FUNCTION: fn_23294
void CSession::MergeItem1720ByName(const ITEM_INFO& item) {
  for (auto it = this->m_purchaseItems.begin(); it != this->m_purchaseItems.end(); ++it) {
    if (it->itemId == item.itemId) {
      it->quantity += item.quantity;
      return;
    }
  }

  this->m_purchaseItems.push_back(item);
}

// OFFSET: 0x00DD77F0
// FUNCTION: fn_23295
void CSession::MergePurchaseItem(const ITEM_INFO& item) {
  for (auto it = this->m_purchaseItems.begin(); it != this->m_purchaseItems.end(); ++it) {
    ITEM_INFO& value = *it;
    bool same = value.itemIndex == item.itemIndex;
    if (!item.uniqueItem) {
      same = value.itemId == item.itemId;
    }
    if (same == true) {
      value.quantity += item.quantity;
      return;
    }
  }

  this->m_purchaseItems.push_back(item);
}

// OFFSET: 0x00DD7890
// FUNCTION: fn_23296
void CSession::AddStorageItem(const ITEM_INFO& item) {
  const ITEM_INFO owned = this->LookupClientItemByIdentity(item.itemIndex);
  if (owned.itemIndex > 0) {
    for (ITEM_INFO& value : this->m_storageItems) {
      if (value.itemIndex == item.itemIndex) {
        if (owned.quantity >= value.quantity + item.quantity) {
          value.quantity += item.quantity;
        }
        return;
      }
    }

    if (owned.quantity >= item.quantity) {
      this->m_storageItems.push_back(item);
    }
  }
}

// OFFSET: 0x00DD7970
// FUNCTION: fn_23297
void CSession::AddShopItem(const RawItemBasic& item, int mode) {
  if (mode != 0) {
    const ITEM_INFO owned = this->LookupClientItemByIdentity(item.id);
    if (owned.itemIndex > 0) {
      ITEM_INFO value(owned);
      value.AssignBasic(item);
      value.SetItemId(std::atoi(value.itemId.c_str()));
      this->m_shopItems.push_back(value);
    }
  } else {
    ITEM_INFO value;
    value.AssignBasic(item);
    value.refiningLevel = 0;
    value.damaged = 0;
    value.SetItemId(std::atoi(value.itemId.c_str()));
    value.location = item.location;
    value.sprite = item.sprite;
    this->m_shopItems.push_back(value);
  }
}

// OFFSET: 0x00DD7B30
// FUNCTION: fn_23298
void CSession::MergeShopItem(const ITEM_INFO& item) {
  for (ITEM_INFO& value : this->m_shopItems) {
    if (value.itemIndex == item.itemIndex) {
      if (value.quantity != -1) {
        value.quantity += item.quantity;
      }
      return;
    }
  }

  this->m_shopItems.push_back(item);
}

// OFFSET: 0x00DD7B80
// FUNCTION: fn_23299
__declspec(noinline) bool CSession::AddCartItem(const ITEM_INFO& item, unsigned char refresh) {
  if (g_replayAnimationScaling && !Replay::Instance().header.options.Get(ReplayRecordOption::Item)) {
    return true;
  }

  for (ITEM_INFO& value : this->m_cartItems) {
    if (value.itemIndex == item.itemIndex) {
      value.quantity += item.quantity;
      if (refresh && g_windowMgr.itemStoreWnd) {
        g_windowMgr.itemStoreWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      }
      return false;
    }
  }

  this->m_cartItems.push_back(item);
  if (refresh && g_windowMgr.itemStoreWnd) {
    g_windowMgr.itemStoreWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
  return true;
}

// OFFSET: 0x00DD6D70
// FUNCTION: fn_23280
bool CSession::EquipInventoryItem(const ITEM_INFO& item, const char* name) {
  const EquipSlots slots = g_session.GetEquipSlots(item.wearLocation);
  const int order[3] = {std::get<0>(slots), std::get<1>(slots), std::get<2>(slots)};

  for (int index = 0; index < 3; ++index) {
    const int slot = order[index];
    if (slot != -1 && slot < 10) {
      this->equippedItems[slot] = item;
      this->equippedItems[slot].quantity = 1;
    }
  }

  this->RequestBasicInfoRefresh();
  if (g_equipmentPropertiesMgr == nullptr) {
    g_equipmentPropertiesMgr = new (std::nothrow) EquipmentProperties::CEquipmentPropertiesMgr;
  }
  g_equipmentPropertiesMgr->EquipWearable(&item, *name == '\0');
  g_windowMgr.InvalidateFrames();
  return true;
}

// OFFSET: 0x00DD6E90
// FUNCTION: fn_52050
void CSession::AddSellItem(const ITEM_INFO& item) {
  for (auto it = this->m_sellItems.begin(); it != this->m_sellItems.end(); ++it) {
    if (it->itemId == item.itemId) {
      it->quantity += item.quantity;
      return;
    }
  }

  this->m_sellItems.push_back(item);
}

// OFFSET: 0x00DFC9B0
// FUNCTION: fn_23599
bool CSession::OnItemEquipped(ITEM_INFO& item) {
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString("%s%s", item.DisplayName(0).c_str(), LookupMessage(MSI_ITEM_IS_EQUIPED)).c_str()), 0xC8FF00, 7, 0, 0);
  if (item.bindOnEquip == 1) {
    item.bindOnEquip = 2;
  }

  if (g_session.IsCostumeLocation(item.wearLocation)) {
    char name[1] = "";
    g_session.EquipCostumeItem(item, name);
  } else {
    const EquipSlots slots = g_session.GetEquipSlots(item.wearLocation);
    const int order[3] = {std::get<0>(slots), std::get<1>(slots), std::get<2>(slots)};

    for (int index = 0; index < 3; ++index) {
      const int slot = order[index];
      if (slot != -1 && slot < 10) {
        this->equippedItems[slot] = item;
        this->equippedItems[slot].quantity = 1;
      }
    }

    this->RequestBasicInfoRefresh();
    if (g_equipmentPropertiesMgr == nullptr) {
      g_equipmentPropertiesMgr = new (std::nothrow) EquipmentProperties::CEquipmentPropertiesMgr;
    }
    g_equipmentPropertiesMgr->EquipWearable(&item, true);
    g_windowMgr.InvalidateFrames();
  }

  if (item.wearLocation != EQP_AMMO) {
    this->RemoveInventoryItem(item.itemIndex, 1);
  }
  if (UIWindow* window = static_cast<UIWindow*>(g_windowMgr.itemParamChangeDisplayWnd)) {
    window->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
  return true;
}

// OFFSET: 0x00DFC620
// FUNCTION: fn_23598
bool CSession::UnequipItem(int location, std::uint32_t identity) {
  if (location == EQP_AMMO) {
    const std::uint32_t id = identity;
    const ITEM_INFO item = g_session.LookupClientItemByIdentity(id);
    if (item.itemIndex > 0) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString("%s%s", item.DisplayName(0).c_str(), LookupMessage(MSI_ITEM_IS_REMOVED)).c_str()), 0xFF, 7, 0, 0);
    }
    this->equippedArrowIndex = 0;
    g_windowMgr.InvalidateFrames();

    CGameMode* mode = g_modeMgr.GetGameMode();
    if (mode != nullptr) {
      auto it = std::find_if(g_activeSkillEffects.begin(), g_activeSkillEffects.end(), [](const ActiveSkillEffect& effect) { return effect.id == EFST_CLIENT_ONLY_EQUIP_ARROW; });
      if (it != g_activeSkillEffects.end()) {
        g_activeSkillEffects.erase(it);
      }

      if (mode->scene && mode->scene->player && mode->scene->player->skillEffect) {
        mode->scene->player->skillEffect->SendMsg(nullptr, AM_SETCOUNT, 1, 0, 0);
      }
    }
  } else {
    const EquipSlots slots = g_session.GetEquipSlots(location);
    const int slot = std::get<0>(slots);
    if (slot < 10) {
      ITEM_INFO* const items = this->equippedItems.data();
      if (slot != -1) {
        const char* message = LookupMessage(MSI_ITEM_IS_REMOVED);
        const ITEM_INFO& removed = items[slot];
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString("%s%s", removed.DisplayName(0).c_str(), message).c_str()), 0xFF, 7, 0, 0);
        ITEM_INFO& item = this->equippedItems[slot];
        item.wearLocation = 0;

        bool merged = false;
        for (auto it = this->m_inventoryItems.begin(); it != this->m_inventoryItems.end(); ++it) {
          if (it->itemIndex == removed.itemIndex) {
            it->quantity += removed.quantity;
            it->selected = removed.selected;
            it->placeEtcTab = removed.placeEtcTab;
            merged = true;
            break;
          }
        }
        if (!merged) {
          this->m_inventoryItems.push_back(removed);
        }

        RefreshItemWindows(&g_windowMgr);
        item.Reset();
      }
      if (std::get<1>(slots) != -1 && std::get<1>(slots) < 10) {
        items[std::get<1>(slots)].Reset();
      }
      if (std::get<2>(slots) != -1 && std::get<2>(slots) < 10) {
        items[std::get<2>(slots)].Reset();
      }
    }
    this->RequestBasicInfoRefresh();
  }

  if (g_equipmentPropertiesMgr == nullptr) {
    g_equipmentPropertiesMgr = new (std::nothrow) EquipmentProperties::CEquipmentPropertiesMgr;
  }
  g_equipmentPropertiesMgr->UnequipWearable(location);
  g_windowMgr.InvalidateFrames();
  if (UIWindow* window = g_windowMgr.itemParamChangeDisplayWnd) {
    window->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
  return true;
}

// OFFSET: 0x00DD7E10
// FUNCTION: fn_23300
EquipSlots CSession::GetEquipSlots(int location) {
  if (location == EQP_AMMO) {
    return {EQUIP_SLOT_AMMO, -1, -1};
  }

  int mask = location;
  switch (location) {
  case EQP_COSTUME_HEAD_TOP:
    mask = EQP_HEAD_TOP;
    break;
  case EQP_COSTUME_HEAD_MID:
    mask = EQP_HEAD_MID;
    break;
  case EQP_COSTUME_HEAD_TOP | EQP_COSTUME_HEAD_MID:
    mask = EQP_HEAD_TOP | EQP_HEAD_MID;
    break;
  case EQP_COSTUME_HEAD_LOW:
    mask = EQP_HEAD_LOW;
    break;
  case EQP_COSTUME_HEAD_TOP | EQP_COSTUME_HEAD_LOW:
    mask = EQP_HEAD_TOP | EQP_HEAD_LOW;
    break;
  case EQP_COSTUME_HEAD_MID | EQP_COSTUME_HEAD_LOW:
    mask = EQP_HEAD_MID | EQP_HEAD_LOW;
    break;
  case EQP_COSTUME_HEAD_TOP | EQP_COSTUME_HEAD_MID | EQP_COSTUME_HEAD_LOW:
    mask = EQP_HEAD_TOP | EQP_HEAD_MID | EQP_HEAD_LOW;
    break;
  case EQP_COSTUME_GARMENT:
    mask = EQP_GARMENT;
    break;
  case EQP_COSTUME_FLOOR:
  case EQP_SHADOW_WEAPON:
    mask = EQP_HAND_R;
    break;
  case EQP_SHADOW_ARMOR:
    mask = EQP_ARMOR;
    break;
  case EQP_SHADOW_SHIELD:
    mask = EQP_HAND_L;
    break;
  case EQP_SHADOW_SHOES:
    mask = EQP_SHOES;
    break;
  case EQP_SHADOW_ACC_R:
    mask = EQP_ACC_R;
    break;
  case EQP_SHADOW_ACC_L:
    mask = EQP_ACC_L;
    break;
  }

  const EquipSlots decoded = EquipSlotDecoder().Decode(mask);
  return decoded;
}

// OFFSET: 0x00DD8890
// FUNCTION: fn_23313
void CSession::ClearInventory() {
  this->m_inventoryItems.erase(this->m_inventoryItems.begin(), this->m_inventoryItems.end());
  RefreshItemWindows(&g_windowMgr);
}

// OFFSET: 0x00DD88C0
// FUNCTION: fn_23314
void CSession::ClearItems1760And1748() {
  this->m_merchantHopeToSellItems.erase(this->m_merchantHopeToSellItems.begin(), this->m_merchantHopeToSellItems.end());
  this->m_merchantMirrorItems.erase(this->m_merchantMirrorItems.begin(), this->m_merchantMirrorItems.end());
}

// OFFSET: 0x00DD8900
// FUNCTION: fn_23315
void CSession::ClearMerchantPurchaseSavedItems() {
  this->m_merchantPurchaseSavedItems.erase(this->m_merchantPurchaseSavedItems.begin(), this->m_merchantPurchaseSavedItems.end());
}

// OFFSET: 0x00DD8920
// FUNCTION: fn_23316
void CSession::ClearMerchantShopItems() {
  this->m_merchantShopItems.erase(this->m_merchantShopItems.begin(), this->m_merchantShopItems.end());
}

// OFFSET: 0x00DD8940
// FUNCTION: fn_23317
void CSession::ClearMerchantMyShopItems() {
  this->m_merchantMyShopItems.erase(this->m_merchantMyShopItems.begin(), this->m_merchantMyShopItems.end());
}

// OFFSET: 0x00DD8960
// FUNCTION: fn_23318
void CSession::ClearMerchantPurchaseItems() {
  this->m_merchantPurchaseItems.erase(this->m_merchantPurchaseItems.begin(), this->m_merchantPurchaseItems.end());
}

// OFFSET: 0x00DD8980
// FUNCTION: fn_23319
void CSession::ClearMerchantHopeToSellItems() {
  this->m_merchantHopeToSellItems.erase(this->m_merchantHopeToSellItems.begin(), this->m_merchantHopeToSellItems.end());
}

// OFFSET: 0x00DD89A0
// FUNCTION: fn_23320
void CSession::ClearMerchantMirrorItems() {
  this->m_merchantMirrorItems.erase(this->m_merchantMirrorItems.begin(), this->m_merchantMirrorItems.end());
}

// OFFSET: 0x00DD89C0
// FUNCTION: fn_23321
void CSession::ClearMiniPartyRecords() {
  this->miniPartyRecords.clear();
}

// OFFSET: 0x00DD8A20
// FUNCTION: fn_23322
void CSession::ClearInventoryCategoryItems(int index) {
  if (index >= 0 && static_cast<unsigned>(index) < 11) {
    this->inventoryCategories[index].erase(this->inventoryCategories[index].begin(), this->inventoryCategories[index].end());
  }
}

// OFFSET: 0x00DD8A50
// FUNCTION: fn_23323
void CSession::ClearItemSlotQuantities() {
  this->otherExchangeMoney = 0;

  for (int index = 0; index < 10; ++index) {
    this->m_itemSlots[index].quantity = 0;
  }
}

// OFFSET: 0x00DD8AC0
// FUNCTION: fn_23324
void CSession::ResetEquipped() {
  for (int index = 0; index < 10; ++index) {
    this->alternateEquippedItems[index].Reset();
  }
}

// OFFSET: 0x00DD8AF0
// FUNCTION: fn_23325
void CSession::ClearPartyMembers() {
  CGameMode* mode = g_modeMgr.GetGameMode();

  if (mode) {
    for (auto member = this->m_partyMembers.begin(); member != this->m_partyMembers.end(); ++member) {
      CRenderObject* actor = mode->scene->GetGameActorByAidIncludeMe(member->accountId);
      if (actor && static_cast<EffectActor*>(actor)->HasId(EF_PARTY) == true) {
        actor->SendMsg(nullptr, AM_DELETE_EFFECT, EF_PARTY, 0, 0, 0, 0, 0);
      }
    }
  }

  this->m_partyMembers.clear();
  this->partyLeader = 0;
  this->partyName = "";
}

// OFFSET: 0x00DD8BD0
// FUNCTION: fn_23326
void CSession::ResetStatBonuses() {
  this->strengthBonus = 0;
  this->dexterityBonus = 0;
  this->luckBonus = 0;
  this->agilityBonus = 0;
  this->vitalityBonus = 0;
  this->intelligenceBonus = 0;
}

// OFFSET: 0x00DD8C10
// FUNCTION: fn_23327
void CSession::ClearPurchaseItems() {
  this->m_purchaseItems.erase(this->m_purchaseItems.begin(), this->m_purchaseItems.end());
}

// OFFSET: 0x00DD8C30
// FUNCTION: fn_48661
void CSession::ClearStorageItems() {
  this->m_storageItems.erase(this->m_storageItems.begin(), this->m_storageItems.end());
}

// OFFSET: 0x00DD8C50
// FUNCTION: fn_48662
void CSession::ClearShopItems() {
  this->m_shopItems.erase(this->m_shopItems.begin(), this->m_shopItems.end());
}

// OFFSET: 0x00DD8C70
// FUNCTION: fn_23328
void CSession::ResetHotkeyDescriptions() {
  for (int index = 0; index < 9; ++index) {
    this->m_hotkeyDescriptions[index] = "nothing";
  }
}

// OFFSET: 0x00DD8CA0
// FUNCTION: fn_23329
void CSession::ClearCartItems() {
  this->m_cartItems.erase(this->m_cartItems.begin(), this->m_cartItems.end());
}

// OFFSET: 0x00DD8CC0
// FUNCTION: fn_23330
void CSession::CopyItems1740To1750() {
  this->m_merchantMyShopItems.erase(this->m_merchantMyShopItems.begin(), this->m_merchantMyShopItems.end());

  for (auto item = this->m_merchantShopItems.begin(); item != this->m_merchantShopItems.end(); ++item) {
    this->m_merchantMyShopItems.push_back(*item);
  }
}

// OFFSET: 0x00DD8DB0
// FUNCTION: fn_23331
void CSession::CopyItems1760To1770() {
  this->m_filteredInventoryItems.erase(this->m_filteredInventoryItems.begin(), this->m_filteredInventoryItems.end());

  for (auto item = this->m_merchantHopeToSellItems.begin(); item != this->m_merchantHopeToSellItems.end(); ++item) {
    this->m_filteredInventoryItems.push_back(*item);
  }
}

// OFFSET: 0x00DD8EA0
// FUNCTION: fn_23332
std::pair<bool, ITEM_INFO> CSession::FindMerchantMyShopItem(const ITEM_INFO& item, unsigned char) {
  auto found = this->m_merchantMyShopItems.begin();
  for (; found != this->m_merchantMyShopItems.end(); ++found) {
    const ITEM_INFO& value = *found;
    if (IsSameItem(value, item)) {
      break;
    }
  }

  return found != this->m_merchantMyShopItems.end() ? std::make_pair(true, *found) : std::make_pair(false, ITEM_INFO());
}

// OFFSET: 0x00DD91C0
// FUNCTION: fn_23333
__declspec(noinline) int CSession::IsDifferentName(const char* name, const char* other) {
  if (std::strlen(other) == 0) {
    return 1;
  }

  char first[24];
  std::sprintf(first, "%s", name);
  const short firstLength = static_cast<short>(std::strlen(first));

  char second[24];
  std::sprintf(second, "%s", other);
  const short secondLength = static_cast<short>(std::strlen(second));

  const short difference = firstLength < secondLength ? secondLength - firstLength : firstLength - secondLength;
  short length = secondLength;
  if (firstLength < secondLength) {
    length = firstLength;
  }

  if (firstLength >= secondLength + 2 && firstLength <= secondLength + 4) {
    short matched = 0;
    short position = 0;
    short firstIndex = 2;
    for (short index = 0; index < length; ++index) {
      if (first[firstIndex] == 'I' || first[firstIndex] == 'l') {
        if (second[position] == 'I' || second[position] == 'l') {
          ++matched;
        }
      } else if (first[firstIndex] == second[position]) {
        ++matched;
      }

      ++firstIndex;
      ++position;
    }

    if (matched == length) {
      return 0;
    }
  }

  if (firstLength >= secondLength + 1 && firstLength <= secondLength + 4) {
    short matched = 0;
    short position = 0;
    short firstIndex = 1;
    for (short index = 0; index < length; ++index) {
      if (first[firstIndex] == 'I' || first[firstIndex] == 'l') {
        if (second[position] == 'I' || second[position] == 'l') {
          ++matched;
        }
      } else if (first[firstIndex] == second[position]) {
        ++matched;
      }

      ++firstIndex;
      ++position;
    }

    if (matched == length) {
      return 0;
    }
  }

  if (difference > 2) {
    return 1;
  }

  short matched = 0;
  for (short index = 0; index < length; ++index) {
    if (first[index] == 'I' || first[index] == 'l') {
      if (second[index] == 'I' || second[index] == 'l') {
        ++matched;
      }
    } else if (first[index] == second[index]) {
      ++matched;
    }
  }

  if (matched >= length - 2) {
    return 0;
  }

  matched = 0;
  char skip = 1;
  short position = 0;
  short firstIndex = 0;
  for (short index = 0; index < length; ++index) {
    if (first[firstIndex] == 'I' || first[firstIndex] == 'l') {
      if (second[position] == 'I' || second[position] == 'l') {
        ++matched;
      }
    } else if (first[firstIndex] == second[position]) {
      ++matched;
    }

    if (matched != firstIndex + 1 && skip == 1) {
      skip = 2;
      --position;
    }

    ++firstIndex;
    ++position;
  }

  if (matched != length - 1) {
    return 1;
  }

  return 0;
}

// OFFSET: 0x00DDA470
// FUNCTION: fn_23338
void CSession::RemoveItem1758ByItemId(ITEM_INFO& item) {
  for (auto it = this->m_merchantPurchaseItems.begin(); it != this->m_merchantPurchaseItems.end(); ++it) {
    const int itemId = std::atoi(it->itemId.c_str());
    if (itemId == std::atoi(item.itemId.c_str())) {
      item.itemId = it->itemId;
      it->quantity -= item.quantity;
      if (it->quantity <= 0) {
        this->m_merchantPurchaseItems.erase(it);
      }
      return;
    }
  }
}

// OFFSET: 0x00DDA510
// FUNCTION: fn_23339
void CSession::RemoveInventoryItem(std::uint32_t id, int quantity) {
  for (auto it = this->m_inventoryItems.begin(); it != this->m_inventoryItems.end(); ++it) {
    if (it->itemIndex == id) {
      if (it->quantity <= quantity) {
        this->m_inventoryItems.erase(it);
      } else {
        it->quantity -= quantity;
      }
      for (auto it2 = this->m_inventoryItems.begin(); it2 != this->m_inventoryItems.end(); ++it2) {
        if (it2->itemIndex == id) {
          it2->flagged = 0;
          break;
        }
      }
      break;
    }
  }
  RefreshItemWindows(&g_windowMgr);
}

// OFFSET: 0x00DFF0E0
// FUNCTION: fn_23609
void CSession::RefreshItem1768Window(unsigned char alternate, int argument) {
  if (UIWindow* window = static_cast<UIWindow*>(alternate ? g_windowMgr.buyingShopMakeWnd : g_windowMgr.merchantShopMakeWnd)) {
    window->SendMsg(nullptr, UM_REFRESHITEM, argument, 0, 0, 0);
  }
}

// OFFSET: 0x00DDA5A0
// FUNCTION: fn_23340
bool CSession::RemoveMerchantPurchaseSavedItem(const ITEM_INFO& item, unsigned char alternate) {
  int index = 0;
  for (auto it = this->m_merchantPurchaseSavedItems.begin(); it != this->m_merchantPurchaseSavedItems.end(); ++it, ++index) {
    if (it->itemIndex == item.itemIndex) {
      if (alternate) {
        this->m_merchantPurchaseSavedItems.erase(it);
        this->RefreshItem1768Window(1, 0);
        return true;
      }
      it->quantity -= item.quantity;
      if (it->quantity <= 0) {
        this->m_merchantPurchaseSavedItems.erase(it);
        this->RefreshItem1768Window(0, index + 1);
        return true;
      }
      this->RefreshItem1768Window(0, 0);
      return true;
    }
  }
  if (alternate) {
    this->RefreshItem1768Window(1, 0);
  } else {
    this->RefreshItem1768Window(0, 0);
  }
  return false;
}

// OFFSET: 0x00DDA690
// FUNCTION: fn_23341
bool CSession::RemoveMerchantShopItem(const ITEM_INFO& item) {
  for (auto it = this->m_merchantShopItems.begin(); it != this->m_merchantShopItems.end(); ++it) {
    if (it->itemIndex == item.itemIndex) {
      it->quantity -= item.quantity;
      if (it->quantity <= 0) {
        this->m_merchantShopItems.erase(it);
      }
      const std::uint32_t index = item.itemIndex;
      for (auto it2 = this->m_merchantShopItems.begin(); it2 != this->m_merchantShopItems.end(); ++it2) {
        if (it2->itemIndex == index) {
          it2->flagged = 0;
          break;
        }
      }
      if (UIWindow* window = static_cast<UIWindow*>(g_windowMgr.merchantItemWnd)) {
        window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      }
      return true;
    }
  }
  if (UIWindow* window = static_cast<UIWindow*>(g_windowMgr.merchantItemWnd)) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
  return false;
}

// OFFSET: 0x00DDA8B0
// FUNCTION: fn_23343
void CSession::RemoveMerchantPurchaseItem(ITEM_INFO& item) {
  for (auto it = this->m_merchantPurchaseItems.begin(); it != this->m_merchantPurchaseItems.end(); ++it) {
    if (it->itemIndex == item.itemIndex) {
      item.itemId = it->itemId;
      it->quantity -= item.quantity;
      if (it->quantity <= 0) {
        this->m_merchantPurchaseItems.erase(it);
      }
      return;
    }
  }
}

// OFFSET: 0x00DDA920
// FUNCTION: fn_23344
void CSession::RemoveMerchantHopeToSellItem(const ITEM_INFO& item) {
  for (auto it = this->m_merchantHopeToSellItems.begin(); it != this->m_merchantHopeToSellItems.end(); ++it) {
    if (it->itemIndex == item.itemIndex) {
      it->quantity -= item.quantity;
      if (it->quantity <= 0) {
        this->m_merchantHopeToSellItems.erase(it);
      }
      return;
    }
  }
}

// OFFSET: 0x00DDA970
// FUNCTION: fn_52056
void CSession::RemoveMerchantMirrorItem(const ITEM_INFO& item) {
  for (auto it = this->m_merchantMirrorItems.begin(); it != this->m_merchantMirrorItems.end(); ++it) {
    if (it->itemIndex == item.itemIndex) {
      it->quantity -= item.quantity;
      if (it->quantity <= 0) {
        this->m_merchantMirrorItems.erase(it);
      }
      return;
    }
  }
}

// OFFSET: 0x00DDA9C0
// FUNCTION: fn_23345
void CSession::RemoveItem1718ByItemId(const ITEM_INFO& item) {
  for (auto it = this->m_shopItems.begin(); it != this->m_shopItems.end(); ++it) {
    const int itemId = std::atoi(it->itemId.c_str());
    if (itemId == std::atoi(item.itemId.c_str())) {
      if (it->quantity != -1) {
        it->quantity -= item.quantity;
        if (it->quantity <= 0) {
          this->m_shopItems.erase(it);
        }
      }
      return;
    }
  }
}

// OFFSET: 0x00DDAA50
// FUNCTION: fn_23346
void CSession::RemoveShopItem(const ITEM_INFO& item) {
  for (auto it = this->m_shopItems.begin(); it != this->m_shopItems.end(); ++it) {
    if (it->itemIndex == item.itemIndex) {
      if (it->quantity != -1) {
        it->quantity -= item.quantity;
        if (it->quantity <= 0) {
          this->m_shopItems.erase(it);
        }
      }
      return;
    }
  }
}

// OFFSET: 0x00DDAAB0
// FUNCTION: fn_23347
void CSession::RemoveItem1720ByName(const ITEM_INFO& item) {
  for (auto it = this->m_purchaseItems.begin(); it != this->m_purchaseItems.end(); ++it) {
    if (it->itemId == item.itemId) {
      it->quantity -= item.quantity;
      if (it->quantity <= 0) {
        this->m_purchaseItems.erase(it);
      }
      return;
    }
  }
}

// OFFSET: 0x00DDAC40
// FUNCTION: fn_23349
void CSession::RemoveStorageItem(const ITEM_INFO& item) {
  for (auto it = this->m_storageItems.begin(); it != this->m_storageItems.end(); ++it) {
    if (it->itemIndex == item.itemIndex) {
      it->quantity -= item.quantity;
      if (it->quantity <= 0) {
        this->m_storageItems.erase(it);
      }
      return;
    }
  }
}

// OFFSET: 0x00DDAC90
// FUNCTION: fn_23350
void CSession::ReduceShopItemQuantity(const ITEM_INFO& item) {
  for (auto it = this->m_shopItems.begin(); it != this->m_shopItems.end(); ++it) {
    if (it->itemIndex == item.itemIndex) {
      it->quantity -= item.quantity;
      if (it->quantity <= 0) {
        this->m_shopItems.erase(it);
      }
      return;
    }
  }
}

// OFFSET: 0x00DDACE0
// FUNCTION: fn_23351
bool CSession::RemoveCartItem(const ITEM_INFO& item) {
  for (auto it = this->m_cartItems.begin(); it != this->m_cartItems.end(); ++it) {
    if (it->itemIndex == item.itemIndex) {
      it->quantity -= item.quantity;
      if (it->quantity <= 0) {
        this->m_cartItems.erase(it);
      }
      const std::uint32_t index = item.itemIndex;
      for (auto it2 = this->m_cartItems.begin(); it2 != this->m_cartItems.end(); ++it2) {
        if (it2->itemIndex == index) {
          it2->flagged = 0;
          break;
        }
      }
      if (UIWindow* window = g_windowMgr.itemStoreWnd) {
        window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      }
      return true;
    }
  }
  if (UIWindow* window = g_windowMgr.itemStoreWnd) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
  return false;
}

// OFFSET: 0x00E2EC10
// FUNCTION: fn_24149
bool CSession::EquipSwapEquipmentItem(const ITEM_INFO& item) {
  const EquipSlots slots = g_session.GetEquipSlots(item.wearLocation);
  const int order[3] = {std::get<0>(slots), std::get<1>(slots), std::get<2>(slots)};

  for (int index = 0; index < 3; ++index) {
    const int slot = order[index];
    if (slot != -1) {
      this->swapEquippedItems[slot] = item;
      this->swapEquippedItems[slot].quantity = 1;
      this->swapEquippedItems[slot].expireTime = item.expireTime;
      this->swapEquippedItems[slot].bindOnEquip = item.bindOnEquip;
      this->swapEquippedItems[slot].sprite = item.sprite;
    }
  }

  if (g_windowMgr.equipWnd) {
    g_windowMgr.equipWnd->NotifyEquipmentChanged();
  }
  RefreshItemWindows(&g_windowMgr);
  return true;
}

// OFFSET: 0x00E2FC50
// FUNCTION: fn_24164
ITEM_INFO CSession::FindItemByIdentity(std::uint32_t identity, int location) {
  if (identity == 0) {
    return ITEM_INFO(0);
  }

  ITEM_INFO item = this->LookupClientItemByIdentity(identity);
  if (item.itemIndex > 0) {
    return item;
  }

  const EquipSlots slots = g_session.GetEquipSlots(location);
  const int order[3] = {std::get<0>(slots), std::get<1>(slots), std::get<2>(slots)};

  for (int index = 0; index < 3; ++index) {
    const int slot = order[index];
    if (slot != -1) {
      if (this->IsCostumeLocation(location)) {
        item = this->GetCostumeItemAt(slot);
      } else {
        item = this->GetEquippedItemAt(slot);
      }
      if (item.itemIndex == identity) {
        break;
      }
    }
  }

  if (item.itemIndex != 0) {
    return item;
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DF9560
// FUNCTION: fn_23520
int CSession::IsGuildMemberNameDifferent(const char* name) {
  std::list<GuildInfo::Member> members;
  members = g_guildInfo.m_members;
  for (auto it = members.begin(); it != members.end(); ++it) {
    if (this->IsDifferentName(name, it->name.c_str()) == 0) {
      return 1;
    }
  }

  return 0;
}

// OFFSET: 0x00DF9690
// FUNCTION: fn_23521
int CSession::IsFriendNameDifferent(const char* name) {
  for (auto it = this->m_friends.begin(); it != this->m_friends.end(); ++it) {
    if (this->IsDifferentName(name, it->name.c_str()) == 0) {
      return 1;
    }
  }

  return 0;
}

// OFFSET: 0x00DD7C30
// FUNCTION: fn_49553
void CSession::PutExchangeItem(ITEM_INFO item) {
  bool merged = false;
  for (int index = 0; index < 10; ++index) {
    if (this->m_exchangeItems[index].quantity != 0 && this->m_exchangeItems[index].itemIndex == item.itemIndex) {
      this->m_exchangeItems[index].quantity += item.quantity;
      merged = true;
      break;
    }
  }

  if (!merged) {
    for (int i = 0; i < 10; ++i) {
      if (this->m_exchangeItems[i].quantity == 0) {
        this->m_exchangeItems[i] = item;
        break;
      }
    }
  }

  if (UIWindow* window = g_windowMgr.LookupWindow(WID_EXCHANGEUI)) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00DD7D20
// FUNCTION: fn_52053
void CSession::PutItemSlot(ITEM_INFO item) {
  bool merged = false;
  for (int index = 0; index < 10; ++index) {
    if (this->m_itemSlots[index].quantity != 0 && this->m_itemSlots[index].itemIndex == item.itemIndex) {
      this->m_itemSlots[index].quantity += item.quantity;
      merged = true;
      break;
    }
  }

  if (!merged) {
    for (int i = 0; i < 10; ++i) {
      if (this->m_itemSlots[i].quantity == 0) {
        this->m_itemSlots[i] = item;
        break;
      }
    }
  }

  if (UIWindow* window = g_windowMgr.LookupWindow(WID_EXCHANGEUI)) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00DFCBB0
// FUNCTION: fn_23600
__declspec(safebuffers) bool CSession::AddExchangeItem(ITEM_INFO item) {
  int count = 0;
  for (int i = 0; i < 10; ++i) {
    if (this->m_exchangeItems[i].quantity != 0) {
      ++count;
    }
  }

  if (count == 10) {
    return false;
  }

  this->RemoveInventoryItem(item.itemIndex, item.quantity);
  this->PutExchangeItem(item);

  return true;
}

// OFFSET: 0x00D1F550
// FUNCTION: fn_21639
void CGameMode::ReceiveShowRankingSchedule(const unsigned char* packet) {
  if (packet) {
    g_session.SetShowRankingSchedule(true, packet);
  }
}
