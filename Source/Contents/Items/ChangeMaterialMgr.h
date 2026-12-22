#ifndef RAGNAROK_SOURCE_CONTENTS_ITEMS_CHANGEMATERIALMGR_H
#define RAGNAROK_SOURCE_CONTENTS_ITEMS_CHANGEMATERIALMGR_H

#include <map>
#include <string>
#include <string_view>
#include <vector>

struct lua_State;

struct ChangeMaterialEntry {
  // INLINED
  ChangeMaterialEntry() : itemId(0), count(0) {}
  // INLINED
  ChangeMaterialEntry(int itemId, int count) : itemId(itemId), count(count) {}
  // INLINED
  ChangeMaterialEntry(const ChangeMaterialEntry& other) : itemId(other.itemId), count(other.count) {}
  ChangeMaterialEntry& operator=(const ChangeMaterialEntry& other) = default;
  // INLINED
  ~ChangeMaterialEntry() {}

  /* 0000 */ int itemId;
  /* 0004 */ int count;

  // INLINED
  bool operator<(const ChangeMaterialEntry& other) const {
    return this->itemId < other.itemId;
  }
};

struct ChangeMaterialProduct : ChangeMaterialEntry {
  // INLINED
  ChangeMaterialProduct() : rate(0) {}
  // INLINED
  ChangeMaterialProduct(int itemId, int count, int rate) : ChangeMaterialEntry(itemId, count), rate(rate) {}
  // INLINED
  ChangeMaterialProduct(const ChangeMaterialProduct& other) : ChangeMaterialEntry(other.itemId, other.count), rate(other.rate) {}
  ChangeMaterialProduct& operator=(const ChangeMaterialProduct& other) = default;

  /* 0008 */ int rate;
};

struct ChangeMaterialRecipe {
  // INLINED
  ChangeMaterialRecipe(std::vector<ChangeMaterialEntry> materials, std::vector<ChangeMaterialProduct> products, int type)
      : materials(materials), products(products), type(type) {
  }

  bool HasSameMaterials(const ChangeMaterialRecipe& other) const;

  /* 0000 */ std::vector<ChangeMaterialEntry> materials;
  /* 000C */ std::vector<ChangeMaterialProduct> products;
  /* 0018 */ int type;

  // OFFSET: 0x005DCAC0
  // FUNCTION: fn_48566
  ~ChangeMaterialRecipe() = default;
};

struct ChangeMaterialResult {
  // INLINED
  ChangeMaterialResult(bool success, std::string_view message) : success(success), message(message) {
  }

  /* 0000 */ bool success;
  /* 0004 */ std::string message;
};

struct MaterialKey {
  explicit __declspec(noinline) MaterialKey(const std::vector<ChangeMaterialEntry>& materials);
  // INLINED
  __forceinline MaterialKey(const MaterialKey& other) : itemIds(other.itemIds) {
  }

  bool operator<(const MaterialKey& other) const;

  /* 0000 */ std::vector<int> itemIds;
};

struct MaterialKeyLess {
  bool operator()(const MaterialKey& left, const MaterialKey& right) const;
};

class ChangeMaterialRecipeList {
public:
  // INLINED
  ChangeMaterialRecipeList() {
  }
  // INLINED
  ChangeMaterialRecipeList(const ChangeMaterialRecipeList& other) : m_recipes(other.m_recipes) {
  }

  ChangeMaterialResult Add(std::vector<ChangeMaterialEntry> materials, std::vector<ChangeMaterialProduct> products, int type);

  /* 0000 */ std::vector<ChangeMaterialRecipe> m_recipes;
};

template <>
// OFFSET: 0x005DC660
// FUNCTION: fn_49420
inline std::map<MaterialKey, ChangeMaterialRecipeList, MaterialKeyLess>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

class CChangeMaterialMgr {
public:
  CChangeMaterialMgr();
  // OFFSET: 0x005DC9B0
  // FUNCTION: fn_48565
  ~CChangeMaterialMgr() = default;

  static bool CreateInstance();
  static void DestroyInstance();
  static int LuaInsertRecipe(lua_State* L);

  bool Load();
  // INLINED
  std::map<MaterialKey, ChangeMaterialRecipeList, MaterialKeyLess> GetLibrary() const { return this->m_library; }
  std::pair<unsigned int, std::vector<ChangeMaterialEntry>> FindProducts(std::vector<ChangeMaterialEntry>& materials);
  ChangeMaterialResult InsertRecipe(std::vector<ChangeMaterialEntry> materials, const std::vector<ChangeMaterialProduct>& products, int type);

  /* 0000 */ std::map<MaterialKey, ChangeMaterialRecipeList, MaterialKeyLess> m_library;
  /* 0008 */ bool m_isValid;
};

std::string ChangeMaterialFormat(const char* format, ...);

extern CChangeMaterialMgr* g_changeMaterialMgr;

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(ChangeMaterialRecipe) == 0x1C);
static_assert(sizeof(ChangeMaterialResult) == 0x1C);
static_assert(sizeof(CChangeMaterialMgr) == 0xC);
#endif

#endif
