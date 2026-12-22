#ifndef RAGNAROK_SOURCE_CONTENTS_ITEMS_ENCHANTMGR_H
#define RAGNAROK_SOURCE_CONTENTS_ITEMS_ENCHANTMGR_H

#include "Script/LuaInstance.h"
#include "Utility/Singleton.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

struct EnchantPerfectInfo {
  /* 0000 */ uint64_t cost;
  /* 0008 */ std::map<int, int> materials;
};

struct EnchantRandomUpgradeInfo {
  /* 0000 */ EnchantPerfectInfo require;
  /* 0010 */ std::map<int, uint64_t> rates;
};

struct EnchantPerfectUpgradeInfo {
  /* 0000 */ std::map<int, EnchantPerfectInfo> enchants;
};

struct EnchantOptionInfo {
  // OFFSET: 0x00680010
  // FUNCTION: fn_05524
  EnchantOptionInfo() = default;
  EnchantOptionInfo(const EnchantOptionInfo&) = default;
  EnchantOptionInfo(EnchantOptionInfo&&) = default;
  EnchantOptionInfo& operator=(const EnchantOptionInfo&) = default;
  EnchantOptionInfo& operator=(EnchantOptionInfo&&) = default;

  /* 0000 */ EnchantPerfectInfo require;
  /* 0010 */ uint64_t successRate;
  /* 0018 */ std::map<uint32_t, uint64_t> gradeBonus;
  /* 0020 */ std::map<uint32_t, std::map<int, uint64_t>> enchants;
  /* 0028 */ std::map<int, EnchantPerfectInfo> perfectEnchants;
  /* 0030 */ std::map<int, EnchantRandomUpgradeInfo> randomUpgrades;
  /* 0038 */ std::map<int, EnchantPerfectUpgradeInfo> perfectUpgrades;
  /* 0040 */ bool isUpgrade = false;
};

struct EnchantResetInfo {
  /* 0000 */ bool enabled;
  /* 0008 */ uint64_t rate;
  /* 0010 */ EnchantPerfectInfo require;
};

struct EnchantInfo {
  // INLINED
  __forceinline EnchantInfo() = default;

  /* 0000 */ std::vector<int> targetItems;
  /* 000C */ uint32_t condition1;
  /* 0010 */ uint32_t condition2;
  /* 0014 */ bool approveRandomOption;
  /* 0018 */ std::vector<int> slots;
  /* 0028 */ EnchantResetInfo reset;
  /* 0048 */ std::string caution;
  /* 0060 */ std::map<uint32_t, EnchantOptionInfo> options;
};

struct EnchantRequest {
  /* 0000 */ int16_t packetType;
  /* 0008 */ uint64_t group;
  /* 0010 */ int16_t index;
  /* 0012 */ int16_t slot;
};

class CEnchantMgr : public Singleton<CEnchantMgr> {
public:
  /* 0004 */ std::map<uint64_t, EnchantInfo> m_enchants;
  /* 000C */ CLuaInstance m_lua;
  /* 0014 */ int32_t m_requestAlignmentPadding;
  /* 0018 */ EnchantRequest m_request;
  /* 0030 */ bool m_inputBlocked;
  /* 0031 */ uint8_t m_tailPadding[7];

  CEnchantMgr();
  virtual ~CEnchantMgr();

  __declspec(noinline) void AddPerfectEnchant(uint64_t group, uint32_t optionKey, const std::string& itemName, uint64_t cost, const std::map<std::string, int>& materials);
  void AddPerfectUpgradeEnchant(uint64_t group, uint32_t optionKey, const std::string& baseItemName, const std::string& itemName, uint64_t cost,
                                const std::map<std::string, int>& materials);
  void AddRandomUpgradeEnchant(uint64_t group, uint32_t optionKey, const std::string& baseItemName, const std::string& itemName, uint64_t rate);
  void AddTargetItem(uint64_t group, const std::string& itemName);
  void AddUpgradeEnchant(uint64_t group, uint32_t optionKey, const std::string& baseItemName, const std::string& itemName, uint64_t cost,
                         const std::map<std::string, int>& materials);
  void ApproveRandomOption(uint64_t group, bool approve);
  bool CallScript(const std::string& name);
  bool IsOverweight() const;
  bool CheckOverweight();
  EnchantInfo* GetEnchantInfo(uint64_t group);
  std::map<int, int> ConvertMaterials(std::map<std::string, int> materials);
  bool Init();
  void SetCaution(uint64_t group, const std::string& caution);
  void SetCondition(uint64_t group, uint32_t condition1, uint32_t condition2);
  void SetGradeBonus(uint64_t group, uint32_t optionKey, const std::map<uint32_t, uint64_t>& gradeBonus);
  void SetRandomUpgradeRequire(uint64_t group, uint32_t optionKey, const std::string& itemName, uint64_t cost,
                               const std::map<std::string, int>& materials);
  void SetRequire(uint64_t group, uint32_t optionKey, uint64_t cost, const std::map<std::string, int>& materials);
  void SetReset(uint64_t group, bool enabled, uint64_t rate, uint64_t cost, const std::map<std::string, int>& materials);
  void SetSlotOrder(uint64_t group, const std::vector<int>& slots);
  void SetSuccessRate(uint64_t group, uint32_t optionKey, uint64_t rate);
  void SetEnchant(uint64_t group, uint32_t optionKey, uint32_t slot, const std::map<std::string, uint64_t>& enchants);
  void SetRequest(int16_t packetType, uint64_t group, int16_t index, int16_t slot);
  void SendCloseEnchant();
  void OpenEnchant(uint64_t group);
  void HandleEnchantResult(int messageId, int itemId);
  void RequestPerfectEnchant(uint64_t group, int16_t index, int16_t slot, int32_t itemId);
  void RequestRandomEnchant(uint64_t group, int16_t index, int16_t slot);
  void RequestResetEnchant(uint64_t group, int16_t index);
  void RequestUpgradePerfectEnchant(uint64_t group, int16_t index, int16_t slot, int32_t itemId);
  void RequestUpgradeEnchant(uint64_t group, int16_t index, int16_t slot);
  void RequestUpgradeRandomEnchant(uint64_t group, int16_t index, int16_t slot);
};

template <>
CEnchantMgr* Singleton<CEnchantMgr>::GetInstance();

int L_AddPerfectEnchant(lua_State* L);
int L_AddPerfectUpgradeEnchant(lua_State* L);
int L_AddRandomUpgradeEnchant(lua_State* L);
int L_AddTargetItem(lua_State* L);
int L_AddUpgradeEnchant(lua_State* L);
int L_ApproveRandomOption(lua_State* L);
int L_GetSlotCount(lua_State* L);
int L_SetCaution(lua_State* L);
int L_SetCondition(lua_State* L);
int L_SetEnchant(lua_State* L);
int L_SetGradeBonus(lua_State* L);
int L_SetRandomUpgradeRequire(lua_State* L);
int L_SetRequire(lua_State* L);
int L_SetReset(lua_State* L);
int L_SetSlotOrder(lua_State* L);
int L_SetSuccessRate(lua_State* L);

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(EnchantRandomUpgradeInfo) == 0x18);
static_assert(sizeof(EnchantPerfectInfo) == 0x10);
static_assert(offsetof(EnchantPerfectInfo, materials) == 0x08);
static_assert(offsetof(EnchantRandomUpgradeInfo, rates) == 0x10);
static_assert(sizeof(EnchantPerfectUpgradeInfo) == 0x08);
static_assert(sizeof(EnchantOptionInfo) == 0x48);
static_assert(offsetof(EnchantOptionInfo, successRate) == 0x10);
static_assert(offsetof(EnchantOptionInfo, gradeBonus) == 0x18);
static_assert(offsetof(EnchantOptionInfo, enchants) == 0x20);
static_assert(offsetof(EnchantOptionInfo, perfectEnchants) == 0x28);
static_assert(offsetof(EnchantOptionInfo, randomUpgrades) == 0x30);
static_assert(offsetof(EnchantOptionInfo, perfectUpgrades) == 0x38);
static_assert(offsetof(EnchantOptionInfo, isUpgrade) == 0x40);
static_assert(sizeof(EnchantResetInfo) == 0x20);
static_assert(offsetof(EnchantResetInfo, rate) == 0x08);
static_assert(offsetof(EnchantResetInfo, require) == 0x10);
static_assert(sizeof(EnchantInfo) == 0x68);
static_assert(offsetof(EnchantInfo, condition1) == 0x0C);
static_assert(offsetof(EnchantInfo, condition2) == 0x10);
static_assert(offsetof(EnchantInfo, approveRandomOption) == 0x14);
static_assert(offsetof(EnchantInfo, slots) == 0x18);
static_assert(offsetof(EnchantInfo, reset) == 0x28);
static_assert(offsetof(EnchantInfo, caution) == 0x48);
static_assert(offsetof(EnchantInfo, options) == 0x60);
static_assert(sizeof(CEnchantMgr) == 0x38);
static_assert(offsetof(CEnchantMgr, m_enchants) == 0x04);
static_assert(offsetof(CEnchantMgr, m_lua) == 0x0C);
static_assert(offsetof(CEnchantMgr, m_requestAlignmentPadding) == 0x14);
static_assert(sizeof(EnchantRequest) == 0x18);
static_assert(offsetof(EnchantRequest, group) == 0x08);
static_assert(offsetof(EnchantRequest, index) == 0x10);
static_assert(offsetof(EnchantRequest, slot) == 0x12);
static_assert(offsetof(CEnchantMgr, m_request) == 0x18);
static_assert(offsetof(CEnchantMgr, m_inputBlocked) == 0x30);
#endif

#endif
