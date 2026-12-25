#include "Contents/Items/BarterMarketItemMgr.h"

#include "Contents/Items/ItemInfo.h"

#include <cstdint>

// OFFSET: 0x00AE73A0
// FUNCTION: fn_18072
BarterMarketItem::BarterMarketItem() {}

// OFFSET: 0x00AE7450
// FUNCTION: fn_18073
BarterMarketEntry::BarterMarketEntry() {}

// OFFSET: 0x00AE7510
// FUNCTION: fn_18074
BarterMarketItem::~BarterMarketItem() = default;

// OFFSET: 0x00AE7560
// FUNCTION: fn_18075
BarterMarketEntry::~BarterMarketEntry() = default;

// OFFSET: 0x00AE75C0
// FUNCTION: fn_18076
ITEM_INFO BarterMarketItem::ToItemInfo() const {
  ITEM_INFO item;
  item.itemType = this->itemType;
  item.quantity = this->value;
  item.price = this->price;
  item.itemId = this->name;
  item.identified = 1;
  item.location = this->location;
  item.sprite = this->viewSprite;
  return item;
}

// OFFSET: 0x00AE7660
// FUNCTION: fn_18077
ITEM_INFO BarterMarketEntry::ToItemInfo() const {
  ITEM_INFO item;
  item.itemType = this->itemType;
  item.quantity = this->value;
  item.price = this->price;
  item.itemId = this->name;
  item.refiningLevel = this->refine;
  item.identified = 1;
  item.priceFactor = static_cast<std::uint16_t>(this->weight);
  item.location = this->location;
  item.sprite = this->viewSprite;
  return item;
}
