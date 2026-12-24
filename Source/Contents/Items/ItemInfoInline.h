#ifndef RAGNAROK_SOURCE_CONTENTS_ITEMS_ITEMINFOINLINE_H
#define RAGNAROK_SOURCE_CONTENTS_ITEMS_ITEMINFOINLINE_H

#include "Contents/Items/ItemInfo.h"

#include <cstdlib>

// OFFSET: 0x005FCCF0
// FUNCTION: fn_04106
inline int ITEM_INFO::GetItemId() const {
  return std::atoi(this->itemId.c_str());
}

#endif
