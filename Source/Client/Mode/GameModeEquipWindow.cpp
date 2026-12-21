#include "Client/Mode/CGameMode.h"
#include "UI/Window/WindowId.h"
#include "Client/Session/Session.h"
#include "Contents/Items/ItemInfo.h"
#include "UI/Window/UIWindowMgr.h"

#include <cstdint>
#include <cstring>

namespace {
#pragma pack(push, 1)
  struct EquipWindowRecord {
    /* 0000 */ std::int16_t index;
    /* 0002 */ int itemId;
    /* 0006 */ unsigned char type;
    /* 0007 */ std::uint16_t location;
    /* 0009 */ std::uint16_t wearState;
    /* 000B */ unsigned char refine;
    /* 000C */ std::uint32_t cards[4];
    /* 001C */ std::uint32_t expireTime;
    /* 0020 */ std::uint16_t bindOnEquip;
    /* 0022 */ std::uint16_t sprite;
    /* 0024 */ unsigned char identified : 1;
    /* 0024 */ unsigned char damaged : 1;
    /* 0024 */ unsigned char etcTab : 1;
  };

  struct PACKET_ZC_MICROSCOPE {
    /* 0000 */ std::int16_t packetType;
    /* 0002 */ std::int16_t length;
    /* 0004 */ char characterName[24];
    /* 001C */ std::int16_t job;
    /* 001E */ std::int16_t head;
    /* 0020 */ std::int16_t accessory;
    /* 0022 */ std::int16_t accessory2;
    /* 0024 */ std::int16_t accessory3;
    /* 0026 */ std::int16_t robe;
    /* 0028 */ std::int16_t headPalette;
    /* 002A */ std::int16_t bodyPalette;
    /* 002C */ unsigned char sex;
  };
#pragma pack(pop)

  static_assert(sizeof(EquipWindowRecord) == 37);
  static_assert(sizeof(PACKET_ZC_MICROSCOPE) == 45);
}

// OFFSET: 0x00D325F0
// FUNCTION: fn_21743
void CGameMode::ReceiveEquipWindowMicroscope(const unsigned char* data) {
  const auto* packet = reinterpret_cast<const PACKET_ZC_MICROSCOPE*>(data);
  g_session.ResetEquipped();
  g_session.ResetAlternateCostumeItems();

  const int count = (packet->length - sizeof(PACKET_ZC_MICROSCOPE)) / sizeof(EquipWindowRecord);
  const EquipWindowRecord* records = reinterpret_cast<const EquipWindowRecord*>(packet + 1);
  for (int index = 0; index < count; ++index) {
    const EquipWindowRecord* record = &records[index];
    ITEM_INFO item;
    item.itemType = record->type;
    item.location = record->location;
    item.itemIndex = record->index;
    item.wearLocation = record->wearState;
    item.quantity = 1;
    std::memcpy(item.cards, record->cards, sizeof(item.cards));
    item.SetItemId(record->itemId);
    item.identified = record->identified;
    item.damaged = record->damaged;
    item.refiningLevel = record->refine;
    item.expireTime = record->expireTime;
    item.bindOnEquip = record->bindOnEquip;
    item.sprite = record->sprite;
    item.placeEtcTab = record->etcTab;

    if (item.wearLocation != 0) {
      if (g_session.IsCostumeLocation(item.wearLocation)) {
        g_session.EquipAlternateCostumeItem(item);
      } else {
        g_session.Equip(item);
      }
    }
  }

  g_session.m_equipViewLook[0] = packet->job;
  g_session.m_equipViewLook[1] = packet->sex;
  g_session.m_equipViewLook[2] = packet->head;
  g_session.m_equipViewLook[3] = packet->accessory;
  g_session.m_equipViewLook[4] = packet->accessory2;
  g_session.m_equipViewLook[5] = packet->accessory3;
  g_session.m_equipViewLook[6] = packet->bodyPalette;
  g_session.m_equipViewLook[7] = packet->headPalette;
  std::memcpy(g_session.m_equipViewName, packet->characterName, sizeof(g_session.m_equipViewName));
  g_session.m_equipViewLook[8] = packet->robe;

  if (!g_windowMgr.CloseWindow(WID_EQUIPWND_VIEWOTHER_1)) {
    g_windowMgr.EnsureWindow(WID_EQUIPWND_VIEWOTHER_1);
  }
}
