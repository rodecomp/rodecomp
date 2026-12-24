#ifndef RAGNAROK_SOURCE_CONTENTS_ITEMS_ITEMSLOTRECORDS_H
#define RAGNAROK_SOURCE_CONTENTS_ITEMS_ITEMSLOTRECORDS_H

#include "Contents/Items/ItemInfo.h"

#include <cstdint>

struct ItemCardSlots {
  /* 0000 */ std::uint32_t cards[4];
};

struct ItemSlotOptions {
  /* 0000 */ ItemOptionRecord options[5];
};

static_assert(sizeof(ItemSlotOptions) == 0x19);

#endif
