#ifndef RAGNAROK_SOURCE_UI_EDIT_ITEMTAGRETIREMENT_H
#define RAGNAROK_SOURCE_UI_EDIT_ITEMTAGRETIREMENT_H

#include <array>
#include <cstddef>
#include <list>

class UIWindow;

enum ItemLinkDelimiter : int {
  ITEM_LINK_DELIMITER_REFINE = 3,
  ITEM_LINK_DELIMITER_SPRITE = 4,
  ITEM_LINK_DELIMITER_GRADE = 5,
  ITEM_LINK_DELIMITER_CARD = 7,
  ITEM_LINK_DELIMITER_OPTION_ID = 9,
  ITEM_LINK_DELIMITER_OPTION_PARAMETER = 10,
  ITEM_LINK_DELIMITER_OPTION_VALUE = 11,
};

struct ItemTagRecord {
  /* 0000 */ UIWindow* child;
  /* 0004 */ char number[64];
  /* 0044 */ char name[128];
  /* 00C4 */ char link[256];
  /* 01C4 */ int index;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(ItemTagRecord) == 456);
static_assert(offsetof(ItemTagRecord, child) == 0x0000);
static_assert(offsetof(ItemTagRecord, number) == 0x0004);
static_assert(offsetof(ItemTagRecord, name) == 0x0044);
static_assert(offsetof(ItemTagRecord, link) == 0x00C4);
static_assert(offsetof(ItemTagRecord, index) == 0x01C4);
#endif

#endif
