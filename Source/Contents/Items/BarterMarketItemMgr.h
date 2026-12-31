#ifndef RAGNAROK_SOURCE_CONTENTS_ITEMS_BARTERMARKETITEMMGR_H
#define RAGNAROK_SOURCE_CONTENTS_ITEMS_BARTERMARKETITEMMGR_H

#include "Contents/Items/ItemInfo.h"

#include <map>

struct BarterMarketItem {
  /* 0000 */ std::string name;
  /* 0018 */ int value = 0;
  /* 001C */ int itemType = 0;
  /* 0020 */ int price = 0;
  /* 0024 */ bool identified = true;
  /* 0028 */ int currencyAmount = 0;
  /* 002C */ int currencyItemId = 0;
  /* 0030 */ int weight = 0;
  /* 0034 */ int field_34 = 0;
  /* 0038 */ bool unlimited = false;
  /* 003C */ int id = -1;
  /* 0040 */ int location = 0;
  /* 0044 */ int viewSprite = 0;

  BarterMarketItem();
  // OFFSET: 0x005D7020
  // FUNCTION: fn_03719
  BarterMarketItem(const BarterMarketItem& other) = default;
  ~BarterMarketItem();
  ITEM_INFO ToItemInfo() const;
};

static_assert(sizeof(BarterMarketItem) == 0x48);

class CBarterMarketItemMgr {
public:
  CBarterMarketItemMgr();
  void RefreshRequiredItems();
  void Clear();
  static bool CreateInstance();
  void AddPurchaseItem(const BarterMarketItem& item);

  void PushItem(const BarterMarketItem& item);

  void RemovePurchaseItem(const BarterMarketItem& item);
  bool HasPurchaseItemByName(std::string name);
  std::pair<bool, BarterMarketItem> FindItem(int id);
  std::pair<bool, BarterMarketItem> FindPurchaseItem(int id);
  int GetPurchaseQuantityByName(std::string name);
  int GetStockQuantity(int id);
  int GetWeightById(int id);
  int GetPurchaseQuantity(int id);
  float GetTotalWeight();
  std::list<BarterMarketItem>* GetItems();
  std::list<BarterMarketItem>* GetPurchaseItems();
  int GetPurchaseItemCount();
  std::map<int, int>* GetRequiredItems();
  static void DestroyInstance();

  virtual ~CBarterMarketItemMgr();

  /* 0004 */ bool initialized;
  /* 0008 */ std::list<BarterMarketItem> items;
  /* 0010 */ std::list<BarterMarketItem> purchaseItems;
  /* 0018 */ std::map<int, int> totals;

private:
  void AddPurchaseQuantity(const BarterMarketItem& item);
  void TakeStockQuantity(const BarterMarketItem& item);
  void RemovePurchaseQuantity(const BarterMarketItem& item);
  void RestoreStockQuantity(const BarterMarketItem& item);
};

static_assert(sizeof(CBarterMarketItemMgr) == 0x20);

struct BarterChunk16 {
  /* 0000 */ int itemId = 0;
  /* 0004 */ int refine = 0;
  /* 0008 */ int amount = 0;
  /* 000C */ int itemType = 0;

  ~BarterChunk16() {}
};

struct BarterMarketEntry {
  /* 0000 */ int itemType = 0;
  /* 0004 */ int value = 0;
  /* 0008 */ int price = 0;
  /* 000C */ std::string name;
  /* 0024 */ bool identified = true;
  /* 0028 */ int refine = 0;
  /* 002C */ float weight = 0.0f;
  /* 0030 */ bool unlimited = false;
  /* 0034 */ int id = 0;
  /* 0038 */ int location = 0;
  /* 003C */ int viewSprite = 0;
  /* 0040 */ std::vector<BarterChunk16> chunks;

  BarterMarketEntry();

  // OFFSET: 0x005D8DA0
  // FUNCTION: fn_03752
  BarterMarketEntry(const BarterMarketEntry& other) = default;

  // OFFSET: 0x00845020
  // FUNCTION: fn_10571
  BarterMarketEntry& operator=(const BarterMarketEntry& other) = default;

  ~BarterMarketEntry();

  ITEM_INFO ToItemInfo() const;
};

static_assert(sizeof(BarterMarketEntry) == 0x4C);

class CExpandedBarterMarketItemMgr {
public:
  CExpandedBarterMarketItemMgr();
  static bool CreateInstance();
  void RemovePurchaseItem(const BarterMarketEntry& entry);
  void AddPurchaseItem(const BarterMarketEntry& entry);
  bool HasPurchaseItemByName(std::string name);
  std::pair<bool, BarterMarketEntry> FindItem(int id);
  std::pair<bool, BarterMarketEntry> FindPurchaseItem(int id);
  void AddItem(const BarterMarketEntry& source);
  void Clear();
  std::vector<BarterMarketEntry>* GetItems();
  int GetStockQuantity(int id);
  float GetItemWeightById(int id);
  std::vector<BarterMarketEntry>* GetPurchaseItems();
  int GetPurchaseItemCount();
  int GetPurchaseQuantity(int id);
  std::vector<BarterChunk16>* GetRequiredItems();
  float GetTotalWeight();
  void LoadInventoryItems();
  bool HasRequiredItems();
  bool TakeRequiredItem(const BarterChunk16& chunk);
  static void DestroyInstance();

  virtual ~CExpandedBarterMarketItemMgr();

  /* 0008 */ bool initialized;
  /* 000C */ std::vector<BarterMarketEntry> items;
  /* 0018 */ std::vector<BarterMarketEntry> entries;
  /* 0024 */ std::vector<BarterChunk16> chunks;
  /* 0030 */ std::multimap<int, ITEM_INFO> itemInfos;
  /* 0038 */ __int64 total;

private:
  void RemovePurchaseQuantity(const BarterMarketEntry& entry);
  void AddPurchaseQuantity(const BarterMarketEntry& entry);
  void RestoreItemQuantity(const BarterMarketEntry& entry);
  void TakeItemQuantity(const BarterMarketEntry& entry);
  void RemoveRequiredItem(BarterChunk16 chunk, int count);
  void AddRequiredItem(BarterChunk16 chunk, int count);
  void RecalculateTotal();
};

static_assert(sizeof(CExpandedBarterMarketItemMgr) == 0x40);

extern CBarterMarketItemMgr* g_barterMarketItemMgr;
extern CExpandedBarterMarketItemMgr* g_expandedBarterMarketItemMgr;

#endif
