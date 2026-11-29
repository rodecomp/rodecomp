#ifndef RAGNAROK_SOURCE_CONTENTS_ITEMS_ITEMDESCRIPTION_H
#define RAGNAROK_SOURCE_CONTENTS_ITEMS_ITEMDESCRIPTION_H

#include <map>
#include <vector>

struct ItemCardName;
struct ITEM_INFO;

class ITEM_DESC {
public:
  ITEM_DESC();
#ifdef RAGNAROK_INLINE_ITEM_DESC_COPY
  ITEM_DESC(const ITEM_DESC& other) = default;
#else
  ITEM_DESC(const ITEM_DESC& other);
#endif
  virtual ~ITEM_DESC();
  ITEM_DESC& operator=(const ITEM_DESC& other);

  /* 0004 */ const char* identifiedName;
  /* 0008 */ const char* identifiedResource;
  /* 000C */ std::vector<const char*> identifiedDescription;
  /* 0018 */ const char* unidentifiedName;
  /* 001C */ const char* unidentifiedResource;
  /* 0020 */ std::vector<const char*> unidentifiedDescription;
  /* 002C */ int descriptionFlags;
  /* 0030 */ int slots;
  /* 0034 */ std::vector<int> descriptionValues;
  /* 0040 */ int viewId;
};

#ifdef RAGNAROK_INLINE_ITEM_DESC_COPY
template __declspec(noinline) std::vector<const char*>::vector(const std::vector<const char*>&);
#endif

// OFFSET: 0x006D3610
// FUNCTION: fn_06541
inline ITEM_DESC::~ITEM_DESC() = default;

extern std::map<int, ITEM_DESC> g_itemDescriptions;
extern std::map<int, std::vector<const char*>> g_metalProcessItems;
extern std::map<int, std::vector<const char*>> g_bookItemNames;

ITEM_DESC& FindItemDescription(int id, std::map<int, ITEM_DESC>& values);
ITEM_DESC& EnsureItemDescription(int id, std::map<int, ITEM_DESC>& values);
ITEM_DESC& FindItemDescription(int id);
ItemCardName& EnsureItemCardName(int id, std::map<int, ItemCardName>& values);
std::vector<const char*>& EnsureItemDescriptionLines(int id, std::map<int, std::vector<const char*>>& values);
const std::vector<const char*>& FindMetalProcessItems(int id);
bool IsBookItem(int id);

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(ITEM_DESC) == 68);
#endif

#endif
