#include "Contents/Items/ItemInfo.h"
#include "Client/Replay/Replay.h"

#include <cstdlib>
#include <vector>

// INLINED
static void AppendReplayRecord(std::vector<unsigned char>& records, const std::vector<unsigned char>& record) {
  records.insert(records.end(), record.begin(), record.end());
}

// OFFSET: 0x006D70E0
// FUNCTION: fn_06590
std::vector<unsigned char> ITEM_INFO::Serialize() const {
  std::vector<unsigned char> result;
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_BEGIN, nullptr, 0));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_ITEM_TYPE, &this->itemType, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_ITEM_INDEX, &this->itemIndex, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_LOCATION, &this->location, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_WEAR_LOCATION, &this->wearLocation, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_QUANTITY, &this->quantity, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_PRICE, &this->price, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_REAL_PRICE, &this->realPrice, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_CARDS, this->cards, 16));
  const int id = std::atoi(this->itemId.c_str());
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_ITEM_ID, &id, 4));
  AppendReplayRecord(
    result, BuildReplayTaggedRecord(ITEM_INFO_TAG_DISPLAY_NAME, this->displayName.c_str(), static_cast<std::uint32_t>(this->displayName.size()))
  );
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_IDENTIFIED, &this->identified, 1));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_DAMAGED, &this->damaged, 1));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_REFINING_LEVEL, &this->refiningLevel, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_BIND_ON_EQUIP, &this->bindOnEquip, 2));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_EXPIRE_TIME, &this->expireTime, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_SPRITE, &this->sprite, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_GRADE, &this->grade, 2));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_OPTION_COUNT, &this->optionCount, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_OPTIONS, this->options, 25));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_END, nullptr, 0));
  return result;
}
