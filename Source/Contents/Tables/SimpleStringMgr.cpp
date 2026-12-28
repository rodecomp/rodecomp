#include "Contents/Tables/SimpleStringMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "File/CommonObject.h"
#include "Utility/Text/StringUtil.h"

#include <cstring>
#include <new>
#include <utility>

// GLOBAL: gl_24840
CSimpleStringMgr* g_simpleStringMgr = nullptr;

// OFFSET: 0x004645F0
// FUNCTION: fn_49052
// GLOBAL: gl_24863
static CCommonObject g_simpleStringObject;

// OFFSET: 0x007A9580
// FUNCTION: fn_09076
bool CSimpleStringMgr::Create() {
  if (g_simpleStringMgr) {
    return false;
  }

  g_simpleStringMgr = new (std::nothrow) CSimpleStringMgr();
  if (!g_simpleStringMgr) {
    return false;
  }

  if (!g_simpleStringMgr->m_initialized) {
    Destroy();
    return false;
  }

  return true;
}

// OFFSET: 0x007A96A0
// FUNCTION: fn_09077
void CSimpleStringMgr::Destroy() {
  if (g_simpleStringMgr) {
    delete g_simpleStringMgr;
    g_simpleStringMgr = nullptr;
  }
}

// OFFSET: 0x007A96C0
// FUNCTION: fn_51438
void CSimpleStringMgr::InsertFields(const std::vector<const char*>& fields, std::any type) {
  const int count = static_cast<int>(fields.size());
  if (count >= 2) {
    const STR_TYPE table = std::any_cast<STR_TYPE>(type);
    this->AddString(table, fields[0], fields[count - 1]);
  }
}

// OFFSET: 0x007A9C00
// FUNCTION: fn_48554
const char* CSimpleStringMgr::GetStringOrEmpty(const char* key) const {
  STR_TYPE type = static_cast<STR_TYPE>(2);
  const char* result;
  if (key == nullptr || std::strlen(key) == 0) {
    result = nullptr;
  } else {
    auto table = this->m_tables.find(type);
    if (this->m_tables.end() == table) {
      result = nullptr;
    } else {
      auto entry = table->second.find(std::string(key));
      result = table->second.end() != entry ? entry->second.c_str() : nullptr;
    }
  }
  return result != nullptr ? result : "";
}

// OFFSET: 0x007A9DA0
// FUNCTION: fn_09079
const char* CSimpleStringMgr::GetString(const char* key) {
  STR_TYPE type = STR_TYPE_EMOTION;
  if (key == nullptr || std::strlen(key) == 0) {
    return nullptr;
  }

  auto table = this->m_tables.find(type);
  if (this->m_tables.end() == table) {
    return nullptr;
  }

  auto entry = table->second.find(std::string(key));
  if (table->second.end() == entry) {
    return nullptr;
  }

  return entry->second.c_str();
}

// OFFSET: 0x007A9780
// FUNCTION: fn_09078
std::vector<std::string> CSimpleStringMgr::TransformFields(const std::vector<std::string>& fields) {
  std::vector<std::string> result;
  if (!fields.empty()) {
    result.reserve(fields.size());
  }
  for (std::string field : fields) {
    if (field.empty()) {
      field = "NO MSG";
    } else {
      ReplaceAll(field, "\\r", "\r");
      ReplaceAll(field, "\\n", "\n");
      ReplaceAll(field, "\\t", "\t");
      ReplaceAll(field, "\\'", "'");
      ReplaceAll(field, "\\\"", "\"");
      ReplaceAll(field, "\\\\", "\\");
    }
    result.push_back(std::move(field));
  }
  return result;
}

// OFFSET: 0x007AA270
// FUNCTION: fn_09080
void CSimpleStringMgr::Init() {
  this->LoadCsv("simplemsg\\msg_emotion.csv",
                [this](const std::vector<std::string>& fields) { return this->TransformFields(fields); },
                [this](const std::vector<const char*>& fields, std::any context) { this->InsertFields(fields, context); },
                STR_TYPE_EMOTION);
}

// OFFSET: 0x007AA360
// FUNCTION: fn_09081
void CSimpleStringMgr::LoadCsv(const char* name, std::function<std::vector<std::string>(std::vector<std::string>&)> transform,
                              std::function<void(std::vector<const char*>&, std::any)> insert, std::any context) {
  g_simpleStringObject.LoadCsv(name, transform, insert, context);
}

// OFFSET: 0x007AA4A0
// FUNCTION: fn_09082
void CSimpleStringMgr::AddString(STR_TYPE type, const char* key, const char* value) {
  if (IsNullOrEmpty(key) || IsNullOrEmpty(value)) {
    return;
  }

  auto table = this->m_tables.find(type);
  if (this->m_tables.end() == table) {
    std::unordered_map<std::string, std::string> entries;
    entries.emplace(key, value);
    this->m_tables.emplace(type, std::move(entries));
  } else {
    table->second.try_emplace(std::string(key), value);
  }
}

using MessageMap = std::unordered_map<int, std::string, MessageIdHash>;
using MessageBucket = MessageMap::_Unchecked_iterator;

// OFFSET: 0x00B00360
// FUNCTION: fn_18368
void FillMessageBuckets(MessageBucket* first, MessageBucket* last, const MessageBucket& value) {
  for (; first != last; ++first) {
    *first = value;
  }
}

namespace {
  struct EquipSlotDecoder {
    EquipSlots Decode(int mask) const;
  };

}

// OFFSET: 0x00AA6440
// FUNCTION: fn_17229
void UIWindowMgr::RefreshItemWindows() {
  if (this->itemWnd) {
    static_cast<UIWindow*>(this->itemWnd)->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
  if (this->shortCutWnd) {
    this->shortCutWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
  if (UIWindow* window = this->LookupWindow(WID_QUIKSLOTWND)) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
  if (this->barterMarketWnd) {
    this->barterMarketWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00DD43A0
// FUNCTION: fn_23232
EquipSlots EquipSlotDecoder::Decode(int mask) const {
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
bool CSession::AddInventoryItem(const ITEM_INFO& item, unsigned char refresh) {
  for (ITEM_INFO& value : this->m_inventoryItems) {
    if (value.itemIndex == item.itemIndex) {
      value.quantity += item.quantity;
      value.selected = item.selected;
      value.placeEtcTab = item.placeEtcTab;
      if (refresh) {
        g_windowMgr.RefreshItemWindows();
      }
      return false;
    }
  }

  this->m_inventoryItems.push_back(item);
  if (refresh) {
    g_windowMgr.RefreshItemWindows();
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
          if (UIWindow* window = g_windowMgr.merchantShopMakeWnd) {
            window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
          }
        }
      }
      return false;
    }
  }

  this->m_merchantPurchaseSavedItems.push_back(item);
  if (refresh == 1) {
    UIWindow* window = alternate ? g_windowMgr.buyingShopMakeWnd : g_windowMgr.merchantShopMakeWnd;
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
      if (UIWindow* window = g_windowMgr.merchantItemWnd) {
        window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      }
      return false;
    }
  }

  this->m_merchantShopItems.push_back(item);
  if (UIWindow* window = g_windowMgr.merchantItemWnd) {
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
bool CSession::AddCartItem(const ITEM_INFO& item, unsigned char refresh) {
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
  EquipmentProperties::CEquipmentPropertiesMgr::GetInstance()->EquipWearable(&item, *name == '\0');
  g_windowMgr.InvalidateFrames();
  return true;
}

// OFFSET: 0x00DFC9B0
// FUNCTION: fn_23599
bool CSession::OnItemEquipped(ITEM_INFO& item) {
  g_windowMgr.SendNotice(
    UIM_PUSHINTOCHATHISTORY,
    reinterpret_cast<std::intptr_t>(FormatOwnedString("%s%s", item.DisplayName(0).c_str(), LookupMessage(MSI_ITEM_IS_EQUIPED)).c_str()), 0xC8FF00,
    CHAT_MESSAGE_EQUIP, 0, 0
  );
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
    EquipmentProperties::CEquipmentPropertiesMgr::GetInstance()->EquipWearable(&item, true);
    g_windowMgr.InvalidateFrames();
  }

  if (item.wearLocation != EQP_AMMO) {
    this->RemoveInventoryItem(item.itemIndex, 1);
  }
  if (UIWindow* window = g_windowMgr.itemParamChangeDisplayWnd) {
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
      g_windowMgr.SendNotice(
        UIM_PUSHINTOCHATHISTORY,
        reinterpret_cast<std::intptr_t>(FormatOwnedString("%s%s", item.DisplayName(0).c_str(), LookupMessage(MSI_ITEM_IS_REMOVED)).c_str()), 0xFF,
        CHAT_MESSAGE_EQUIP, 0, 0
      );
    }
    this->equippedArrowIndex = 0;
    g_windowMgr.InvalidateFrames();

    CGameMode* mode = g_modeMgr.GetGameMode();
    if (mode != nullptr) {
      auto it = std::find_if(g_activeSkillEffects.begin(), g_activeSkillEffects.end(), [](const ActiveSkillEffect& effect) {
        return effect.id == EFST_CLIENT_ONLY_EQUIP_ARROW;
      });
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
        g_windowMgr.SendNotice(
          UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(FormatOwnedString("%s%s", removed.DisplayName(0).c_str(), message).c_str()), 0xFF,
          CHAT_MESSAGE_EQUIP, 0, 0
        );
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

        g_windowMgr.RefreshItemWindows();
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

  EquipmentProperties::CEquipmentPropertiesMgr::GetInstance()->UnequipWearable(location);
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
  g_windowMgr.RefreshItemWindows();
}

// OFFSET: 0x00DD88C0
// FUNCTION: fn_23314
void CSession::ClearItems1760And1748() {
  this->ClearMerchantHopeToSellItems();
  this->ClearMerchantMirrorItems();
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
      if (actor && static_cast<CAbleToMakeEffect*>(actor)->HasId(EF_PARTY) == true) {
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

// OFFSET: 0x00DD91C0
// FUNCTION: fn_23333
int CSession::IsDifferentName(const char* name, const char* other) {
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
void CSession::RemoveMerchantPurchaseItemByItemId(ITEM_INFO& item) {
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
  g_windowMgr.RefreshItemWindows();
}

// OFFSET: 0x00DFF0E0
// FUNCTION: fn_23609
void CSession::RefreshMerchantShopMakeWindow(unsigned char alternate, int argument) {
  if (UIWindow* window = alternate ? g_windowMgr.buyingShopMakeWnd : g_windowMgr.merchantShopMakeWnd) {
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
        this->RefreshMerchantShopMakeWindow(1, 0);
        return true;
      }
      it->quantity -= item.quantity;
      if (it->quantity <= 0) {
        this->m_merchantPurchaseSavedItems.erase(it);
        this->RefreshMerchantShopMakeWindow(0, index + 1);
        return true;
      }
      this->RefreshMerchantShopMakeWindow(0, 0);
      return true;
    }
  }
  if (alternate) {
    this->RefreshMerchantShopMakeWindow(1, 0);
  } else {
    this->RefreshMerchantShopMakeWindow(0, 0);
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
      if (UIWindow* window = g_windowMgr.merchantItemWnd) {
        window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      }
      return true;
    }
  }
  if (UIWindow* window = g_windowMgr.merchantItemWnd) {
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
void CSession::RemoveShopItemByItemId(const ITEM_INFO& item) {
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
void CSession::RemovePurchaseItemByName(const ITEM_INFO& item) {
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
  g_windowMgr.RefreshItemWindows();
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

// OFFSET: 0x00DFB9D0
// FUNCTION: fn_23584
int CSession::HasRequiredItems() const {
  auto it = this->m_storageItems.begin();
  while (it != this->m_storageItems.end()) {
    const ITEM_INFO& required = *it;
    const ITEM_INFO owned = this->LookupClientItemByIdentity(required.itemIndex);
    if (owned.itemIndex <= 0 || owned.quantity < required.quantity) {
      return 0;
    }
    ++it;
  }

  return 1;
}

// OFFSET: 0x00DFBD90
// FUNCTION: fn_23588
bool CSession::IsSlotItemIdentity(std::uint32_t id) const {
  if (id != 0 && id == this->equippedArrowIndex) {
    return true;
  }

  for (int index = 0; index < 10; ++index) {
    if (this->equippedItems[index].quantity == 1 && this->equippedItems[index].itemIndex == id) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00DFBDE0
// FUNCTION: fn_23589
bool CSession::HasInventoryItem(std::uint32_t id) const {
  for (const ITEM_INFO& value : this->m_inventoryItems) {
    if (value.itemIndex == id) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00DFBE40
// FUNCTION: fn_23591
bool CSession::HasItemId(int itemId) const {
  const ITEM_INFO owned = this->LookupClientItemByIdentity(this->equippedArrowIndex);
  if (owned.itemIndex > 0 && std::atoi(owned.itemId.c_str()) == itemId) {
    return true;
  }

  const ITEM_INFO* const equipped = this->equippedItems.data();
  const ITEM_INFO* const costume = this->costumeItems.data();
  for (int index = 0; index < 10; ++index) {
    if (std::atoi(equipped[index].itemId.c_str()) == itemId || std::atoi(costume[index].itemId.c_str()) == itemId) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00DFBF70
// FUNCTION: fn_23592
bool CSession::HasItemCount(int itemId, int count) const {
  const ITEM_INFO owned = this->LookupClientItemByIdentity(this->equippedArrowIndex);
  if (owned.itemIndex > 0 && std::atoi(owned.itemId.c_str()) == itemId) {
    return true;
  }

  for (int index = 0; index < 10; ++index) {
    if (std::atoi(this->equippedItems[index].itemId.c_str()) == itemId && this->equippedItems[index].refiningLevel >= count) {
      return true;
    }
    if (std::atoi(this->costumeItems[index].itemId.c_str()) == itemId && this->costumeItems[index].refiningLevel >= count) {
      return true;
    }
  }

  return false;
}
