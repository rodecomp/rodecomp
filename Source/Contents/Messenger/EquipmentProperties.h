#ifndef RAGNAROK_SOURCE_CONTENTS_MESSENGER_EQUIPMENTPROPERTIES_H
#define RAGNAROK_SOURCE_CONTENTS_MESSENGER_EQUIPMENTPROPERTIES_H

#include <windows.h>
#include "Contents/Messenger/EquipmentPropertyStore.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"

#include <cstddef>
#include <map>
#include <set>
#include <list>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace EquipmentProperties {
  class CEquipmentProperties;
}

using EquipmentProperty = EquipmentProperties::CEquipmentProperties;

namespace EquipmentProperties {
  class CEquipmentProperties {
  public:
    explicit CEquipmentProperties(EquipmentPropertyDefinition* definition);
    CEquipmentProperties(const CEquipmentProperties& other);
    virtual ~CEquipmentProperties();
    virtual CEquipmentProperties* Accumulate(CEquipmentProperties* other);
    virtual CEquipmentProperties* Clone();
    virtual std::string Describe(bool detailed, bool negative);

    /* 0004 */ EquipmentPropertyDefinition* m_definition;
    /* 0008 */ std::set<unsigned int> m_keys;
  };

  class CEquipmentProperties1Dim : public CEquipmentProperties {
  public:
    explicit CEquipmentProperties1Dim(EquipmentPropertyDefinition* definition);
    // OFFSET: 0x0068B3A0
    // FUNCTION: fn_48499
    ~CEquipmentProperties1Dim() override {}
    CEquipmentProperties* Accumulate(CEquipmentProperties* other) override;
    CEquipmentProperties* Clone() override;
    std::string Describe(bool detailed, bool negative) override;
    void SetValue(const int& value, const unsigned int& key);

    /* 0010 */ int m_value;
  };

  class CEquipmentProperties2Dim : public CEquipmentProperties {
  public:
    explicit CEquipmentProperties2Dim(EquipmentPropertyDefinition* definition);
    CEquipmentProperties* Accumulate(CEquipmentProperties* other) override;
    ~CEquipmentProperties2Dim() override;
    CEquipmentProperties* Clone() override;
    std::string Describe(bool detailed, bool negative) override;
    void SetValue(const int& index, const int& value, const unsigned int& key);

    /* 0010 */ std::map<int, int> m_values;
  };
}

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(EquipmentProperties::CEquipmentProperties) == 0x10);
static_assert(sizeof(EquipmentProperties::CEquipmentProperties1Dim) == 0x14);
static_assert(sizeof(EquipmentProperties::CEquipmentProperties2Dim) == 0x18);
#endif

namespace EquipmentProperties {
  enum EquipmentGradeKind : int {
    EQUIP_GRADE_KIND_NONE = 0,
    EQUIP_GRADE_KIND_NORMAL_WEAPON = 1,
    EQUIP_GRADE_KIND_NORMAL_ARMOR = 2,
    EQUIP_GRADE_KIND_SHADOW_WEAPON = 3,
    EQUIP_GRADE_KIND_SHADOW_ARMOR = 4,
  };

  enum EquipmentRefiningBonusKind : int {
    EQUIP_REFINING_BONUS_NONE = 0,
    EQUIP_REFINING_BONUS_WEAPON_ATK = 1,
    EQUIP_REFINING_BONUS_WEAPON_ADV_ATK = 2,
    EQUIP_REFINING_BONUS_ARMOR_DEF = 3,
    EQUIP_REFINING_BONUS_ARMOR_RES = 4,
  };

  enum EquipmentInfoKind : int {
    EQUIP_INFO_UNCLASSIFIED = 0,
    EQUIP_INFO_ARMOR = 1,
    EQUIP_INFO_MELEE_WEAPON = 2,
    EQUIP_INFO_RANGED_WEAPON = 3,
    EQUIP_INFO_AMMO = 4,
    EQUIP_INFO_SPECIAL = 5,
  };

  struct CEquipmentInfo {
    // INLINED
    CEquipmentInfo() : kind(EQUIP_INFO_UNCLASSIFIED) {
    }
    CEquipmentInfo(const CEquipmentInfo&) = default;
    // OFFSET: 0x006A1FB0
    // FUNCTION: fn_06014
    CEquipmentInfo(CEquipmentInfo&&) = default;
    CEquipmentInfo& operator=(const CEquipmentInfo&) = default;
    CEquipmentInfo& operator=(CEquipmentInfo&&) = default;

    /* 0000 */ int kind;
    /* 0004 */ std::unordered_map<int, int, CEquipmentValueHash> values;
    /* 0024 */ std::unordered_map<int, EquipmentValueC> statProperties;

    // OFFSET: 0x006A5A50
    // FUNCTION: fn_48498
    ~CEquipmentInfo() = default;
  };

  class CEquipment {
  public:
    /* 0004 */ int m_id;
    /* 0008 */ CEquipmentInfo* m_info;
    /* 000C */ EquipmentPropertyStore m_properties;
    /* 0034 */ bool m_pretend;

    // INLINED
    CEquipment() : m_info(nullptr), m_pretend(false) {
    }
    // OFFSET: 0x00689F30
    // FUNCTION: fn_47494
    explicit CEquipment(const int& id) : m_id(id), m_info(nullptr), m_pretend(false) {
    }
    virtual ~CEquipment();
    virtual void Load(bool force) = 0;
    virtual void Clear();
    virtual int GetType() = 0;
    virtual int GetValue(const int& key);

    int& GetId();
    EquipmentPropertyStore& GetProperties();
    bool IsPretend();
    void AddPretend(bool pretend);
    void SetInfo(CEquipmentInfo* info);
    void CallOnStartEquip(lua_State* state);
    void NotifyProperties(const COLORREF& color, bool negative, std::string_view suffix);
    void AddProperty(const std::string& name, const char* op, const int& index, const int& value, const int& key);
  };
}

namespace EquipmentProperties {
  class CEquipmentAttachable : public CEquipment {
  public:
    /* 0038 */ int m_slotIndex;
    /* 003C */ CEquipment* m_owner;

    CEquipmentAttachable(const int& id, const int& index, CEquipment* owner);
    // OFFSET: 0x0068A030
    // FUNCTION: fn_05599
    CEquipmentAttachable(const CEquipmentAttachable&) = default;
    CEquipmentAttachable& operator=(const CEquipmentAttachable&) = default;
    ~CEquipmentAttachable() override;

    void Load(bool force) override;
    int GetType() override;

    CEquipment* GetOwner();
  };

  class CEquipmentWearable : public CEquipment {
  public:
    /* 0038 */ bool m_active;
    /* 003C */ int m_type;
    /* 0040 */ int inventoryIndex;
    /* 0044 */ std::vector<CEquipmentAttachable> m_attachables;
    /* 0050 */ std::list<CEquipmentProperties*> m_children;

    explicit CEquipmentWearable(const ITEM_INFO* item);
    // OFFSET: 0x0068B520
    // FUNCTION: fn_52925
    ~CEquipmentWearable() override {
      for (CEquipmentProperties* property : this->m_children) {
        delete property;
      }
      this->m_children.clear();
    }
    void Load(bool force) override;
    void Clear() override;
    int GetType() override;

    std::vector<CEquipmentAttachable>& GetAttachables();
    __declspec(noinline) bool IsActive();
    __declspec(noinline) bool UpdateActive();
    bool SetActive(bool active);
  };

  class CEquipmentExpansion : public CEquipment {
  public:
    /* 0038 */ int m_kind;

    CEquipmentExpansion(const int& id, const int& kind);
    ~CEquipmentExpansion() override;
    void Load(bool force) override;
    void Clear() override;
    int GetType() override;

    std::string_view GetSuffix();
  };

  class CEquipmentCombiitem : public CEquipment {
  public:
    explicit CEquipmentCombiitem(const int& id);
    ~CEquipmentCombiitem() override;
    void Load(bool force) override;
    void Clear() override;
    int GetType() override;
  };
}

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(EquipmentProperties::CEquipmentInfo) == 0x44);
static_assert(offsetof(EquipmentProperties::CEquipment, m_properties) == 0xC);
static_assert(offsetof(EquipmentProperties::CEquipment, m_pretend) == 0x34);
static_assert(sizeof(EquipmentProperties::CEquipment) == 0x38);
static_assert(sizeof(EquipmentProperties::CEquipmentAttachable) == 0x40);
static_assert(offsetof(EquipmentProperties::CEquipmentWearable, m_attachables) == 0x44);
static_assert(sizeof(EquipmentProperties::CEquipmentWearable) == 0x58);
static_assert(sizeof(EquipmentProperties::CEquipmentExpansion) == 0x3C);
#endif

// INLINED
inline unsigned int HashName(const char* text) {
  unsigned int hash = 5381;
  int character;
  while ((character = *text++) != 0) {
    hash = ((hash << 5) + hash) + character;
  }
  return hash;
}

extern EquipmentProperties::CEquipmentPropertiesMgr* g_equipmentPropertiesMgr;

// OFFSET: 0x0068D9F0
// FUNCTION: fn_05654
inline EquipmentProperties::CEquipmentPropertiesMgr* EquipmentProperties::CEquipmentPropertiesMgr::GetInstance() {
  if (g_equipmentPropertiesMgr == nullptr) {
    g_equipmentPropertiesMgr = new (std::nothrow) CEquipmentPropertiesMgr;
  }
  return g_equipmentPropertiesMgr;
}

#endif
