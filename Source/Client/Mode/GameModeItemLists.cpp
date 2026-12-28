#include "Client/Mode/CGameMode.h"
#include "UI/Window/WindowId.h"
#include "Contents/Items/InventoryType.h"
#include "Client/Session/Session.h"
#include "Contents/ClientState.h"
#include "Contents/CombatTypes.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"
#include "Contents/Pet/PetEvolutionMgr.h"
#include "UI/Items/UIItemStoreWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Items/ItemId.h"
#include "UI/Window/UIEnums.h"

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <new>
#include <string>

// GLOBAL: gl_25206
unsigned char g_gameModePacketBuffer[0x10000];

namespace {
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

  struct ItemListRecord {
    /* 0000 */ std::int16_t index;
    /* 0002 */ int itemId;
    /* 0006 */ unsigned char type;
    /* 0007 */ std::int16_t amount;
    /* 0009 */ int wearState;
    /* 000D */ std::uint32_t cards[4];
    /* 001D */ int expireTime;
    /* 0021 */ unsigned char identified : 1;
    /* 0021 */ unsigned char placeEtcTab : 1;
  };
#pragma pack(pop)
}

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(ItemRandomOption) == 5);
static_assert(sizeof(ItemAddPacket) == 0x20);
static_assert(sizeof(ItemAddOptionsPacket) == 0x39);
static_assert(sizeof(ItemAddGradePacket) == 0x3A);
static_assert(sizeof(ItemListRecord) == 0x22);
#endif

namespace {
#pragma pack(push, 1)
  struct EquipListRecord {
    /* 0000 */ std::int16_t index;
    /* 0002 */ int itemId;
    /* 0006 */ unsigned char type;
    /* 0007 */ std::uint32_t location;
    /* 000B */ std::uint32_t wearState;
    /* 000F */ unsigned char refine;
    /* 0010 */ std::uint32_t cards[4];
    /* 0020 */ std::uint32_t expireTime;
    /* 0024 */ std::uint16_t bindOnEquip;
    /* 0026 */ std::uint16_t sprite;
    /* 0028 */ unsigned char optionCount;
    /* 0029 */ ItemRandomOptions options;
    /* 0042 */ unsigned char identified : 1;
    /* 0042 */ unsigned char damaged : 1;
    /* 0042 */ unsigned char etcTab : 1;
  };

  struct InventoryStartPacket {
    /* 0000 */ std::int16_t id;
    /* 0002 */ std::int16_t length;
    /* 0004 */ unsigned char listType;
    /* 0005 */ char title[1];
  };
#pragma pack(pop)

  static_assert(sizeof(EquipListRecord) == 0x43);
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



// OFFSET: 0x00D1F5A0
// FUNCTION: fn_21640
void CGameMode::ReceiveItem1738Add(const unsigned char* data) {
  auto AddCartPacketItem = [](std::int16_t index, int amount, int itemId, unsigned char type, unsigned char identified, unsigned char damaged, unsigned char refine, std::uint32_t card1, std::uint32_t card2, std::uint32_t card3, std::uint32_t card4, ItemRandomOptions options, std::int16_t grade) {
    ITEM_INFO item;
    item.itemIndex = index;
    item.quantity = amount;
    item.SetItemId(itemId);
    item.identified = identified;
    item.damaged = damaged;
    item.refiningLevel = refine;
    item.itemType = type;
    int* cards = item.cards;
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
  };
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
    /* 0007 */ int amount;
    /* 000B */ unsigned char identified;
    /* 000C */ unsigned char damaged;
    /* 000D */ unsigned char refine;
    /* 000E */ std::uint32_t cards[4];
  };

  struct ItemAddSlotOptionsPacket {
    /* 0000 */ std::int16_t id;
    /* 0002 */ int itemId;
    /* 0006 */ unsigned char type;
    /* 0007 */ int amount;
    /* 000B */ unsigned char identified;
    /* 000C */ unsigned char damaged;
    /* 000D */ unsigned char refine;
    /* 000E */ std::uint32_t cards[4];
    /* 001E */ ItemRandomOptions options;
  };
#pragma pack(pop)

// INLINED
static __forceinline void AddExchangePacketItem(int itemId, unsigned char type, int amount, unsigned char identified,
                                                unsigned char damaged, unsigned char refine, std::uint32_t card1,
                                                std::uint32_t card2, std::uint32_t card3, std::uint32_t card4,
                                                ItemRandomOptions options) {
  if (amount < 0) {
    g_modeMgr.currentMode->SendMsg(MM_CANCEL_EXCHANGE_ITEM, 0, 0, 0, 0);
  }

  if (itemId == ITEMID_NONE) {
    g_session.SetOtherExchangeMoney(amount);
    return;
  }

  ITEM_INFO item;
  item.itemType = type;
  item.SetItemId(itemId);
  item.damaged = damaged;
  item.identified = identified;
  item.refiningLevel = refine;
  int* cards = item.cards;
  cards[0] = card1;
  cards[1] = card2;
  cards[2] = card3;
  cards[3] = card4;
  item.itemIndex = 0xFFFFFFFF;
  item.quantity = amount;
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
  AddExchangePacketItem(packet->itemId, packet->type, packet->amount, packet->identified, packet->damaged,
                        packet->refine, packet->cards[0], packet->cards[1], packet->cards[2], packet->cards[3],
                        options);
}

// OFFSET: 0x00D1F970
// FUNCTION: fn_21642
void CGameMode::ReceiveItemSlotOptions(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const ItemAddSlotOptionsPacket*>(data);
  AddExchangePacketItem(packet->itemId, packet->type, packet->amount, packet->identified, packet->damaged,
                        packet->refine, packet->cards[0], packet->cards[1], packet->cards[2], packet->cards[3],
                        packet->options);
}

// OFFSET: 0x00D1FDA0
// FUNCTION: fn_21644
void CGameMode::ReceiveItem1740Add(const unsigned char* data) {
  auto AddMerchantShopPacketItem = [](std::int16_t index, int amount, int itemId, unsigned char type, unsigned char identified, unsigned char damaged, unsigned char refine, std::uint32_t card1, std::uint32_t card2, std::uint32_t card3, std::uint32_t card4, ItemRandomOptions options, std::int16_t grade) {
    ITEM_INFO item;
    item.itemIndex = index;
    item.quantity = amount;
    item.SetItemId(itemId);
    item.identified = identified;
    item.damaged = damaged;
    item.refiningLevel = refine;
    item.itemType = type;
    int* cards = item.cards;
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
  };
  const auto* packet = reinterpret_cast<const ItemAddPacket*>(data);
  ItemRandomOptions options = {0};
  AddMerchantShopPacketItem(packet->index, packet->amount, packet->itemId, packet->type, packet->identified,
                            packet->damaged, packet->refine, packet->cards[0], packet->cards[1], packet->cards[2],
                            packet->cards[3], options, 0);
}

// OFFSET: 0x00D1FF70
// FUNCTION: fn_21645
void CGameMode::ReceiveItem1740AddOptions(const unsigned char* data) {
  auto AddMerchantShopPacketItem = [](std::int16_t index, int amount, int itemId, unsigned char type, unsigned char identified, unsigned char damaged, unsigned char refine, std::uint32_t card1, std::uint32_t card2, std::uint32_t card3, std::uint32_t card4, ItemRandomOptions options, std::int16_t grade) {
    ITEM_INFO item;
    item.itemIndex = index;
    item.quantity = amount;
    item.SetItemId(itemId);
    item.identified = identified;
    item.damaged = damaged;
    item.refiningLevel = refine;
    item.itemType = type;
    int* cards = item.cards;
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
  };
  const auto* packet = reinterpret_cast<const ItemAddOptionsPacket*>(data);
  AddMerchantShopPacketItem(packet->index, packet->amount, packet->itemId, packet->type, packet->identified,
                            packet->damaged, packet->refine, packet->cards[0], packet->cards[1], packet->cards[2],
                            packet->cards[3], packet->options, 0);
}

// OFFSET: 0x00D20180
// FUNCTION: fn_21646
void CGameMode::ReceiveItem1740AddGrade(const unsigned char* data) {
  auto AddMerchantShopPacketItem = [](std::int16_t index, int amount, int itemId, unsigned char type, unsigned char identified, unsigned char damaged, unsigned char refine, std::uint32_t card1, std::uint32_t card2, std::uint32_t card3, std::uint32_t card4, ItemRandomOptions options, std::int16_t grade) {
    ITEM_INFO item;
    item.itemIndex = index;
    item.quantity = amount;
    item.SetItemId(itemId);
    item.identified = identified;
    item.damaged = damaged;
    item.refiningLevel = refine;
    item.itemType = type;
    int* cards = item.cards;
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
  };
  const auto* packet = reinterpret_cast<const ItemAddGradePacket*>(data);
  AddMerchantShopPacketItem(packet->index, packet->amount, packet->itemId, packet->type, packet->identified,
                            packet->damaged, packet->refine, packet->cards[0], packet->cards[1], packet->cards[2],
                            packet->cards[3], packet->options, packet->grade);
}

// OFFSET: 0x00D204B0
// FUNCTION: fn_21647
void CGameMode::ReceiveItem1738AddOptions(const unsigned char* data) {
  auto AddCartPacketItem = [](std::int16_t index, int amount, int itemId, unsigned char type, unsigned char identified, unsigned char damaged, unsigned char refine, std::uint32_t card1, std::uint32_t card2, std::uint32_t card3, std::uint32_t card4, ItemRandomOptions options, std::int16_t grade) {
    ITEM_INFO item;
    item.itemIndex = index;
    item.quantity = amount;
    item.SetItemId(itemId);
    item.identified = identified;
    item.damaged = damaged;
    item.refiningLevel = refine;
    item.itemType = type;
    int* cards = item.cards;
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
  };
  const auto* packet = reinterpret_cast<const ItemAddOptionsPacket*>(data);
  AddCartPacketItem(packet->index, packet->amount, packet->itemId, packet->type, packet->identified, packet->damaged,
                    packet->refine, packet->cards[0], packet->cards[1], packet->cards[2], packet->cards[3],
                    packet->options, 0);
}

// OFFSET: 0x00D206C0
// FUNCTION: fn_21648
void CGameMode::ReceiveItem1738AddGrade(const unsigned char* data) {
  auto AddCartPacketItem = [](std::int16_t index, int amount, int itemId, unsigned char type, unsigned char identified, unsigned char damaged, unsigned char refine, std::uint32_t card1, std::uint32_t card2, std::uint32_t card3, std::uint32_t card4, ItemRandomOptions options, std::int16_t grade) {
    ITEM_INFO item;
    item.itemIndex = index;
    item.quantity = amount;
    item.SetItemId(itemId);
    item.identified = identified;
    item.damaged = damaged;
    item.refiningLevel = refine;
    item.itemType = type;
    int* cards = item.cards;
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
  };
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
    int* cards = item.cards;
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
    int* cards = item.cards;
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

      EquipmentProperties::CEquipmentPropertiesMgr* manager = EquipmentProperties::CEquipmentPropertiesMgr::GetInstance();
      const int itemId = std::atoi(item.itemId.c_str());
      const int kind = EQUIP_EXPANSION_PET;
      manager->AddExpansion(kind, itemId, false);
    }
  }

}

// OFFSET: 0x00D42FB0
// FUNCTION: fn_21831
void CGameMode::ReceiveEquipListPart(unsigned char listType, int count, const unsigned char* data) {
  const EquipListRecord* records = reinterpret_cast<const EquipListRecord*>(data);
  switch (listType) {
  case INVTYPE_STORAGE:
  case INVTYPE_GUILD_STORAGE:
    for (int i = 0; i < count; ++i) {
      const EquipListRecord& record = records[i];
      AddStorageEquipItem(
        record.type, record.location, record.index, record.wearState, record.cards[0], record.cards[1], record.cards[2], record.cards[3], record.itemId,
        record.identified, record.damaged, record.refine, record.expireTime, record.bindOnEquip, record.sprite, record.etcTab, record.options, 0
      );
    }
    break;
  case INVTYPE_INVENTORY:
    for (int i = 0; i < count; ++i) {
      const EquipListRecord& record = records[i];
      AddInventoryEquipItem(
        record.type, record.location, record.index, record.wearState, record.cards[0], record.cards[1], record.cards[2], record.cards[3], record.itemId,
        record.identified, record.damaged, record.refine, record.expireTime, record.bindOnEquip, record.sprite, record.etcTab, record.options, 0
      );
    }
    break;
  case INVTYPE_CART:
    for (int i = 0; i < count; ++i) {
      const EquipListRecord& record = records[i];
      [&](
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
    int* cards = item.cards;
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
}(
        record.type, record.location, record.index, record.wearState, record.cards[0], record.cards[1], record.cards[2], record.cards[3], record.itemId,
        record.identified, record.damaged, record.refine, record.expireTime, record.bindOnEquip, record.sprite, record.etcTab, record.options, 0
      );
    }
    break;
  }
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
      [&](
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
    int* cards = item.cards;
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
}(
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
    item.wearLocation = record->wearState;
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
    g_windowMgr.RefreshItemWindows();
    break;
  case INVTYPE_CART:
    g_session.RefreshItem1740Window();
    break;
  }
}

// OFFSET: 0x00D44600
// FUNCTION: fn_21835
void CGameMode::ReceiveInventoryStart(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const InventoryStartPacket*>(data);
  const auto* header = reinterpret_cast<const InventoryStartPacket*>(g_gameModePacketBuffer);
  const int length = header->length - offsetof(InventoryStartPacket, title);
  const unsigned char listType = header->listType;
  if (length > 24) {
    return;
  }

  switch (listType) {
  case INVTYPE_STORAGE:
  case INVTYPE_GUILD_STORAGE: {
    char title[24] = {};
    memcpy_s(title, sizeof(title), packet->title, length);
    UIItemStoreWnd* window = static_cast<UIItemStoreWnd*>(g_windowMgr.EnsureWindow(WID_ITEMSTOREWND));
    if (window) {
      const std::size_t titleLength = std::strlen(title);
      if (titleLength != 0) {
        window->SetTitle(std::string(title, titleLength));
      }
    }
    break;
  }
  case INVTYPE_INVENTORY:
    g_session.ClearInventory();
    g_session.ResetEquipment();
    g_session.ResetCostumeItems();
    break;
  case INVTYPE_CART:
    g_session.ClearMerchantShopItems();
    break;
  }
}
