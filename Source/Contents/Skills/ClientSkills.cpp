#include "Contents/Skills/ClientSkills.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/Resources/EquipmentResourceMgr.h"
#include "Contents/Items/ItemId.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Application/ErrorDialog.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/ClientState.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Map/MapPropertyMgr.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/World/World.h"
#include "File/File.h"
#include "Network/TextEncoding.h"
#include "Resource/ResourceMgr.h"
#include "Script/LuaScript.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Utility/Text/Tokenizer.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Messenger/EquipmentProperties.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "UI/Skill/UINewSkillListWnd.h"
#include "UI/Skill/UISkillListWnd.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>

// GLOBAL: gl_24650
char g_decodedPlayerName[64];

// OFFSET: 0x00E198F0
// FUNCTION: fn_23844
void CSession::InitMapTypeInfoTable() {
  CFile file;
  if (!file.Open("MapInfoTable.scp", 0, true, false)) {
    if (g_serviceType == ServiceKorea) {
      ShowErrorDialog("Load MapInfoTable Failed!", 0);
    } else {
      g_mapPropertyMgr->Clear();
    }
  } else {
    const int size = file.GetSize();
    char* buffer = new char[size];
    file.Read(buffer, size);

    int mapId = 0;
    int propertyId = 0;
    int index = 0;

    do {
      char character = buffer[index++];

      while (index < size) {
        if (character == '/') {
          if (buffer[index] == '/') {
            do {
              character = buffer[index++];
            } while (character != '\n');
          } else if (buffer[index] == '*') {
            do {
              do {
                character = buffer[index++];
              } while (character != '*');
            } while (buffer[index] != '/');
          }
        } else if (character != ' ' && character != '\t') {
          if (character == '\r') {
            ++index;
          } else {
            char valueText[16] = {};
            int textIndex = 0;
            while (character != ' ' && character != '\t') {
              valueText[textIndex++] = character;
              character = buffer[index++];
              if (character != '\r') {
                continue;
              }
              ++index;
              break;
            }

            CMapPropertyMgr* mapPropertyMgr = g_mapPropertyMgr;
            mapPropertyMgr->SetValue(mapId, propertyId, std::atoi(valueText));
            ++propertyId;
            if (propertyId >= 27) {
              ++mapId;
              propertyId = 0;
              break;
            }
          }
        }

        character = buffer[index++];
      }
    } while (mapId < 40 && index < size);

    delete[] buffer;
    file.Close();
  }
}

// OFFSET: 0x00E1DF20
// FUNCTION: fn_23886
int CSession::HasSkillEffect(std::uint32_t id) const {
  for (const ActiveSkillEffect& effect : g_activeSkillEffects) {
    if (effect.id == id) {
      return 1;
    }
  }

  return 0;
}

// OFFSET: 0x00E096F0
// FUNCTION: fn_23782
CSkillInfo CSession::LookupHomunSkill(std::uint32_t id) const {
  if (this->m_homunSkills.size() == 0) {
    return CSkillInfo(-1);
  }

  for (auto it = this->m_homunSkills.begin(); it != this->m_homunSkills.end(); ++it) {
    if (it->id == id) {
      return *it;
    }
  }

  return CSkillInfo(-1);
}

// OFFSET: 0x00E09A10
// FUNCTION: fn_23787
CSkillInfo CSession::LookupMercSkill(std::uint32_t id) const {
  if (this->m_mercSkills.size() == 0) {
    return CSkillInfo(-1);
  }

  for (auto it = this->m_mercSkills.begin(); it != this->m_mercSkills.end(); ++it) {
    if (it->id == id) {
      return *it;
    }
  }

  return CSkillInfo(-1);
}

// OFFSET: 0x00E095B0
// FUNCTION: fn_23780
CSkillInfo CSession::LookupAdditionalSkill(std::uint32_t id) const {
  if (this->m_additionalSkills.size() == 0) {
    return CSkillInfo(-1);
  }

  for (auto it = this->m_additionalSkills.begin(); it != this->m_additionalSkills.end(); ++it) {
    if (it->id == id) {
      return *it;
    }
  }

  return CSkillInfo(-1);
}

// OFFSET: 0x00E087E0
// FUNCTION: fn_52079
CRes* CSession::LoadAccessoryAction(int sex, std::string accessoryName) {
  EquipmentResourceMgr* const mgr = g_equipmentResourceMgr;
  const std::string name = mgr->GetNamedAccessoryResourceName(0, sex, accessoryName);
  return ResourceMgr::Instance().Load(name.c_str());
}

// OFFSET: 0x00E16620
// FUNCTION: fn_52081
CRes* CSession::LoadAccessorySprite(int sex, std::string accessoryName) {
  EquipmentResourceMgr* const mgr = g_equipmentResourceMgr;
  const std::string name = mgr->GetNamedAccessoryResourceName(1, sex, accessoryName);
  return ResourceMgr::Instance().Load(name.c_str());
}

// OFFSET: 0x00E088A0
// FUNCTION: fn_23767
CSkillInfo CSession::LookupSkill(std::uint32_t id) {
  CSkillInfo skill(0);
  if (id - 8000u <= 60) {
    skill = g_session.LookupHomunSkill(id);
  } else if (id - 8200u <= 41 || id - 8400u <= 57) {
    skill = g_session.LookupMercSkill(id);
  } else if (id - 10000u <= 19) {
    skill = g_session.LookupAdditionalSkill(id);
  } else {
    skill = g_session.m_skillBundle.Lookup(id);
  }

  return skill;
}

// OFFSET: 0x00E25240
// FUNCTION: fn_23904
void CSession::NotifySkillWindows() {
  if (g_windowMgr.skillListWnd) {
    g_windowMgr.skillListWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }

  if (g_windowMgr.shortCutWnd) {
    g_windowMgr.shortCutWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }

  if (UIWindow* window = g_windowMgr.LookupWindow(WID_QUIKSLOTWND)) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00E08530
// FUNCTION: fn_23762
void CSession::RemoveSkill(std::uint32_t id) {
  if (CSkillInfo* skill = this->m_skillBundle.FindGrouped(id)) {
    const std::pair<bool, int> previous = this->m_skillBundle.PreviousLevel(static_cast<int>(id));
    if (previous.first == true) {
      skill->level = previous.second;
    }

    this->NotifySkillWindows();
    return;
  }

  this->m_skillBundle.Remove(id);
  if (this->m_skillBundle.RemoveExtra(id) == true) {
    this->NotifySkillWindows();
  }
}

// OFFSET: 0x00E07880
// FUNCTION: fn_51069
void CSession::UpdateExtraSkill(CSkillInfo& value, unsigned char notify) {
  if (CSkillInfo* extra = this->m_skillBundle.FindExtra(value.id)) {
    extra->level = value.level;
    std::memcpy(&extra->spCost, &value.spCost, sizeof(extra->spCost));
    std::memcpy(&extra->range, &value.range, sizeof(extra->range));
    std::memcpy(&extra->upgradable, &value.upgradable, sizeof(extra->upgradable));
    std::memcpy(&extra->type, &value.type, sizeof(extra->type));
    extra->apCost = value.apCost;
    if (notify == 1) {
      this->NotifySkillWindows();
    }
  } else if (value.available) {
    value.treePosition = -1;
    value.canPlanLevel = 0;
    this->m_skillBundle.AddExtra(value);
  }

  if (CSkillInfo::UsesLevel(static_cast<int>(value.id)) && value.level != 0) {
    const int saved = this->UseLevel(static_cast<int>(value.id));
    if (saved <= 0 || saved > value.level) {
      this->m_skillBundle.SetSkillValue(static_cast<int>(value.id), value.level);
    }
  }
}

// OFFSET: 0x00E07700
// FUNCTION: fn_51070
void CSession::UpdateGroupedSkill(CSkillInfo value, unsigned char notify) {
  if (CSkillInfo* grouped = this->m_skillBundle.FindGrouped(value.id)) {
    grouped->level = value.level;
    std::memcpy(&grouped->spCost, &value.spCost, sizeof(grouped->spCost));
    std::memcpy(&grouped->range, &value.range, sizeof(grouped->range));
    std::memcpy(&grouped->upgradable, &value.upgradable, sizeof(grouped->upgradable));
    std::memcpy(&grouped->type, &value.type, sizeof(grouped->type));
    grouped->learnedLevel = value.learnedLevel;
    grouped->apCost = value.apCost;
    if (CSkillInfo::UsesLevel(static_cast<int>(value.id)) && value.level != 0) {
      const int saved = this->UseLevel(static_cast<int>(value.id));
      if (saved <= 0 || saved > value.level) {
        this->m_skillBundle.SetSkillValue(static_cast<int>(value.id), value.level);
      }
    }
    if (notify) {
      this->NotifySkillWindows();
    }
  } else if (value.available) {
    if (CSkillInfo* extra = this->m_skillBundle.FindExtra(value.id)) {
      extra->level = value.level;
      std::memcpy(&extra->spCost, &value.spCost, sizeof(extra->spCost));
      std::memcpy(&extra->range, &value.range, sizeof(extra->range));
      std::memcpy(&extra->upgradable, &value.upgradable, sizeof(extra->upgradable));
      std::memcpy(&extra->type, &value.type, sizeof(extra->type));
      extra->apCost = value.apCost;
      if (notify == 1) {
        this->NotifySkillWindows();
      }
    } else if (value.available) {
      value.treePosition = -1;
      value.canPlanLevel = 0;
      this->m_skillBundle.AddExtra(value);
    }

    if (CSkillInfo::UsesLevel(static_cast<int>(value.id)) && value.level != 0) {
      const int saved = this->UseLevel(static_cast<int>(value.id));
      if (saved <= 0 || saved > value.level) {
        this->m_skillBundle.SetSkillValue(static_cast<int>(value.id), value.level);
      }
    }
  }
}

// OFFSET: 0x00E090E0
// FUNCTION: fn_51071
float CSession::GetDefaultOptionValue(const char* name, float fallback) const {
  double value = -1.0;
  this->m_hotkeyScript->Call("l_GetDefaultOptionValue", "s>l", name, &value);
  if (value == -1.0) {
    return fallback;
  }

  return static_cast<float>(value);
}

// OFFSET: 0x00E092D0
// FUNCTION: fn_51072
std::string CSession::GetDefaultOptionValue(const char* name, const char* fallback) const {
  const char* value = nullptr;
  this->m_hotkeyScript->Call("l_GetDefaultOptionValue", "s>s", name, &value);
  if (!value) {
    return fallback;
  }

  if (std::strcmp(value, "-1") == 0) {
    return fallback;
  }

  return value;
}

// OFFSET: 0x00E08640
// FUNCTION: fn_51073
bool CSession::IsSameShortcut(NormalItemSlot slot, unsigned char enabled, int itemId, int value, int) const {
  if (itemId == slot.itemId && value == slot.value && enabled == slot.enabled) {
    return true;
  }

  if (!CSkillInfo::UsesLevel(slot.itemId) && itemId == slot.itemId && enabled == slot.enabled) {
    return true;
  }

  return false;
}

// OFFSET: 0x00E07520
// FUNCTION: fn_23745
bool CSession::UpdateSkill(const CSkillInfo& value, unsigned char notify) {
  return this->UpdateSkill(value, notify, 1);
}

// OFFSET: 0x00E07540
// FUNCTION: fn_23746
__declspec(noinline) bool CSession::UpdateSkill(const CSkillInfo& value, unsigned char notify, unsigned char updateType) {
  {
    CSkillInfo snapshot(value);
    const auto update = [](CSkillInfo& target, const CSkillInfo& source, bool copyType, bool copyLearnedLevel) {
      target.level = source.level;
      std::memcpy(&target.spCost, &source.spCost, sizeof(target.spCost));
      std::memcpy(&target.range, &source.range, sizeof(target.range));
      std::memcpy(&target.upgradable, &source.upgradable, sizeof(target.upgradable));

      if (copyType) {
        std::memcpy(&target.type, &source.type, sizeof(target.type));
      }

      if (copyLearnedLevel) {
        target.learnedLevel = source.learnedLevel;
      }

      target.apCost = source.apCost;
    };

    bool known = true;
    if (CSkillInfo* grouped = this->m_skillBundle.FindGrouped(snapshot.id)) {
      update(*grouped, snapshot, true, true);
    } else if (!snapshot.available) {
      known = false;
    } else if (CSkillInfo* extra = this->m_skillBundle.FindExtra(snapshot.id)) {
      update(*extra, snapshot, true, false);
    } else if (snapshot.available) {
      snapshot.treePosition = -1;
      snapshot.canPlanLevel = 0;
      this->m_skillBundle.AddExtra(snapshot);
    }

    if (known) {
      if (CSkillInfo::UsesLevel(static_cast<int>(snapshot.id)) && snapshot.level != 0) {
        const int saved = this->UseLevel(static_cast<int>(snapshot.id));
        if (saved <= 0 || saved > snapshot.level) {
          this->m_skillBundle.SetSkillValue(static_cast<int>(snapshot.id), snapshot.level);
        }
      }
    }
  }

  if (CSkillInfo* existing = this->m_skillBundle.Find(value.id)) {
    existing->level = value.level;
    std::memcpy(&existing->spCost, &value.spCost, sizeof(existing->spCost));
    std::memcpy(&existing->range, &value.range, sizeof(existing->range));
    std::memcpy(&existing->upgradable, &value.upgradable, sizeof(existing->upgradable));

    existing->type = updateType == 1 ? value.type : existing->type;
    existing->learnedLevel = value.learnedLevel;
    existing->apCost = value.apCost;
    if (notify == 1) {
      this->NotifySkillWindows();
    }

    return false;
  }

  this->m_skillBundle.Add(value);
  if (notify != 0) {
    this->NotifySkillWindows();
  }

  return true;
}

// OFFSET: 0x00E07290
// FUNCTION: fn_23740
bool CSession::UpdateAdditionalSkill(const CSkillInfo& value, int) {
  for (CSkillInfo& skill : this->m_additionalSkills) {
    if (value.id == skill.id) {
      skill.level = value.level;
      std::memcpy(&skill.spCost, &value.spCost, sizeof(skill.spCost));
      std::memcpy(&skill.range, &value.range, sizeof(skill.range));
      std::memcpy(&skill.upgradable, &value.upgradable, sizeof(skill.upgradable));
      skill.apCost = value.apCost;

      return false;
    }
  }

  this->m_additionalSkills.push_back(value);
  return true;
}

// OFFSET: 0x00E072F0
// FUNCTION: fn_23741
bool CSession::UpdateHomunSkill(const CSkillInfo& value, unsigned char notify) {
  for (CSkillInfo& skill : this->m_homunSkills) {
    if (value.id == skill.id) {
      skill.level = value.level;
      skill.spCost = value.spCost;
      skill.range = value.range;
      skill.upgradable = value.upgradable;
      skill.type = value.type;
      skill.apCost = value.apCost;
      if (notify) {
        this->NotifyHomunSkillWindows();
      }

      return false;
    }
  }

  this->m_homunSkills.push_back(value);
  if (notify) {
    this->NotifyHomunSkillWindows();
  }

  return true;
}

// OFFSET: 0x00E07380
// FUNCTION: fn_23742
bool CSession::UpdateMercSkill(const CSkillInfo& value, unsigned char notify) {
  for (CSkillInfo& skill : this->m_mercSkills) {
    if (value.id == skill.id) {
      skill.level = value.level;
      skill.spCost = value.spCost;
      skill.range = value.range;
      skill.upgradable = value.upgradable;
      skill.type = value.type;
      skill.apCost = value.apCost;
      if (notify) {
        this->NotifyMercSkillWindows();
      }

      return false;
    }
  }

  this->m_mercSkills.push_back(value);
  if (notify) {
    this->NotifyMercSkillWindows();
  }

  return true;
}

// OFFSET: 0x00E07410
// FUNCTION: fn_23743
void CSession::AddAchievementId(int id) {
  if (std::find(this->achievementIds.begin(), this->achievementIds.end(), id) == this->achievementIds.end()) {
    this->achievementIds.push_back(id);
  }
}

// OFFSET: 0x00E07470
// FUNCTION: fn_23744
bool CSession::EquipAlternateCostumeItem(const ITEM_INFO& item) {
  const EquipSlots slots = g_session.GetEquipSlots(item.wearLocation);
  const int order[3] = {std::get<0>(slots), std::get<1>(slots), std::get<2>(slots)};

  for (int index = 0; index < 3; ++index) {
    const int slot = order[index];
    if (slot != -1) {
      this->alternateCostumeItems[slot] = item;
      this->alternateCostumeItems[slot].quantity = 1;
      this->alternateCostumeItems[slot].expireTime = item.expireTime;
      this->alternateCostumeItems[slot].bindOnEquip = item.bindOnEquip;
      this->alternateCostumeItems[slot].sprite = item.sprite;
    }
  }

  return true;
}

// OFFSET: 0x00E07930
// FUNCTION: fn_23747
void CSession::AddStackedItem(ITEM_INFO item) {
  bool stacked = false;
  for (int index = 0; index < 5; ++index) {
    if (this->selectionItems[index].quantity != 0 && this->selectionItems[index].itemIndex == item.itemIndex) {
      this->selectionItems[index].quantity += item.quantity;
      stacked = true;
      break;
    }
  }

  if (!stacked) {
    for (int index = 0; index < 5; ++index) {
      if (this->selectionItems[index].quantity == 0) {
        this->selectionItems[index] = item;
        break;
      }
    }
  }

  if (UIWindow* window = static_cast<UIWindow*>(g_windowMgr.rodexComposeWnd)) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00E07A10
// FUNCTION: fn_23748
void CSession::AddItemToFreeSlot(ITEM_INFO item) {
  for (int index = 0; index < 5; ++index) {
    if (this->selectionItems[index].quantity == 0) {
      this->selectionItems[index] = item;
      break;
    }
  }
}

// OFFSET: 0x00E081E0
// FUNCTION: fn_23752
bool CSession::IsListedId(int job, int sex) const {
  if (sex == SEX_FEMALE) {
    if (job == JT_BARD || job == JT_BARD_H || job == JT_BARD_B || job == JT_MINSTREL || job == JT_MINSTREL_H || job == JT_MINSTREL_B || job == JT_TROUBADOUR) {
      return true;
    }
  } else if (
    job == JT_DANCER || job == JT_DANCER_H || job == JT_DANCER_B || job == JT_WANDERER || job == JT_WANDERER_H || job == JT_WANDERER_B || job == JT_TROUVERE
  ) {
    return true;
  }

  return false;
}

// OFFSET: 0x00E08290
// FUNCTION: fn_23754
void CSession::ClearItemQuantities() {
  for (int index = 0; index < 5; ++index) {
    this->selectionItems[index].quantity = 0;
  }

  this->rodexAttachedWeight = 0;
}

// OFFSET: 0x00E082D0
// FUNCTION: fn_23755
void CSession::ResetAlternateCostumeItems() {
  for (int index = 0; index < 10; ++index) {
    this->alternateCostumeItems[index].Reset();
  }
}

// OFFSET: 0x00E08300
// FUNCTION: fn_23756
void CSession::ClearQuickSlots() {
  this->quickSlot.enabled = 0;
  this->quickSlot.itemId = ITEMID_NONE;
  this->quickSlot.value = 0;
  this->alternateQuickSlot.enabled = 0;
  this->alternateQuickSlot.itemId = ITEMID_NONE;
  this->alternateQuickSlot.value = 0;
}

// OFFSET: 0x00E08330
// FUNCTION: fn_23757
void CSession::ClearShortcutSlots() {
  for (int index = 0; index < 36; ++index) {
    this->m_shortcutSlots[index].enabled = 0;
    this->m_shortcutSlots[index].itemId = ITEMID_NONE;
    this->m_shortcutSlots[index].value = 0;
  }
}

// OFFSET: 0x00E08360
// FUNCTION: fn_23758
void CSession::ClearSecondaryShortcutSlots() {
  std::memset(this->m_secondaryShortcutSlots, 0, sizeof(this->m_secondaryShortcutSlots));
}

// OFFSET: 0x00E08380
// FUNCTION: fn_23759
void CSession::ClearHotkeySkillLevels() {
  for (int index = 0; index < 36; ++index) {
    this->hotkeySkillLevels[index] = 0;
  }
}

// OFFSET: 0x00E083D0
// FUNCTION: fn_23760
void CSession::EraseSummonHp(std::int64_t key) {
  auto first = this->summonHp.find(key);
  if (this->summonHp.end() != first) {
    this->summonHp.erase(first);
  }

  auto second = this->summonMaxHp.find(key);
  if (this->summonMaxHp.end() != second) {
    this->summonMaxHp.erase(second);
  }
}

// OFFSET: 0x00E08D50
// FUNCTION: fn_23772
int CSession::CountProhibitionLog(std::uint32_t aid) {
  int matches = 0;
  const int count = static_cast<int>(this->m_prohibitionLog.size());
  const CRenderObject* actor = g_modeMgr.GetGameMode()->scene->GetGameActorByAID(aid);
  if (!actor) {
    return -1;
  }

  const std::uint32_t accountId = actor->render.accountId;
  this->m_prohibitionTarget = accountId;
  for (int index = 0; index < count; ++index) {
    const ProhibitionLogEntry& entry = this->m_prohibitionLog[index];
    if (std::strcmp(entry.serverName, this->m_serverName.c_str()) == 0 && entry.accountId == accountId) {
      ++matches;
    }
  }

  return matches;
}

// OFFSET: 0x00E085A0
// FUNCTION: fn_23763
void CSession::DeleteProhibitionLog(std::uint32_t aid, std::uint32_t minutes) {
  const char* message;
  auto found = this->m_prohibitionLog.end();
  for (auto entry = this->m_prohibitionLog.begin(); entry != this->m_prohibitionLog.end(); ++entry) {
    if (entry->aid == aid) {
      found = entry;
    }
  }

  if (found == this->m_prohibitionLog.end()) {
    message = "채팅 로그 삭제 실패 : 채팅 금지를 준 기록이 없습니다.";
  } else if (found->minutes > minutes) {
    message = "채팅 로그 삭제 안함 : 마이너스 된 시간이 기존의 채팅 금지 시간보다 짧습니다.";
  } else {
    this->m_prohibitionLog.erase(found);
    message = "채팅 로그 삭제 성공";
  }

  g_windowMgr.Confirm(message, 0, true, false, 0, "메시지", 280, 120, 0);
}

// OFFSET: 0x00E08690
// FUNCTION: fn_23764
std::int64_t CSession::FindSummonHp(std::int64_t key) const {
  auto found = this->summonHp.find(key);
  if (this->summonHp.end() != found) {
    return found->second;
  }

  return -1;
}

// OFFSET: 0x00E086F0
// FUNCTION: fn_23765
std::int64_t CSession::FindSummonMaxHp(std::int64_t key) const {
  auto found = this->summonMaxHp.find(key);
  if (this->summonMaxHp.end() != found) {
    return found->second;
  }

  return -1;
}

// INLINED
static __forceinline void SplitDate(const __time32_t& time, std::int16_t& year, std::int16_t& month, std::int16_t& day) {
  const std::tm local = *_localtime32(&time);
  year = static_cast<std::int16_t>(local.tm_year + 1900);
  month = static_cast<std::int16_t>(local.tm_mon + 1);
  day = static_cast<std::int16_t>(local.tm_mday);
}

// OFFSET: 0x00E06FD0
// FUNCTION: fn_23738
void CSession::UpdateAchievementRecord(const AchievementRecordPacket& packet) {
  auto found = this->achievements.find(packet.id);
  if (found != this->achievements.end()) {
    found->second.completed = packet.completed;
    std::memcpy(found->second.objectives, packet.objectives, sizeof(found->second.objectives));
    found->second.completedAt = packet.completedAt;
    found->second.rewarded = packet.rewarded;
    found->second.SplitDate(packet.completedAt, found->second.year, found->second.month, found->second.day);
    return;
  }

  SessionRecord6144 record(packet);
  __time32_t time = record.completedAt > 0 ? record.completedAt : 0;
  ::SplitDate(time, record.year, record.month, record.day);
  this->achievements.insert(std::make_pair(packet.id, record));
}

// OFFSET: 0x00E08A00
// FUNCTION: fn_23769
int CSession::GetBeginEffectId(int skillId) const {
  int effectId = -1;
  bool hasEffect = false;
  if (g_session.m_hotkeyScript->Call("HaveSkillEffectInfo", "d>b", skillId, &hasEffect) && hasEffect) {
    g_session.m_hotkeyScript->Call("GetBeginEffectID", "d>d", skillId, &effectId);
  }

  return effectId;
}

// OFFSET: 0x00E08C70
// FUNCTION: fn_23771
const char* CSession::DecodePlayerName() const {
  std::memcpy(g_decodedPlayerName, this->m_playerNameKey, sizeof(g_decodedPlayerName));
  for (unsigned int index = 0; index < sizeof(g_decodedPlayerName); ++index) {
    g_decodedPlayerName[index] ^= g_playerNameKey[index];
  }

  return g_decodedPlayerName;
}

// OFFSET: 0x00E08E20
// FUNCTION: fn_51311
int CSession::CountProhibitionLog(const char* name) const {
  int matches = 0;
  const int count = static_cast<int>(this->m_prohibitionLog.size());
  for (int index = 0; index < count; ++index) {
    const ProhibitionLogEntry& entry = this->m_prohibitionLog[index];
    if (std::strcmp(entry.serverName, this->m_serverName.c_str()) == 0 && std::strcmp(entry.name, name) == 0) {
      ++matches;
    }
  }

  return matches;
}

// OFFSET: 0x00E08EE0
// FUNCTION: fn_23773
ITEM_INFO CSession::GetCostumeItemAt(int index) const {
  if (index == 15) {
    return ITEM_INFO(0);
  }

  if (index >= 0 && index < 10) {
    return this->costumeItems[index];
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00E08F70
// FUNCTION: fn_23774
int CSession::CountSelectionItems() const {
  int count = 0;
  for (int index = 0; index < 5; ++index) {
    if (this->selectionItems[index].quantity != 0) {
      ++count;
    }
  }

  return count;
}

// OFFSET: 0x00E09080
// FUNCTION: fn_23775
__declspec(noinline) void SessionRecord6144::SplitDate(__time32_t time, std::int16_t& year, std::int16_t& month, std::int16_t& day) const {
  __time32_t clamped = time > 0 ? time : 0;
  ::SplitDate(clamped, year, month, day);
}

// OFFSET: 0x00E091F0
// FUNCTION: fn_23776
int CSession::GetDefaultOptionValue(const char* name, int fallback) const {
  int value = -1;
  this->m_hotkeyScript->Call("l_GetDefaultOptionValue", "s>d", name, &value);
  return value == -1 ? fallback : value;
}

// OFFSET: 0x00E09470
// FUNCTION: fn_52442
int CSession::LevelTier(int level) const {
  if (level > 40) {
    return 4;
  }
  if (level > 20) {
    return 3;
  }
  if (level > 10) {
    return 2;
  }
  return level == 10 ? 2 : 1;
}

// OFFSET: 0x00E094B0
// FUNCTION: fn_23777
int CSession::FindActorSkillAnimationValue(int key) const {
  for (const std::pair<int, int>& entry : this->keyValues) {
    if (key == entry.first) {
      return entry.second;
    }
  }

  return 0;
}

// OFFSET: 0x00E09510
// FUNCTION: fn_23779
CSkillInfo CSession::AdditionalSkillAt(int index) const {
  if (this->m_additionalSkills.size() == 0) {
    return CSkillInfo(-1);
  }

  int position = 0;
  for (auto it = this->m_additionalSkills.begin(); it != this->m_additionalSkills.end(); ++it) {
    if (position == index) {
      return *it;
    }

    ++position;
  }

  return CSkillInfo(-1);
}

// OFFSET: 0x00E09650
// FUNCTION: fn_23781
CSkillInfo CSession::HomunSkillAt(int index) const {
  if (this->m_homunSkills.size() == 0) {
    return CSkillInfo(-1);
  }

  int position = 0;
  for (auto it = this->m_homunSkills.begin(); it != this->m_homunSkills.end(); ++it) {
    if (position == index) {
      return *it;
    }

    ++position;
  }

  return CSkillInfo(-1);
}

// INLINED
static inline bool IsSkillInRange(std::uint32_t id, std::uint32_t first, std::uint32_t last) {
  return id >= first && id < last;
}

// OFFSET: 0x00E12A70
// FUNCTION: fn_52233
CSkillInfo* CSession::FindOwnedSkill(std::uint32_t id) {
  if (IsSkillInRange(id, HOMUN_BEGIN, HOMUN_LAST)) {
    return g_session.FindHomunSkill(id);
  }

  if (IsSkillInRange(id, MERCENARY_BEGIN, MERCENARY_LAST) || IsSkillInRange(id, ELEMENTAL_BEGIN, EM_EL_DEADLY_POISON + 1)) {
    return g_session.FindMercSkill(id);
  }

  if (IsSkillInRange(id, GD_APPROVAL, GD_LAST)) {
    return g_session.FindAdditionalSkill(id);
  }

  return g_session.m_skillBundle.FindInSkills(id);
}

// OFFSET: 0x00E251C0
// FUNCTION: fn_23902
__declspec(noinline) void CSession::NotifyHomunSkillWindows() {
  if (g_windowMgr.homunculusSkillWnd) {
    g_windowMgr.homunculusSkillWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }

  if (g_windowMgr.shortCutWnd) {
    g_windowMgr.shortCutWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00E25200
// FUNCTION: fn_23903
__declspec(noinline) void CSession::NotifyMercSkillWindows() {
  if (g_windowMgr.mercenarySkillWnd) {
    g_windowMgr.mercenarySkillWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }

  if (g_windowMgr.shortCutWnd) {
    g_windowMgr.shortCutWnd->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00E08260
// FUNCTION: fn_23753
void CSession::ResetCostumeItems() {
  for (int index = 0; index < 10; ++index) {
    this->costumeItems[index].Reset();
  }

  this->RequestBasicInfoRefresh();
}

// OFFSET: 0x00E08B40
// FUNCTION: fn_23770
float CSession::GetSkillFactor(int job) const {
  if ((job < JT_NOVICE_B || job > JT_THIEF_B) && job != JT_SUPERNOVICE_B && job != JT_SUPERNOVICE2_B &&
      static_cast<unsigned>(job - JT_KNIGHT_B) > JT_CHICKEN2_B - JT_KNIGHT_B && static_cast<unsigned>(job - JT_RUNE_KNIGHT_B) > JT_MADOGEAR_B - JT_RUNE_KNIGHT_B &&
      static_cast<unsigned>(job - JT_PORING_NOVICE_B) > JT_DOG_CHASER_B - JT_PORING_NOVICE_B && (job < JT_SHEEP_PRIEST_B || job > JT_PIG_BLACKSMITH_B) &&
      job != JT_PORING_SNOVICE2_B && static_cast<unsigned>(job - JT_PIG_MECHANIC_B) > JT_LION_CRUSADER_B - JT_PIG_MECHANIC_B && job != JT_DO_SUMMONER_B &&
      static_cast<unsigned>(job - JT_NINJA_B) > JT_STAR2_B - JT_NINJA_B && job != JT_STAR_EMPEROR_B && job != JT_SOUL_REAPER_B && job != JT_STAR2_EMPEROR_B &&
      job != JT_HAETAE_STAR_EMPEROR_B && job != JT_HAETAE_SOUL_REAPER_B && job != JT_DRUID_B && job != JT_KARNOS_B) {
    return 1.0f;
  }

  if (g_session.IsDoramJob(job) == true) {
    return 0.8f;
  }

  if ((job >= JT_NOVICE_B && job <= JT_THIEF_B) || job == JT_SUPERNOVICE_B || job == JT_SUPERNOVICE2_B) {
    return 0.75f;
  }

  return 0.82f;
}

// OFFSET: 0x00E08480
// FUNCTION: fn_48666
void CSession::DeleteSkill(std::uint32_t id) {
  this->m_skillBundle.Remove(id);
  if (this->m_skillBundle.RemoveExtra(id) == true) {
    this->NotifySkillWindows();
  }
}

// OFFSET: 0x00E084B0
// FUNCTION: fn_23761
void CSession::ClearAdditionalShortcutSkills() {
  for (int slot = 0; slot < 36; ++slot) {
    const NormalItemSlot& value = this->m_shortcutSlots[slot];
    if (value.itemId != ITEMID_NONE && value.enabled != 0 && value.itemId >= GD_APPROVAL && value.itemId < GD_LAST) {
      this->AssignShortcut(1, ITEMID_NONE, 0, slot, 0);
    }
  }

  for (int slot = 0; slot < 36; ++slot) {
    const NormalItemSlot& value = this->m_secondaryShortcutSlots[slot];
    if (value.itemId != ITEMID_NONE && value.enabled != 0 && value.itemId >= GD_APPROVAL && value.itemId < GD_LAST) {
      this->AssignShortcut(1, ITEMID_NONE, 0, slot, 1);
    }
  }
}

// OFFSET: 0x00E089A0
// FUNCTION: fn_23768
int CSession::SkillLevel(int id) const {
  if (id - 8000u <= 60u) {
    return g_session.HomunSkillLevel(id);
  }

  if (id - 8200u <= 41u || id - 8400u <= 57u) {
    return g_session.MercSkillLevel(id);
  }

  return g_session.UseLevel(id);
}

// OFFSET: 0x00E094E0
// FUNCTION: fn_23778
CGameActor* CSession::FindGameActor(std::uint32_t aid) const {
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode == nullptr) {
    return nullptr;
  }

  return mode->scene->GetGameActorByAID(aid);
}

// OFFSET: 0x00E07AA0
// FUNCTION: fn_23749
void CSession::AddProhibitionLog(std::uint32_t aid, std::uint32_t minutes) {
  const CRenderObject* actor = g_modeMgr.GetGameMode()->scene->GetGameActorByAID(aid);
  if (!actor) {
    return;
  }

  std::uint32_t accountId = actor->render.accountId;
  const std::string actorName = g_modeMgr.GetGameMode()->ActorName(aid);

  ProhibitionLogEntry entry;
  std::strcpy(entry.name, actorName.c_str());
  std::strcpy(entry.serverName, this->m_serverName.c_str());
  entry.minutes = minutes;
  entry.aid = aid;
  entry.accountId = accountId;

  SYSTEMTIME localTime;
  GetLocalTime(&localTime);
  entry.date = ((localTime.wYear << 8 | static_cast<short>(localTime.wMonth)) << 8) | static_cast<short>(localTime.wDay);
  entry.time = ((localTime.wHour << 8 | static_cast<short>(localTime.wMinute)) << 8) | static_cast<short>(localTime.wSecond);
  this->m_prohibitionLog.push_back(entry);

  CFile file;
  char path[256];
  GetCurrentDirectoryA(sizeof(path), path);
  char* data = std::strstr(path, "\\data");
  int count = 0;
  int size = 0;
  if (data) {
    std::memcpy(path, path, data - path);
  }
  std::strcat(path, "\\ProhibitionLog.gd");

  char* buffer;
  if (file.Open(path, 0, true, false)) {
    size = file.GetSize() - 4;
    buffer = new char[size];
    file.Read(&count, 4);
    file.Read(buffer, size);
    file.Close();
  }

  ++count;
  file.Open(path, 0x1001, true, false);
  file.Write(&count, 4);
  if (size) {
    file.Write(buffer, size);
  }

  int length = static_cast<int>(std::strlen(entry.name)) + 1;
  file.Write(&length, 4);
  file.Write(entry.name, length);
  length = static_cast<int>(std::strlen(entry.serverName)) + 1;
  file.Write(&length, 4);
  file.Write(entry.serverName, length);
  file.Write(&aid, 4);
  file.Write(&accountId, 4);
  file.Write(&entry.minutes, 4);
  file.Write(&entry.date, 4);
  file.Write(&entry.time, 4);
  file.Close();
  if (size) {
    delete[] buffer;
  }
}

// OFFSET: 0x00E07FB0
// FUNCTION: fn_23750
int CSession::ProcessEmotionShortcut(const char* text) {
  if (!text) {
    return 0;
  }

  CTokenizer tokenizer;
  tokenizer.Parse(std::string(text));
  if (tokenizer.tokens.size() == 0) {
    return 0;
  }

  LowercaseText(tokenizer[0]);
  CCashEmotionMgr* emotions = g_cashEmotionMgr;
  return emotions->PlaySearchedEmotion(tokenizer[0]);
}

// OFFSET: 0x00E08190
// FUNCTION: fn_23751
void CSession::RestoreSelectionItems() {
  bool restored = false;
  for (int index = 0; index < 5; ++index) {
    if (this->selectionItems[index].quantity != 0) {
      restored = true;
      g_session.AddInventoryItem(this->selectionItems[index], 0);
    }
  }

  if (restored) {
    RefreshItemWindows(&g_windowMgr);
  }
}

// OFFSET: 0x00E252B0
// FUNCTION: fn_23905
void CSession::ReturnStackedItem(int index, int count) {
  for (int slot = 0; slot < 5; ++slot) {
    const int quantity = this->selectionItems[slot].quantity;
    if (quantity != 0 && this->selectionItems[slot].itemIndex == index) {
      this->selectionItems[slot].quantity = count;
      g_session.AddInventoryItem(this->selectionItems[slot], 0);
      this->selectionItems[slot].quantity = quantity - count;
      RefreshItemWindows(&g_windowMgr);
      break;
    }
  }

  if (UIWindow* window = static_cast<UIWindow*>(g_windowMgr.rodexComposeWnd)) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00E07150
// FUNCTION: fn_23739
bool CSession::EquipCostumeItem(const ITEM_INFO& item, const char* name) {
  const EquipSlots slots = g_session.GetEquipSlots(item.wearLocation);
  const int order[3] = {std::get<0>(slots), std::get<1>(slots), std::get<2>(slots)};

  for (int index = 0; index < 3; ++index) {
    const int slot = order[index];
    if (slot != -1) {
      this->costumeItems[slot] = item;
      this->costumeItems[slot].quantity = 1;
      this->costumeItems[slot].expireTime = item.expireTime;
      this->costumeItems[slot].bindOnEquip = item.bindOnEquip;
      this->costumeItems[slot].sprite = item.sprite;
    }
  }

  this->RequestBasicInfoRefresh();
  EquipmentProperties::CEquipmentPropertiesMgr::GetInstance()->EquipWearable(&item, *name == '\0');
  this->InvalidateWindowFrames();
  return true;
}

// OFFSET: 0x00E098F0
// FUNCTION: fn_23784
int CSession::GetBodyStyleJob(int job) {
  return job;
}

// OFFSET: 0x00E09900
// FUNCTION: fn_23785
ITEM_INFO CSession::GetSelectionItemAt(int index) const {
  return this->selectionItems[index];
}

// OFFSET: 0x00E09970
// FUNCTION: fn_23786
CSkillInfo CSession::MercSkillAt(int index) const {
  if (this->m_mercSkills.size() == 0) {
    return CSkillInfo(-1);
  }

  int position = 0;
  for (auto it = this->m_mercSkills.begin(); it != this->m_mercSkills.end(); ++it) {
    if (position == index) {
      return *it;
    }

    ++position;
  }

  return CSkillInfo(-1);
}

// OFFSET: 0x00E0AAD0
// FUNCTION: fn_23802
ITEM_INFO CSession::GetAlternateCostumeItemAt(int index) const {
  if (index == 15) {
    return ITEM_INFO(0);
  }

  if (index >= 0 && index < 10) {
    return this->alternateCostumeItems[index];
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00E12B50
// FUNCTION: fn_52015
CSkillInfo* CSession::AdditionalSkillPtrAt(int index) {
  if (this->m_additionalSkills.size() <= index) {
    return nullptr;
  }

  auto it = this->m_additionalSkills.begin();
  std::advance(it, index);
  return &*it;
}

// OFFSET: 0x00E12B90
// FUNCTION: fn_52017
CSkillInfo* CSession::FindAdditionalSkill(std::uint32_t id) {
  return this->FindSkillInList(this->m_additionalSkills, id);
}

// OFFSET: 0x00E12BD0
// FUNCTION: fn_52019
CSkillInfo* CSession::HomunSkillPtrAt(int index) {
  if (this->m_homunSkills.size() <= index) {
    return nullptr;
  }

  auto it = this->m_homunSkills.begin();
  std::advance(it, index);
  return &*it;
}

// OFFSET: 0x00E12C20
// FUNCTION: fn_52023
CSkillInfo* CSession::FindHomunSkill(std::uint32_t id) {
  return this->FindSkillInList(this->m_homunSkills, id);
}

// OFFSET: 0x00E12C60
// FUNCTION: fn_52026
CSkillInfo* CSession::MercSkillPtrAt(int index) {
  if (this->m_mercSkills.size() <= index) {
    return nullptr;
  }

  auto it = this->m_mercSkills.begin();
  std::advance(it, index);
  return &*it;
}

// OFFSET: 0x00E12CB0
// FUNCTION: fn_52028
CSkillInfo* CSession::FindMercSkill(std::uint32_t id) {
  return this->FindSkillInList(this->m_mercSkills, id);
}

// OFFSET: 0x00E12CF0
// FUNCTION: fn_52030
CSkillInfo* CSession::SkillInListAt(std::list<CSkillInfo>& skills, int index) {
  if (skills.size() <= index) {
    return nullptr;
  }

  auto it = skills.begin();
  std::advance(it, index);
  return &*it;
}

// OFFSET: 0x00E12D30
// FUNCTION: fn_52031
CSkillInfo* CSession::FindSkillInList(std::list<CSkillInfo>& skills, std::uint32_t id) {
  if (skills.size() == 0) {
    return nullptr;
  }

  for (CSkillInfo& skill : skills) {
    if (skill.id == id) {
      return &skill;
    }
  }

  return nullptr;
}

// OFFSET: 0x00E13000
// FUNCTION: fn_23822
void CSession::FindLatestCompletedAchievements(int* second, int* first) {
  int bestValue = -1;
  int secondValue;
  for (auto it = this->achievements.begin(); it != this->achievements.end(); ++it) {
    if (it->second.completed) {
      const int value = it->second.completedAt;
      if (bestValue < value) {
        secondValue = bestValue;
        bestValue = value;
        *second = *first;
        *first = it->first;
      } else if (secondValue < value) {
        secondValue = value;
        *second = it->first;
      }
    }
  }
}

// OFFSET: 0x00E25150
// FUNCTION: fn_51074
void CSession::WriteProhibitionNumber(CFile& file, int value) {
  char text[256];
  std::sprintf(text, "%d", value);
  file.Write(text, static_cast<int>(std::strlen(text)));
  file.Write(" - ", 3);
}

// OFFSET: 0x00E25340
// FUNCTION: fn_51075
void CSession::SaveProhibitionLog() {
  int count = static_cast<int>(this->m_prohibitionLog.size());
  if (count == 0) {
    return;
  }

  CFile file;
  char path[256];
  GetCurrentDirectoryA(sizeof(path), path);
  char* data = std::strstr(path, "\\data");
  if (data) {
    std::memcpy(path, path, data - path);
  }
  std::strcat(path, "\\ProhibitionLog.gd");

  int length;
  file.Open(path, 0x1001, true, false);
  file.Write(&count, 4);
  for (int index = 0; index < count; ++index) {
    length = static_cast<int>(std::strlen(this->m_prohibitionLog[index].name)) + 1;
    file.Write(&length, 4);
    file.Write(this->m_prohibitionLog[index].name, length);
    length = static_cast<int>(std::strlen(this->m_prohibitionLog[index].serverName)) + 1;
    file.Write(&length, 4);
    file.Write(this->m_prohibitionLog[index].serverName, length);
    file.Write(&this->m_prohibitionLog[index].aid, 4);
    file.Write(&this->m_prohibitionLog[index].accountId, 4);
    file.Write(&this->m_prohibitionLog[index].minutes, 4);
    file.Write(&this->m_prohibitionLog[index].date, 4);
    file.Write(&this->m_prohibitionLog[index].time, 4);
  }
  file.Close();

  GetCurrentDirectoryA(sizeof(path), path);
  data = std::strstr(path, "\\data");
  if (data) {
    std::memcpy(path, path, data - path);
  }
  std::strcat(path, "\\ProhibitionLog.txt");

  file.Open(path, 0x1001, true, false);
  for (int index = 0; index < count; ++index) {
    length = static_cast<int>(std::strlen(this->m_prohibitionLog[index].name)) + 1;
    file.Write(this->m_prohibitionLog[index].name, length);
    file.Write(" - ", 3);
    length = static_cast<int>(std::strlen(this->m_prohibitionLog[index].serverName)) + 1;
    file.Write(this->m_prohibitionLog[index].serverName, length);
    file.Write(" - ", 3);
    char number[256];
    std::sprintf(number, "%d", this->m_prohibitionLog[index].aid);
    file.Write(number, static_cast<int>(std::strlen(number)));
    file.Write(" - ", 3);
    std::sprintf(number, "%d", this->m_prohibitionLog.data()[index].accountId);
    file.Write(number, static_cast<int>(std::strlen(number)));
    file.Write(" - ", 3);

    char text[256];
    const std::uint32_t time = this->m_prohibitionLog[index].time;
    const std::uint32_t date = this->m_prohibitionLog[index].date;
    const std::uint32_t year = date >> 16;
    const int month = static_cast<std::uint8_t>(date >> 8);
    const int day = static_cast<std::uint8_t>(date);
    const int hour = static_cast<std::uint8_t>(time >> 16);
    const int minute = static_cast<std::uint8_t>(time >> 8);
    const int second = static_cast<std::uint8_t>(time);
    std::sprintf(text, "%d분채금\t%d년 %d월 %d일\t%d시 %d분 %d초", this->m_prohibitionLog[index].minutes, year, month, day, hour, minute, second);
    file.Write(text, static_cast<int>(std::strlen(text)));
    file.Write("\r\n", 2);
  }
  file.Close();
}

// OFFSET: 0x00E19580
// FUNCTION: fn_23842
void CSession::LoadProhibitionLog() {
  CFile file;
  char path[256];
  GetCurrentDirectoryA(sizeof(path), path);
  char* data = std::strstr(path, "\\data");
  if (data) {
    std::memcpy(path, path, data - path);
  }
  std::strcat(path, "\\ProhibitionLog.gd");

  if (file.Open(path, 0, true, false)) {
    int count = 0;
    file.Read(&count, 4);
    for (int index = 0; index < count; ++index) {
      int length;
      ProhibitionLogEntry entry;
      file.Read(&length, 4);
      file.Read(entry.name, length);
      file.Read(&length, 4);
      file.Read(entry.serverName, length);
      file.Read(&entry.aid, 4);
      file.Read(&entry.accountId, 4);
      file.Read(&entry.minutes, 4);
      file.Read(&entry.date, 4);
      file.Read(&entry.time, 4);
      this->m_prohibitionLog.push_back(entry);
    }
    file.Close();
  }
}

// OFFSET: 0x00E19B50
// FUNCTION: fn_23845
void CSession::ClearPairValues(unsigned char clearThird, unsigned char clearSecond, unsigned char clearFirst) {
  if (clearFirst == 1) {
    this->m_pairValues[0] = -1;
  }
  if (clearSecond == 1) {
    this->m_pairValues[1] = -1;
  }
  if (clearThird == 1) {
    this->m_pairValues[2] = -1;
  }
}

// OFFSET: 0x00E19B90
// FUNCTION: fn_23846
void CSession::ResetPetEggAndJob() {
  g_session.petEggIndex = -1;
  g_session.petJob = -1;
}
