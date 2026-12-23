#include "Client/Session/Session.h"
#include "Contents/Items/ItemType.h"
#include "Resource/ResourcePreload.h"
#include "Contents/Skin/SkinMgr.h"
#include "UI/Events/UIRoulletteWnd.h"
#include "Render/Textures/TextureCache.h"
#include "UI/GameSettings/GameSettingsUI.h"
#include "Render/DX7/RenderSystemDX7.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "File/ResourcePath.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Contents/Emblems/GuildEmblemReqBundle.h"
#include "Contents/Configuration/GameSettingsMgr.h"
#include "Contents/Camera/Camera.h"
#include "Client/Input/Language.h"
#include "Client/Session/MemorialDungeonState.h"
#include "Contents/Items/ItemId.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Client/Mode/GameModeEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Actors/ActorEnums.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/CombatTypes.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Actors/Resources/EquipmentResourceMgr.h"
#include "Contents/Guild/GuildInfo.h"
#include "Contents/Guild/GuildMgr.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/World/World.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Skills/ClientSkills.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"
#include "File/File.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/NoticeEnums.h"
#include "Network/Packets/PacketId.h"
#include "Network/TextEncoding.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/Jobs/JobInheritance.h"
#include "UI/Status/UIBasicInfoWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/UIWindow.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Client/Application/ErrorDialog.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Cipher/XorBytes.h"
#include "Render/Text/EmbedFont.h"
#include "Script/LuaScript.h"
#include "Contents/Map/MapPropertyMgr.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Skills/SkillInfo.h"
#include "Client/Application/ApplicationWindow.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Jobs/JobNames.h"
#include "Contents/Tables/SimpleStringMgr.h"
#include "Contents/Tables/TipBoxTitles.h"
#include "File/CommonObject.h"
#include "Contents/World/WorldViewData.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "Contents/Achievement/AchievementMgr.h"
#include "Contents/Events/CheckAttendanceMgr.h"
#include "Contents/Items/BarterMarketItemMgr.h"
#include "Contents/Items/ChangeMaterialMgr.h"
#include "Contents/Items/ItemInfoMgr.h"
#include "Contents/RuneSystem/RuneSystem.h"
#include "Contents/Map/MapInfoMgr.h"
#include "Contents/Pet/PetEvolutionMgr.h"
#include "Contents/Map/PrivateAirplaneMgr.h"
#include "Contents/Events/SpecialPopupMgr.h"
#include "Resource/MSGSTRINGID.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <mbstring.h>
#include <list>
#include <string>
#include <vector>
#include <windows.h>
#include <timeapi.h>
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Contents/Messenger/MessengerWindows.h"
#include "UI/Items/UIEquipWnd.h"
#include "UI/Items/UIItemStoreWnd.h"
#include "UI/Shop/UIMerchantItemWnd.h"
#include "UI/Shop/UIMerchantMirrorItemWnd.h"
#include "UI/Skill/UINewSkillListWnd.h"
#include "UI/Status/UIHomunInfoWnd.h"
#include "UI/Status/UIMerInfoWnd.h"

template <>
// OFFSET: 0x00B15E70
// FUNCTION: fn_49487
inline std::map<int, PartyBookingEntry>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

template <>
// OFFSET: 0x00DC4BF0
// FUNCTION: fn_49418
inline std::map<int, SessionShop>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x004D0740
// FUNCTION: fn_49098
// STATIC: 0x01732638
// GLOBAL: gl_24474
CSession g_session;

// GLOBAL: gl_24723
int g_resetMessengerRandomStats = 1;

// OFFSET: 0x004D02C0
// FUNCTION: fn_49097
// GLOBAL: gl_25140
static std::string s_messageEndTag = "</MSG>";

class CTokenizer {
public:
  std::string& operator[](int index);
  int TokenCount() const;
  void Parse(const std::string& text);
  /* 0000 */ std::vector<std::string> tokens;
};

// OFFSET: 0x00DD8000
// FUNCTION: fn_23301
void CSession::SetPartyDead(std::uint32_t accountId, int dead) {
  for (MessengerMember& member : this->m_partyMembers) {
    if (member.accountId == accountId) {
      member.dead = dead;
      return;
    }
  }
}

// OFFSET: 0x00DD8030
// FUNCTION: fn_23302
void CSession::SetPartyJobLevel(std::uint32_t accountId, std::uint16_t job, std::uint16_t level) {
  for (MessengerMember& member : this->m_partyMembers) {
    if (member.accountId == accountId) {
      member.job = job;
      member.level = level;
      return;
    }
  }
}

// OFFSET: 0x00DD8070
// FUNCTION: fn_23303
void CSession::SetPartyLeader(std::uint32_t accountId, int leader) {
  for (MessengerMember& member : this->m_partyMembers) {
    if (member.accountId == accountId) {
      member.leader = leader;
      return;
    }
  }
}

// OFFSET: 0x00DD8380
// FUNCTION: fn_23305
void CSession::ClearAllInventoryCategories() {
  for (int index = 0; index < 11; ++index) {
    this->inventoryCategories[index].erase(this->inventoryCategories[index].begin(), this->inventoryCategories[index].end());
  }
}

// OFFSET: 0x00DD8450
// FUNCTION: fn_23306
void CSession::KeepEquipment() {
  for (auto entry = this->m_inventoryItems.begin(); entry != this->m_inventoryItems.end();) {
    switch (entry->itemType) {
    case TYPE_ARMOR:
    case TYPE_WEAPON:
    case TYPE_BOW:
    case TYPE_BOTHHAND:
    case TYPE_ARMORTM:
    case TYPE_ARMORTB:
    case TYPE_ARMORMB:
    case TYPE_ARMORTMB:
    case TYPE_GUN:
      ++entry;
      break;
    default:
      entry = this->m_inventoryItems.erase(entry);
      break;
    }
  }

  RefreshItemWindows(&g_windowMgr);
}

// OFFSET: 0x00DD8540
// FUNCTION: fn_23307
void CSession::ClearTradeItems() {
  this->m_purchaseItems.erase(this->m_purchaseItems.begin(), this->m_purchaseItems.end());
  this->m_storageItems.erase(this->m_storageItems.begin(), this->m_storageItems.end());
  this->m_shopItems.erase(this->m_shopItems.begin(), this->m_shopItems.end());
}

// OFFSET: 0x00DD85A0
// FUNCTION: fn_23308
void ClearMemberFlags(std::uint32_t* flags) {
  *flags &= ~0x40u;
}

// OFFSET: 0x00DD8660
// FUNCTION: fn_23310
void CSession::RemoveEquipment() {
  for (auto entry = this->m_inventoryItems.begin(); entry != this->m_inventoryItems.end();) {
    switch (entry->itemType) {
    case TYPE_ARMOR:
    case TYPE_WEAPON:
    case TYPE_BOW:
    case TYPE_BOTHHAND:
    case TYPE_ARMORTM:
    case TYPE_ARMORTB:
    case TYPE_ARMORMB:
    case TYPE_ARMORTMB:
    case TYPE_GUN:
      entry = this->m_inventoryItems.erase(entry);
      break;
    default:
      ++entry;
      break;
    }
  }

  RefreshItemWindows(&g_windowMgr);
}

// OFFSET: 0x00DD8750
// FUNCTION: fn_23311
void CSession::ResetSlots() {
  this->exchangeMoney = 0;
  this->m_exchangeItems[0].quantity = 0;
  this->m_exchangeItems[1].quantity = 0;
  this->m_exchangeItems[2].quantity = 0;
  this->m_exchangeItems[3].quantity = 0;
  this->m_exchangeItems[4].quantity = 0;
  this->m_exchangeItems[5].quantity = 0;
  this->m_exchangeItems[6].quantity = 0;
  this->m_exchangeItems[7].quantity = 0;
  this->m_exchangeItems[8].quantity = 0;
  this->m_exchangeItems[9].quantity = 0;
}

// OFFSET: 0x00DD87C0
// FUNCTION: fn_48665
void CSession::ClearSellItems() {
  this->m_sellItems.erase(this->m_sellItems.begin(), this->m_sellItems.end());
}

// OFFSET: 0x00DDD190
// FUNCTION: fn_23381
std::string CSession::GetBodyImfName(int job, int sex, int head, int costumeJob) {
  return g_equipmentResourceMgr->GetBodyImfName(job, sex, head, costumeJob);
}

// OFFSET: 0x00DDD280
// FUNCTION: fn_23382
void CSession::IconPath(const char* id, char* output, int identified) {
  const ITEM_DESC& value = FindItemDescription(std::atoi(id));
  const char* resource = identified != 0 ? value.identifiedResource : value.unidentifiedResource;
  std::sprintf(output, "유저인터페이스\\item\\%s.bmp", resource);
}

// OFFSET: 0x00DDD4E0
// FUNCTION: fn_23386
ITEM_INFO CSession::LookupClientItem(int id, unsigned char requireIdentified) const {
  const std::list<ITEM_INFO>& values = this->m_inventoryItems;
  if (values.empty()) {
    return ITEM_INFO(0);
  }

  for (auto it = values.begin(); it != values.end(); ++it) {
    if (std::atoi(it->itemId.c_str()) == id && (!requireIdentified || it->identified != 0)) {
      return *it;
    }
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDD5A0
// FUNCTION: fn_23387
ITEM_INFO CSession::LookupClientItemByIdentity(std::uint32_t id) const {
  const std::list<ITEM_INFO>& values = this->m_inventoryItems;
  if (values.empty()) {
    return ITEM_INFO(0);
  }

  auto it = values.begin();
  for (; it != values.end(); ++it) {
    if (it->itemIndex == id) {
      break;
    }
  }

  return it != values.end() ? *it : ITEM_INFO(0);
}

// OFFSET: 0x00DDE340
// FUNCTION: fn_23394
std::string CSession::GetBodyActionResourceName(int job, int sex, int costumeJob, int costume) {
  return g_equipmentResourceMgr->GetBodyResourceName(0, job, sex, costumeJob, costume);
}

// OFFSET: 0x00DE0E40
// FUNCTION: fn_23474
int CSession::UseLevel(int id) const {
  const auto key = static_cast<std::uint32_t>(id);

  if (key - 1u <= 0x1F3D) {
    return this->m_skillBundle.skillValues[key];
  }

  if (id > 10000) {
    return this->extendedSkillLevels[key - 10000u];
  }

  if (this->IsHomunculusSkill(key)) {
    const int index = id - 8000;

    if (index > -1) {
      return this->m_homunSkillLevels[index];
    }
  }

  return 0;
}

// OFFSET: 0x00DFA380
// FUNCTION: fn_52040
BOOL CSession::IsDefaultService() const {
  return g_serviceType == 0;
}

// OFFSET: 0x00DFA390
// FUNCTION: fn_23572
int CSession::IsAdminSubMode(int subMode) {
  if (IsAdminAccount(this->m_aid) && subMode == ADMIN_SUBMODE_PRIVILEGED) {
    return 1;
  }

  return 0;
}

// OFFSET: 0x00DFCD80
// FUNCTION: fn_23601
int CTokenizer::TokenCount() const {
  return static_cast<int>(this->tokens.size());
}

class CUserHotkeyMgr {
public:
  static bool Initialize();
  static void Shutdown();
};

// GLOBAL: gl_25445
int g_sessionTableLoadCount;

// OFFSET: 0x00DDE3B0
// FUNCTION: fn_52125
int CSession::GetShapeShiftJob() {
  return ShapeShiftJob(this->shapeShift, this->m_job);
}

// OFFSET: 0x00DDE860
// FUNCTION: fn_23401
int CSession::MercSkillLevel(int skillId) const {
  skillId -= 8200;
  if (skillId > -1) {
    return this->m_mercSkillLevels[skillId];
  }

  return 0;
}

// OFFSET: 0x00DFE4E0
// FUNCTION: fn_23604
void CSession::LoadOptionInfo() {
  g_session.m_hotkeyScript->Call("SetCmdOnOffList", "");
  ResourceExists("OptionInfo.lua", 1);
  g_textureFiltering = this->GetOptionInteger("Trilinear", 0);

  const int effectVolume = this->GetOptionInteger("Effect_Volume", 100);
  CSoundMgr* soundMgr = g_soundMgr;
  soundMgr->SetVolume(this->GetOptionInteger("Bgm_Volume", 100));
  soundMgr = g_soundMgr;
  soundMgr->SetTargetVolume(soundMgr->Volume());
  g_soundMgr->SetSampleVolume(effectVolume);
  g_soundMgr->Set3DVolume(effectVolume);

  this->m_autoOpenWhisperWindow = this->GetOptionInteger("AutoOpen1to1Window", 1);
  this->m_autoOpenFriendWhisperWindow = this->GetOptionInteger("AutoOpen1to1Window_Friend", 1);
  this->m_whisperOpenSound = this->GetOptionInteger("PlaySound_Open1to1Window", 1);
  this->m_simplifiedSkillList = this->GetOptionInteger("Simplicity_SkillList", 0);
  this->m_showSkillDescription = this->GetOptionInteger("Show_SkillDescript", 0);
  g_windowMgr.chatModeChanged = this->GetOptionInteger("ChangeChatMode", 1) != 0;
  this->m_lockMouse = this->GetOptionInteger("LockMouse", 0) != 0;
  this->m_channelCopId = this->GetOptionInteger("ChannelCopID", CHANNEL_COP_GRAVITY);

  g_outdoorCameraPitch = this->GetOptionFloat("Outdoor_ViewLatitude", -45.0f);
  g_outdoorCameraDistance = this->GetOptionFloat("Outdoor_ViewDistance", 300.0f);
  g_indoorCameraPitch = this->GetOptionFloat("Indoor_ViewLatitude", -45.0f);
  g_indoorCameraDistance = this->GetOptionFloat("Indoor_ViewDistance", 300.0f);
  const float maxIndoorDistance = g_cameraBaseDistance;

  if (g_indoorCameraPitch < -55.0f) {
    g_indoorCameraPitch = -55.0f;
  } else if (g_indoorCameraPitch > -35.0f) {
    g_indoorCameraPitch = -35.0f;
  }

  if (g_indoorCameraDistance < g_cameraMinDistance) {
    g_indoorCameraDistance = g_cameraMinDistance;
  }

  if (g_indoorCameraDistance > maxIndoorDistance) {
    g_indoorCameraDistance = maxIndoorDistance;
  }

  Singleton<CGameSettingsMgr>::GetInstance();
  ::SetOption(LookupMessage(MSI_EXPAND_SIGHT), this->GetOptionInteger(LookupMessage(MSI_EXPAND_SIGHT), 0) != 0);
  g_serviceOptionJitterScale = g_serviceOptions.Get(TT_EXPAND_SIGHT_ON_OFF) ? 480.0f : 400.0f;

  if (g_outdoorCameraPitch < -65.0f) {
    g_outdoorCameraPitch = -65.0f;
  } else if (g_outdoorCameraPitch > -25.0f) {
    g_outdoorCameraPitch = -25.0f;
  }

  if (g_outdoorCameraDistance < g_cameraMinDistance) {
    g_outdoorCameraDistance = g_cameraMinDistance;
  }

  if (g_outdoorCameraDistance > g_serviceOptionJitterScale) {
    g_outdoorCameraDistance = g_serviceOptionJitterScale;
  }

  g_skinInfo.m_name = this->GetOptionString("SkinName", "<Basic Skin>");
  this->monsterInfoEnabled = g_serviceOptions.Get(TT_ATTACK_SNAP_ON_OFF);
  g_session.m_showBattleFieldIcon = this->GetOptionInteger("ShowBattleFieldIcon", 1) != 0;
  Singleton<CGameSettingsMgr>::GetInstance()->ApplyScriptOption(ConfineCursor, "MouseExclusive");

  const int resetPolicy = this->RenderSystemResetPolicy();
  const int defaultBackend = this->DefaultRenderBackend();
  g_renderSystemReset = this->GetOptionInteger("RenderSystemReset", 1);

  if (resetPolicy != g_renderSystemReset) {
    g_configuredRenderBackend = defaultBackend;
    g_renderSystemReset = resetPolicy;
    g_configuredDeviceGuid = this->GetOptionGuid("DX9DEVICEID", g_defaultDrawGuidDX7);
  } else {
    g_configuredRenderBackend = this->GetOptionInteger("RENDERSYSTEM", defaultBackend);
    g_configuredDeviceGuid = this->GetOptionGuid("DX9DEVICEID", g_defaultDrawGuidDX7);
  }
  strncpy_s(g_configuredDeviceName, sizeof(g_configuredDeviceName), this->GetOptionString("DX9DEVICENAME", "").c_str(), _TRUNCATE);

  g_configuredFullscreen = this->GetOptionInteger("ISFULLSCREENMODE", 0);
  g_configuredScreenWidth = this->GetOptionInteger("WIDTH", 1024);
  g_configuredScreenHeight = this->GetOptionInteger("HEIGHT", 768);
  g_configuredOldWidth = this->GetOptionInteger("OLD_WIDTH", 0);
  g_configuredOldHeight = this->GetOptionInteger("OLD_HEIGHT", 0);

  if (static_cast<unsigned int>(g_configuredScreenHeight) < 664) {
    g_configuredScreenWidth = 1024;
    g_configuredScreenHeight = 768;
  }

  g_viewportWidth = g_configuredScreenWidth;
  g_viewportHeight = g_configuredScreenHeight;
  g_configuredBitsPerPixel = this->GetOptionInteger("BITPERPIXEL", 16);

  OSVERSIONINFOA version = {};
  version.dwOSVersionInfoSize = sizeof(version);
  GetVersionExA(&version);

  if (version.dwMajorVersion >= 6 && version.dwMinorVersion >= 2) {
    g_configuredBitsPerPixel = 32;
  }

  g_configuredDeviceCount = this->GetOptionInteger("DEVICECNT", 0);
  g_configuredModeCount = this->GetOptionInteger("MODECNT", 0);

  g_effectDetailLevel = this->GetOptionInteger("SPRITEMODE", SPRITE_QUALITY_HIGH);
  switch (g_effectDetailLevel) {
  case SPRITE_QUALITY_LOW:
    g_spriteHalfWidth = 1;
    g_spriteHalfHeight = 1;
    break;
  case SPRITE_QUALITY_MEDIUM:
    g_spriteHalfHeight = 1;
    break;
  default:
    g_spriteHalfWidth = 0;
    g_spriteHalfHeight = 0;
    break;
  }

  g_textureDetailLevel = this->GetOptionInteger("TEXTUREMODE", TEXTURE_QUALITY_HIGH);
  switch (g_textureDetailLevel) {
  case TEXTURE_QUALITY_LOW:
    g_textureReduction = 4;
    break;
  case TEXTURE_QUALITY_MEDIUM:
    g_textureReduction = 2;
    break;
  default:
    g_textureReduction = 1;
    break;
  }

  this->m_lockItemDrop = this->GetOptionInteger("bLockItemDropFromItemWnd", 0) != 0;
  this->m_skipPriceWarning = this->GetOptionInteger("bWarningPriceCheck", 0) == 0;
  this->m_muteSellSound = this->GetOptionInteger("bSoundEffectInItemSellWnd", 0) == 0;
  this->m_guildMemberListSort = this->GetOptionInteger("bGuildMemberListSort", 1) != 0;
  this->m_blockPrivateTab = this->GetOptionInteger("bBlockPrivateTab", 0) != 0;
  this->m_itemDefaultSort = this->GetOptionInteger("bItemDefaultSort", 0) != 0;
  this->m_itemAscendingOrder = this->GetOptionInteger("bItemAscendingOrder", 0) != 0;
  this->m_itemDescendingOrder = this->GetOptionInteger("bItemDescendingOrder", 0) != 0;
  this->m_showMenuIcon = this->GetOptionInteger("bShowMenuIcon", 1) != 0;

  Singleton<CGameSettingsMgr>::GetInstance()->ApplyScriptOption(0xF3, LookupMessage(MSI_EMBLEM_FRAME));
  Singleton<CGameSettingsMgr>::GetInstance()->ApplyScriptOption(0x10B, "bExtendDamage");
  Singleton<CGameSettingsMgr>::GetInstance()->ApplyScriptOption(0x10C, "bShowMapName");
  Singleton<CGameSettingsMgr>::GetInstance()->ApplyScriptOption(0x10D, "bShowOnlyMineFootprint");

  this->m_damageSkinIndex = this->GetOptionInteger("DamageSkin", 0);
  this->m_damageSkinMode = this->GetOptionInteger("DamageDir", 0);
  this->m_priorityClass = this->GetOptionInteger("PriorityClass", 32);

  Singleton<CGameSettingsMgr>::GetInstance()->ApplyScriptOption(0x10A, "bSummonTranslucent");
  Singleton<CGameSettingsMgr>::GetInstance()->ApplyScriptOption(0x109, "bHidePlayer");
  Singleton<CGameSettingsMgr>::GetInstance()->ApplyScriptOption(0x10E, "bQuickSlot");
}

// OFFSET: 0x00E0A3A0
// FUNCTION: fn_23795
std::string CSession::GetBodyJobName(int job) {
  return this->m_bodyJobNames[job];
}

// OFFSET: 0x00E0A430
// FUNCTION: fn_23796
std::string CSession::GetSexName(int sex) {
  return this->m_sexNames[sex];
}

// OFFSET: 0x00E13B00
// FUNCTION: fn_23826
int CSession::GetCurrentSex() {
  if (this->cachedSex != this->currentSex) {
    this->cachedSex = this->currentSex;
  }

  return this->cachedSex;
}

// OFFSET: 0x00DF9B90
// FUNCTION: fn_23562
int CSession::IsExchangeItemListFull() {
  return this->GetFilledExchangeItemList() == 10;
}

// OFFSET: 0x00DFFCF0
// FUNCTION: fn_23633
void CSession::ClearItemSelection() {
  for (auto it = this->m_inventoryItems.begin(); it != this->m_inventoryItems.end(); ++it) {
    if (it->selected == 1) {
      it->selected = 0;
    }
  }
}

// OFFSET: 0x00E2F9F0
// FUNCTION: fn_24162
int CSession::GetMaxBaseLevel(int job) const {
  if (g_session.IsTreeGroupThree(job) == true) {
    return g_session.m_maxBaseLevel4th;
  }
  if (g_session.IsTreeGroupTwo(job)) {
    return g_session.m_maxLevel;
  }
  if (g_session.IsSuperNovice2Job(job)) {
    return g_session.m_maxBaseLevelExtend2;
  }
  if (g_session.IsExpandedJob(job)) {
    return g_session.m_maxBaseLevelUpperJob;
  }
  return g_session.IsDoramJob(job) == true ? g_session.m_maxBaseLevelDoram
                                           : g_session.m_maxBaseLevel;
}

// OFFSET: 0x00E2FA80
// FUNCTION: fn_24163
int CSession::GetMaxJobLevel(int job) const {
  if (g_session.IsSuperNoviceJob(job)) {
    return g_session.m_maxJobLevelSuperNovice;
  }
  if ((job >= JT_KNIGHT_H && job < JT_NOVICE_B) || job == JT_GUNSLINGER || job == JT_NINJA || job == JT_GUNSLINGER_B || job == JT_NINJA_B ||
      job == JT_DRUID || job == JT_DRUID_B) {
    return g_session.m_maxJobLevel2nd;
  }
  if (job == JT_NOVICE || job == JT_NOVICE_B || job == JT_NOVICE_H) {
    return g_session.m_maxJobLevelNovice;
  }
  if (g_session.IsTreeGroupThree(job) == true) {
    return g_session.m_maxJobLevel4th;
  }
  if (g_session.IsTreeGroupTwo(job)) {
    return g_session.m_maxJobLevel3rd;
  }
  if (!g_session.IsExpandedJob(job)) {
    if (g_session.IsDoramJob(job) == true) {
      return g_session.m_maxJobLevelDoram;
    }
    if (!g_session.IsSuperNovice2Job(job)) {
      return g_session.m_maxJobLevelBase;
    }
  }
  return g_session.m_maxJobLevelUpperJob;
}

// OFFSET: 0x00E30A50
// FUNCTION: fn_24169
int CSession::DefaultRenderBackend() {
  const int value = this->m_hotkeyScript->GlobalInteger("RenderSystemDefault");
  int result = 0;
  if (value > 0) {
    result = value;
  }
  return result;
}

// OFFSET: 0x00E3CFF0
// FUNCTION: fn_24179
bool CSession::IsDoramJob(int job) const {
  switch (job) {
  case JT_TRIBE_DORAM:
  case JT_DO_SUMMONER:
  case JT_DO_CART_SUMMONER:
  case JT_DO_SUMMONER_B:
  case JT_DO_CART_SUMMONER_B:
  case JT_SPIRIT_HANDLER:
  case JT_SPIRIT_HANDLER_RIDING:
    return true;
  default:
    return false;
  }
}

// OFFSET: 0x00E3D090
// FUNCTION: fn_24180
bool CSession::IsEffectRenderEnabled() const {
  return true;
}

// OFFSET: 0x00E3D0A0
// FUNCTION: fn_24181
bool CSession::CheckInterval(long long interval) {
  const int now = static_cast<int>(timeGetTime());
  if (now >= this->m_lastIntervalTime + interval) {
    this->m_lastIntervalTime = now;
    return true;
  }

  return false;
}

// OFFSET: 0x00E3D0F0
// FUNCTION: fn_24182
bool CSession::IsPlayerPerformerJob(int) const {
  switch (g_session.m_job) {
  case JT_BARD:
  case JT_DANCER:
  case JT_BARD_H:
  case JT_DANCER_H:
  case JT_BARD_B:
  case JT_DANCER_B:
  case JT_MINSTREL:
  case JT_MINSTREL_H:
  case JT_MINSTREL_B:
  case JT_KAGEROU:
  case JT_OBORO:
  case JT_KAGEROU_B:
  case JT_OBORO_B:
  case JT_TROUBADOUR:
  case JT_TROUVERE:
  case JT_SHINKIRO:
  case JT_SHIRANUI:
    return true;
  default:
    return false;
  }
}

// OFFSET: 0x00E3D240
// FUNCTION: fn_24183
bool CSession::IsSpecialMonsterJob(int job) const {
  switch (job) {
  case JT_IMPERIAL_GUARD_CHICKEN_SPRITE:
  case JT_WISH_MAIDEN:
  case JT_I_G_RAKE_SCARABA:
  case JT_GM_HINALLE:
  case JT_G_OBSIDIAN:
  case JT_C4_ZOMBIE:
  case JT_C5_ZAKUDAM:
  case JT_C3_HARPY:
    return true;
  default:
    return false;
  }
}

// OFFSET: 0x00E3D290
// FUNCTION: fn_24184
unsigned char CSession::IsAllyActor(std::uint32_t aid, int job) {
  CGameActor* actor = this->FindGameActor(aid);
  if (actor) {
    switch (actor->objectType) {
    case NPC_TYPE:
    case NPC_EVT_TYPE:
    case NPC_DISGUISED_TYPE:
      return 1;
    }
  }

  return this->IsNpcJob(job);
}

// OFFSET: 0x00E3D300
// FUNCTION: fn_24186
bool CSession::IsSecondJob(int job) {
  return job >= JT_RUNE_KNIGHT_2ND && job < JT_SECOND_JOB_END;
}

// OFFSET: 0x00E3D320
// FUNCTION: fn_24187
bool CSession::IsRestrictedCharacterSlot(int value) const {
  if (value == -1) {
    return false;
  }

  return this->m_normalSlotCount - this->restrictedCharacterSlots <= value;
}

// OFFSET: 0x00E3D390
// FUNCTION: fn_24189
__declspec(noinline) int CSession::HasSwapEquipmentItem(std::uint32_t id) const {
  if (id == 0) {
    return 0;
  }

  for (int i = 0; i < 10; ++i) {
    if (id == this->swapCostumeItems[i].itemIndex || id == this->swapEquippedItems[i].itemIndex) {
      return 1;
    }
  }

  return 0;
}

// OFFSET: 0x00E3DB20
// FUNCTION: fn_24194
bool CSession::ResetCharacterSlotState() {
  this->m_normalSlotCount = 1;
  this->m_premiumSlotCount = 1;
  this->m_billingSlotCount = 1;
  this->m_producibleSlotCount = 1;
  this->m_validSlotCount = 1;
  this->characterSlotState = 1;
  this->characterCount = 1;
  this->petJob = -1;
  this->guildLeader = 0;
  this->m_serverTimeOffset = 0;
  this->m_serverTimeAdjustCount = 0;
  return true;
}

// OFFSET: 0x00DFF1F0
// FUNCTION: fn_23614
char* CSession::ConvertTooltipText(const char* source, char* output) const {
  if (output != source) {
    std::strcpy(output, source);
  }

  for (char* current = output; *current != '\0'; current = CharNextExA(static_cast<WORD>(g_textCodePage), current, 0)) {
    if (*current == '_') {
      *current = ' ';
    }
  }

  return output;
}

// OFFSET: 0x00DDE890
// FUNCTION: fn_23402
ITEM_INFO CSession::FindMerchantPurchaseSavedItem(std::uint32_t id) const {
  for (auto item = this->m_merchantPurchaseSavedItems.begin(); item != this->m_merchantPurchaseSavedItems.end(); ++item) {
    if (item->itemIndex == id) {
      return *item;
    }
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDE920
// FUNCTION: fn_23403
ITEM_INFO CSession::GetMerchantPurchaseSavedItemInfoBySequence(int index) const {
  if (this->m_merchantPurchaseSavedItems.empty()) {
    return ITEM_INFO(0);
  }

  std::list<ITEM_INFO>::const_iterator it = this->m_merchantPurchaseSavedItems.begin();
  int position = 0;
  while (it != this->m_merchantPurchaseSavedItems.end()) {
    if (position == index) {
      return *it;
    }
    ++position;
    ++it;
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDE9C0
// FUNCTION: fn_23404
int CSession::GetMerchantPurchaseSavedItemNum(std::uint32_t id) const {
  for (const ITEM_INFO& item : this->m_merchantPurchaseSavedItems) {
    if (item.itemIndex == id) {
      return item.quantity;
    }
  }

  return 0;
}

// OFFSET: 0x00DDE9F0
// FUNCTION: fn_23405
ITEM_INFO CSession::FindMerchantShopItem(std::uint32_t id) const {
  for (auto item = this->m_merchantShopItems.begin(); item != this->m_merchantShopItems.end(); ++item) {
    if (item->itemIndex == id) {
      return *item;
    }
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDEA80
// FUNCTION: fn_23406
ITEM_INFO CSession::GetMerchantShopItemInfoBySequence(int index) const {
  if (this->m_merchantShopItems.empty()) {
    return ITEM_INFO(0);
  }

  std::list<ITEM_INFO>::const_iterator it = this->m_merchantShopItems.begin();
  int position = 0;
  while (it != this->m_merchantShopItems.end()) {
    if (position == index) {
      return *it;
    }
    ++position;
    ++it;
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDEB20
// FUNCTION: fn_23407
int CSession::GetMerchantShopItemNum(std::uint32_t id) const {
  for (const ITEM_INFO& item : this->m_merchantShopItems) {
    if (item.itemIndex == id) {
      return item.quantity;
    }
  }

  return 0;
}

// OFFSET: 0x00DDEB50
// FUNCTION: fn_23408
ITEM_INFO CSession::FindMerchantMyShopItem(std::uint32_t id) const {
  for (auto item = this->m_merchantMyShopItems.begin(); item != this->m_merchantMyShopItems.end(); ++item) {
    if (item->itemIndex == id) {
      return *item;
    }
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDEBE0
// FUNCTION: fn_23409
ITEM_INFO CSession::GetMerchantMyShopItemInfoBySequence(int index) const {
  if (this->m_merchantMyShopItems.empty()) {
    return ITEM_INFO(0);
  }

  std::list<ITEM_INFO>::const_iterator it = this->m_merchantMyShopItems.begin();
  int position = 0;
  while (it != this->m_merchantMyShopItems.end()) {
    if (position == index) {
      return *it;
    }
    ++position;
    ++it;
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDEC80
// FUNCTION: fn_23410
int CSession::GetMerchantMyShopItemNum(std::uint32_t id) const {
  for (const ITEM_INFO& item : this->m_merchantMyShopItems) {
    if (item.itemIndex == id) {
      return item.quantity;
    }
  }

  return 0;
}

// OFFSET: 0x00DDECB0
// FUNCTION: fn_23411
ITEM_INFO CSession::FindMerchantPurchaseItem(std::uint32_t id) const {
  for (auto itemIt = this->m_merchantPurchaseItems.begin(); itemIt != this->m_merchantPurchaseItems.end(); ++itemIt) {
    const ITEM_INFO& item = *itemIt;
    if (item.itemIndex == id) {
      return item;
    }
  }

  return ITEM_INFO();
}

// OFFSET: 0x00DDED40
// FUNCTION: fn_23412
ITEM_INFO CSession::GetMerchantPurchaseItemInfoByItemId(int itemId) const {
  for (std::list<ITEM_INFO>::const_iterator it = this->m_merchantPurchaseItems.begin(); it != this->m_merchantPurchaseItems.end(); ++it) {
    const ITEM_INFO& item = *it;
    if (std::atoi(item.itemId.c_str()) == itemId) {
      return item;
    }
  }

  return ITEM_INFO();
}

// OFFSET: 0x00DDEDE0
// FUNCTION: fn_23413
ITEM_INFO CSession::GetMerchantPurchaseItemInfoBySequence(int index) const {
  if (this->m_merchantPurchaseItems.empty()) {
    return ITEM_INFO(0);
  }

  std::list<ITEM_INFO>::const_iterator it = this->m_merchantPurchaseItems.begin();
  int position = 0;
  while (it != this->m_merchantPurchaseItems.end()) {
    if (position == index) {
      return *it;
    }
    ++position;
    ++it;
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDEE80
// FUNCTION: fn_48654
int CSession::GetMerchantPurchaseItemNum(std::uint32_t id) const {
  for (const ITEM_INFO& item : this->m_merchantPurchaseItems) {
    if (item.itemIndex == id) {
      return item.quantity;
    }
  }

  return 0;
}

// OFFSET: 0x00DDEEB0
// FUNCTION: fn_23414
ITEM_INFO CSession::FindMerchantHopeToSellItem(std::uint32_t id) const {
  for (auto item = this->m_merchantHopeToSellItems.begin(); item != this->m_merchantHopeToSellItems.end(); ++item) {
    if (item->itemIndex == id) {
      return *item;
    }
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDF000
// FUNCTION: fn_23416
ITEM_INFO CSession::GetMerchantHopeToSellItemInfoBySequence(int index) const {
  std::list<ITEM_INFO>::const_iterator it = this->m_merchantHopeToSellItems.begin();
  int position = 0;
  while (it != this->m_merchantHopeToSellItems.end()) {
    if (position == index) {
      return *it;
    }
    ++position;
    ++it;
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDF0F0
// FUNCTION: fn_23418
int CSession::GetMerchantHopeToSellItemNum(std::uint32_t id) const {
  for (const ITEM_INFO& item : this->m_merchantHopeToSellItems) {
    if (item.itemIndex == id) {
      return item.quantity;
    }
  }

  return 0;
}

// OFFSET: 0x00DDF120
// FUNCTION: fn_23419
ITEM_INFO CSession::FindFilteredInventoryItem(std::uint32_t id) const {
  for (auto item = this->m_filteredInventoryItems.begin(); item != this->m_filteredInventoryItems.end(); ++item) {
    if (item->itemIndex == id) {
      return *item;
    }
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDF1B0
// FUNCTION: fn_23420
long long CSession::GetMerchantHopeToSellItemTotalPrice() const {
  long long total = 0;
  for (auto it = this->m_merchantHopeToSellItems.begin(); it != this->m_merchantHopeToSellItems.end(); ++it) {
    total += static_cast<long long>(it->realPrice) * it->quantity;
  }

  return total;
}

// OFFSET: 0x00DDF200
// FUNCTION: fn_23421
ITEM_INFO CSession::GetMerchantMirrorItemInfoBySequence(int index) const {
  if (this->m_merchantMirrorItems.empty()) {
    return ITEM_INFO(0);
  }

  std::list<ITEM_INFO>::const_iterator it = this->m_merchantMirrorItems.begin();
  int position = 0;
  while (it != this->m_merchantMirrorItems.end()) {
    if (position == index) {
      return *it;
    }
    ++position;
    ++it;
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DF9C20
// FUNCTION: fn_48657
bool CSession::HasMerchantPurchaseItem(std::uint32_t id) const {
  for (const ITEM_INFO& item : this->m_merchantPurchaseItems) {
    if (item.itemIndex == id) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00DF9C50
// FUNCTION: fn_23563
bool CSession::HasShopItemIdentity(std::uint32_t id) const {
  for (const ITEM_INFO& item : this->m_shopItems) {
    if (item.itemIndex == id) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00DF9C80
// FUNCTION: fn_23564
bool CSession::HasExchangeItem(std::uint32_t id) const {
  for (int index = 0; index < 10; ++index) {
    if (this->m_exchangeItems[index].quantity != 0 && this->m_exchangeItems[index].itemIndex == id) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00DDB7E0
// FUNCTION: fn_23355
const char* CSession::GatName2RswName(const char* gatName) {
  // GLOBAL: gl_24763
  static std::string rswName;
  rswName = gatName;
  if (rswName.size() >= 5) {
    rswName.resize(rswName.size() - 3);
    rswName += "rsw";
  }

  return rswName.c_str();
}

// OFFSET: 0x00DDEF40
// FUNCTION: fn_23415
ITEM_INFO CSession::GetMerchantHopeToSellItemInfoByItemId(const char* itemId) const {
  for (std::list<ITEM_INFO>::const_iterator it = this->m_merchantHopeToSellItems.begin(); it != this->m_merchantHopeToSellItems.end(); ++it) {
    if (it->itemId == itemId) {
      return *it;
    }
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDF090
// FUNCTION: fn_23417
int CSession::GetMerchantHopeToSellItemNumByItemId(const char* itemId) const {
  for (auto it = this->m_merchantHopeToSellItems.begin(); it != this->m_merchantHopeToSellItems.end(); ++it) {
    const ITEM_INFO& item = *it;
    if (item.itemId == itemId) {
      return item.quantity;
    }
  }

  return 0;
}

// OFFSET: 0x00DDF2A0
// FUNCTION: fn_48655
int CSession::GetMerchantMirrorItemNum(std::uint32_t id) const {
  for (const ITEM_INFO& item : this->m_merchantMirrorItems) {
    if (item.itemIndex == id) {
      return item.quantity;
    }
  }

  return 0;
}

// OFFSET: 0x00DDF2D0
// FUNCTION: fn_23422
SessionRecord0734 CSession::FindMiniPartyRecord(int id) const {
  for (const SessionRecord0734& record : this->miniPartyRecords) {
    if (id == record.id) {
      return record;
    }
  }

  return SessionRecord0734();
}

// OFFSET: 0x00DDF320
// FUNCTION: fn_23423
const char* CSession::GetBgmFileName(const char* rswName) {
  std::string name = rswName;
  const std::size_t position = name.rfind("@");
  if (position != std::string::npos && position >= 4) {
    name.erase(position - 4, 3);
  }

  auto found = std::lower_bound(
    this->m_bgmFileNames.begin(), this->m_bgmFileNames.end(), name.c_str(),
                                [](const std::pair<const char*, const char*>& entry, const char* value) { return std::strcmp(entry.first, value) < 0; });
  if (found != this->m_bgmFileNames.end() && std::strcmp(found->first, name.c_str()) == 0) {
    return found->second;
  }

  return "bgm\\01.mp3";
}

// OFFSET: 0x00DF9CC0
// FUNCTION: fn_48672
bool CSession::HasMiniPartyRecords() const {
  return this->miniPartyRecords.size() > 0;
}

// OFFSET: 0x00DF9CD0
// FUNCTION: fn_23565
bool CSession::HasInventorySearchItem(int itemId) const {
  if (!this->inventoryCategories[10].empty()) {
    for (std::list<ITEM_INFO>::const_iterator item = this->inventoryCategories[10].begin(); item != this->inventoryCategories[10].end(); ++item) {
      if (std::atoi(item->itemId.c_str()) == itemId) {
        return true;
      }
    }
  }

  return false;
}

// OFFSET: 0x00DF9D30
// FUNCTION: fn_23566
int CSession::IsFriendName(const char* name) const {
  for (const MessengerMember& member : this->m_friends) {
    if (member.name == name) {
      return 1;
    }
  }

  return 0;
}

// OFFSET: 0x00E1DFB0
// FUNCTION: fn_23889
int CSession::GetSiegeMode() const {
  return g_modeMgr.GetGameMode()->scene->isSiegeMode;
}

// OFFSET: 0x00DDB4D0
// FUNCTION: fn_23352
bool CSession::IsNumberWithCommas(char* text) {
  const int length = static_cast<int>(std::strlen(text));
  for (int i = 0; i < length; ++i) {
    if (text[i] == ',') {
      for (int j = i; j < length; ++j) {
        text[j] = j == length - 1 ? ' ' : text[j + 1];
      }
    }

    if ((text[i] < '0' || text[i] > '9') && text[i] != ' ') {
      return false;
    }
  }

  return true;
}

// OFFSET: 0x00DDC050
// FUNCTION: fn_23361
int CSession::FindSkillEffectId(int key) const {
  auto found = this->skillEffectIds.find(key);
  if (this->skillEffectIds.end() != found) {
    return found->second;
  }

  return -1;
}

// OFFSET: 0x00DDC0A0
// FUNCTION: fn_23362
int CSession::FindSkillFollowEffect(int key) const {
  auto found = this->skillFollowEffects.find(key);
  if (this->skillFollowEffects.end() != found) {
    return found->second;
  }

  return -1;
}

// OFFSET: 0x00DDC0F0
// FUNCTION: fn_23363
const char* CSession::GetAttrWaveName(int element) {
  switch (element) {
  case ELE_FIRE: {
    int roll = std::rand() % 2;
    if (roll < 0) {
      roll = 0;
    }
    switch (roll) {
    case 0:
      return "_enemy_hit_fire1.wav";
    case 1:
      return "_enemy_hit_fire2.wav";
    }
    break;
  }
  case ELE_WIND: {
    int roll = std::rand() % 2;
    if (roll < 0) {
      roll = 0;
    }
    switch (roll) {
    case 0:
      return "_enemy_hit_wind1.wav";
    case 1:
      return "_enemy_hit_wind2.wav";
    }
    break;
  }
  }

  int roll = std::rand() % 4;
  switch (roll >= 0 ? roll : 0) {
  case 0:
    return "_enemy_hit_normal1.wav";
  case 1:
    return "_enemy_hit_normal2.wav";
  case 2:
    return "_enemy_hit_normal3.wav";
  case 3:
  default:
    return "_enemy_hit_normal4.wav";
  }
}

// OFFSET: 0x00DDC240
// FUNCTION: fn_50889
std::string CSession::GetBodyPalName() {
  return g_equipmentResourceMgr->GetBodyPalName(this->m_job, this->cachedSex, this->m_bodyStyle, 0, 0, 0);
}

// OFFSET: 0x00DDD200
// FUNCTION: fn_50890
std::string CSession::GetBodyImfName() {
  return g_equipmentResourceMgr->GetBodyImfName(this->m_job, this->cachedSex, this->m_head, this->m_bodyCostume);
}

// OFFSET: 0x00DDC1D0
// FUNCTION: fn_23364
std::string CSession::GetBodyPalName(int job, int sex, int palette, int costumeJob, int costume, int unused) {
  return g_equipmentResourceMgr->GetBodyPalName(job, sex, palette, costumeJob, costume, unused);
}

// OFFSET: 0x00DDC2C0
// FUNCTION: fn_23365
std::string CSession::GetRaceBodyResourceName(int type, int raceJob, int job, int sex, int costumeJob) {
  return g_equipmentResourceMgr->GetRaceBodyResourceName(type, raceJob, job, sex, costumeJob);
}

// OFFSET: 0x00DDC330
// FUNCTION: fn_23366
ITEM_INFO* CSession::GetEquippedItem(const ITEM_INFO* item) {
  if (item == nullptr) {
    return nullptr;
  }

  if (item->wearLocation != 0) {
    if (item->wearLocation != EQP_AMMO || this->equippedArrowIndex == item->itemIndex) {
      return nullptr;
    }

    for (auto it = this->m_inventoryItems.begin(); it != this->m_inventoryItems.end(); ++it) {
      if (it->itemIndex == this->equippedArrowIndex) {
        return &*it;
      }
    }

    return nullptr;
  }

  ITEM_INFO* equipped = nullptr;
  switch (item->location) {
  case EQP_HEAD_LOW:
    equipped = &this->equippedItems[0];
    break;
  case EQP_HAND_R:
  case EQP_HAND_R | EQP_HAND_L:
    equipped = &this->equippedItems[1];
    break;
  case EQP_GARMENT:
    equipped = &this->equippedItems[2];
    break;
  case EQP_ACC_RL:
    equipped = &this->equippedItems[3];
    break;
  case EQP_ARMOR:
    equipped = &this->equippedItems[4];
    break;
  case EQP_HAND_L:
    equipped = &this->equippedItems[5];
    break;
  case EQP_SHOES:
    equipped = &this->equippedItems[6];
    break;
  case EQP_HEAD_TOP:
  case EQP_HEAD_TOP | EQP_HEAD_LOW:
  case EQP_HEAD_TOP | EQP_HEAD_MID:
  case EQP_HEAD_TOP | EQP_HEAD_MID | EQP_HEAD_LOW:
    equipped = &this->equippedItems[8];
    break;
  case EQP_HEAD_MID:
  case EQP_HEAD_MID | EQP_HEAD_LOW:
    equipped = &this->equippedItems[9];
    break;
  case EQP_COSTUME_HEAD_LOW:
    equipped = &this->costumeItems[0];
    break;
  case EQP_SHADOW_WEAPON:
    equipped = &this->costumeItems[1];
    break;
  case EQP_COSTUME_GARMENT:
    equipped = &this->costumeItems[2];
    break;
  case EQP_SHADOW_ACC_R:
    equipped = &this->costumeItems[3];
    break;
  case EQP_SHADOW_ARMOR:
    equipped = &this->costumeItems[4];
    break;
  case EQP_SHADOW_SHIELD:
    equipped = &this->costumeItems[5];
    break;
  case EQP_SHADOW_SHOES:
    equipped = &this->costumeItems[6];
    break;
  case EQP_SHADOW_ACC_L:
    equipped = &this->costumeItems[7];
    break;
  case EQP_COSTUME_HEAD_TOP:
  case EQP_COSTUME_HEAD_TOP | EQP_COSTUME_HEAD_MID:
  case EQP_COSTUME_HEAD_TOP | EQP_COSTUME_HEAD_LOW:
  case EQP_COSTUME_HEAD_TOP | EQP_COSTUME_HEAD_MID | EQP_COSTUME_HEAD_LOW:
    equipped = &this->costumeItems[8];
    break;
  case EQP_COSTUME_HEAD_MID:
  case EQP_COSTUME_HEAD_MID | EQP_COSTUME_HEAD_LOW:
    equipped = &this->costumeItems[9];
    break;
  }

  if (equipped != nullptr && equipped->quantity != 0) {
    return equipped;
  }

  return nullptr;
}

// OFFSET: 0x00DDC580
// FUNCTION: fn_23367
ITEM_INFO CSession::FindCostumeItem(std::uint32_t id, int* index) const {
  for (int i = 0; i < 10; ++i) {
    const ITEM_INFO& item = this->costumeItems[i];
    if (item.itemIndex == id) {
      *index = i;
      return item;
    }
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDC6F0
// FUNCTION: fn_23368
ITEM_INFO CSession::GetEquippedItemAt(int index) const {
  if (index == EQUIP_SLOT_AMMO) {
    return this->LookupClientItemByIdentity(this->equippedArrowIndex);
  }

  if (static_cast<unsigned int>(index) <= 9) {
    return this->equippedItems[index];
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDC7A0
// FUNCTION: fn_23369
ITEM_INFO CSession::FindEquippedItem(std::uint32_t id, int* index) const {
  for (int i = 0; i < 10; ++i) {
    const ITEM_INFO& item = this->equippedItems[i];
    if (item.itemIndex == id) {
      *index = i;
      return item;
    }
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDC830
// FUNCTION: fn_23370
ITEM_INFO CSession::GetExchangeItem(int index) const {
  return this->m_exchangeItems[index];
}

// OFFSET: 0x00DDC930
// FUNCTION: fn_52036
ITEM_INFO CSession::GetSellItemAt(int index) const {
  if (this->m_sellItems.size() == 0) {
    return ITEM_INFO(0);
  }

  std::list<ITEM_INFO>::const_iterator it = this->m_sellItems.begin();
  int position = 0;
  while (it != this->m_sellItems.end()) {
    if (position == index) {
      return *it;
    }
    ++position;
    ++it;
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDD300
// FUNCTION: fn_23384
std::uint16_t CSession::FindInventoryIndexByItemId(int itemId) {
  const int count = static_cast<int>(this->m_inventoryItems.size());
  for (int i = 0; i < count; ++i) {
    ITEM_INFO item = this->GetInventoryItemAt(i);
    if (std::atoi(item.itemId.c_str()) == itemId) {
      return static_cast<std::uint16_t>(item.itemIndex);
    }
  }

  return 0xFFFF;
}

// OFFSET: 0x00DDD400
// FUNCTION: fn_23385
std::vector<int> CSession::FindInventoryIndicesByItemId(int itemId, unsigned char identifiedOnly) {
  std::vector<int> indices;
  for (auto it = this->m_inventoryItems.begin(); it != this->m_inventoryItems.end(); ++it) {
    if (itemId == std::atoi(it->itemId.c_str()) && (identifiedOnly != 1 || it->identified == 1)) {
      indices.push_back(static_cast<int>(it->itemIndex));
    }
  }

  return indices;
}

// OFFSET: 0x00DDD0D0
// FUNCTION: fn_23379
int CSession::HomunSkillLevel(int skillId) const {
  skillId -= 8000;
  if (skillId > -1) {
    return this->m_homunSkillLevels[skillId];
  }

  return 0;
}

// OFFSET: 0x00DDD710
// FUNCTION: fn_23388
ITEM_INFO CSession::GetInventoryItemAt(int index) const {
  if (this->m_inventoryItems.size() == 0) {
    return ITEM_INFO(0);
  }

  std::list<ITEM_INFO>::const_iterator it = this->m_inventoryItems.begin();
  int position = 0;
  while (it != this->m_inventoryItems.end()) {
    if (position == index) {
      return *it;
    }
    ++position;
    ++it;
  }

  return ITEM_INFO(0);
}

// INLINED
static __forceinline ITEM_INFO* FindItemInListByItemId(std::list<ITEM_INFO>& items, int itemId, bool identifiedOnly) {
  if (items.size() == 0) {
    return nullptr;
  }

  for (ITEM_INFO& item : items) {
    if (std::atoi(item.itemId.c_str()) == itemId && (!identifiedOnly || item.identified != 0)) {
      return &item;
    }
  }

  return nullptr;
}

// OFFSET: 0x00DDD7B0
// FUNCTION: fn_23389
ITEM_INFO* CSession::FindInventoryItemByItemId(int itemId, bool identifiedOnly) {
  return FindItemInListByItemId(this->m_inventoryItems, itemId, identifiedOnly);
}

// OFFSET: 0x00DDD850
// FUNCTION: fn_51674
ITEM_INFO* CSession::LookupInventoryItemByItemId(int itemId, bool identifiedOnly) {
  if (this->m_inventoryItems.size() != 0) {
    for (ITEM_INFO& item : this->m_inventoryItems) {
      if (std::atoi(item.itemId.c_str()) == itemId && (!identifiedOnly || item.identified != 0)) {
        return &item;
      }
    }
  }

  return nullptr;
}

// OFFSET: 0x00DDD8B0
// FUNCTION: fn_51076
const char* CSession::GetItemIdText(std::uint32_t id) {
  const ITEM_INFO item = this->LookupClientItemByIdentity(id);
  if (item.itemIndex > 0) {
    return item.itemId.c_str();
  }

  for (int index = 0; index < 10; ++index) {
    if (this->equippedItems[index].quantity == 1 && this->equippedItems[index].itemIndex == id) {
      return this->equippedItems[index].itemId.c_str();
    }
  }

  return "검은물약";
}

// OFFSET: 0x00DDC610
// FUNCTION: fn_51300
int CSession::GetHpPercent() const {
  if (this->maxHp <= 0) {
    return 0;
  }

  return static_cast<int>(static_cast<std::int64_t>(this->hp) * 100 / this->maxHp);
}

// OFFSET: 0x00DDC640
// FUNCTION: fn_51301
int CSession::GetSpPercent() const {
  if (this->m_maxSp <= 0) {
    return 0;
  }

  return static_cast<int>(static_cast<std::int64_t>(this->m_sp) * 100 / this->m_maxSp);
}

// OFFSET: 0x00DDD810
// FUNCTION: fn_51305
ITEM_INFO* CSession::FindInventoryItem(int id) {
  if (this->m_inventoryItems.size() == 0) {
    return nullptr;
  }

  if (id <= 0) {
    return nullptr;
  }

  auto found = std::find_if(this->m_inventoryItems.begin(), this->m_inventoryItems.end(), [id](const ITEM_INFO& item) { return item.itemIndex == id; });
  if (found != this->m_inventoryItems.end() && found->itemIndex > 0) {
    return &*found;
  }

  return nullptr;
}

// OFFSET: 0x00DDF540
// FUNCTION: fn_51307
ITEM_INFO* CSession::FindInventoryCategoryItem(int list, int itemId) {
  if (list < 0) {
    return nullptr;
  }

  if (static_cast<unsigned int>(list) < 11 && this->inventoryCategories[list].size() != 0) {
    for (std::list<ITEM_INFO>::iterator it = this->inventoryCategories[list].begin(); it != this->inventoryCategories[list].end(); ++it) {
      if (std::atoi(it->itemId.c_str()) == itemId) {
        return &*it;
      }
    }
  }

  return nullptr;
}

// OFFSET: 0x00DF9AC0
// FUNCTION: fn_51309
bool CSession::IsMapObjectLightEnabled(const char* name) const {
  auto found = std::lower_bound(this->m_mapObjectLights.begin(), this->m_mapObjectLights.end(), name, [](const MapObjectLightEntry& entry, const char* value) {
    return std::strcmp(entry.name, value) < 0;
  });
  if (found != this->m_mapObjectLights.end() && std::strcmp(found->name, name) == 0) {
    return found->enabled;
  }

  return true;
}

// OFFSET: 0x00DDD9A0
// FUNCTION: fn_23390
int CSession::GetInventoryItemCount(int itemId) const {
  int count = 0;
  std::for_each(this->m_inventoryItems.begin(), this->m_inventoryItems.end(), [&](const ITEM_INFO& item) {
    if (std::atoi(item.itemId.c_str()) == itemId) {
      count += item.quantity;
    }
  });

  return count;
}

// OFFSET: 0x00DDD9F0
// FUNCTION: fn_52038
const char* CSession::GetItemResource(const char* itemId, int identified) const {
  const ITEM_DESC& description = FindItemDescription(std::atoi(itemId));
  return identified ? description.identifiedResource : description.unidentifiedResource;
}

// OFFSET: 0x00DDF5B0
// FUNCTION: fn_23424
ITEM_INFO CSession::GetInventoryCategoryItemInfoBySequence(int list, int index) const {
  if (list < 0) {
    return ITEM_INFO(0);
  }

  if (static_cast<unsigned int>(list) < 11 && this->inventoryCategories[list].size() != 0) {
    std::list<ITEM_INFO>::const_iterator it = this->inventoryCategories[list].begin();
    int position = 0;
    while (it != this->inventoryCategories[list].end()) {
      if (position == index) {
        return *it;
      }
      ++position;
      ++it;
    }
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDF660
// FUNCTION: fn_51077
const char* CSession::GetNavigationMapSubName() {
  std::string map(this->m_navigationPlayerMap);
  map += ".rsw";
  CMapInfoMgr* manager = g_mapInfoMgr;
  return manager->GetSignSubName(map.c_str());
}

// OFFSET: 0x00DDF7B0
// FUNCTION: fn_23425
int CSession::GetCommandId(const char* name) const {
  auto found = std::lower_bound(this->m_commandIds.begin(), this->m_commandIds.end(), name, [](const std::pair<const char*, int>& entry, const char* value) {
    return std::strcmp(entry.first, value) < 0;
  });
  if (found != this->m_commandIds.end() && std::strcmp(found->first, name) == 0) {
    return found->second;
  }

  return 3;
}

// INLINED
template <std::array Command>
static bool IsTalkCommand(const std::string& token) {
  const char* const text = token.data();
  const std::size_t length = token.size();
  return length == Command.size() && std::memcmp(text, Command.data(), Command.size()) == 0;
}

// OFFSET: 0x00DE1010
// FUNCTION: fn_23478
int CSession::GetTalkType(const char* text, int* talkType, std::string* parts) {
  std::string* const out = parts;
  int offset = 0;
  if (text == nullptr) {
    *talkType = TT_UNKNOWN;
    return -1;
  }

  CTokenizer tokenizer;
  tokenizer.Parse(std::string(text));
  if (tokenizer.tokens.size() == 0) {
    *talkType = TT_UNKNOWN;
    return -1;
  }

  LowercaseText(tokenizer[0]);
  if (text[0] != '/') {
    *talkType = TT_NORMAL;
  } else if (tokenizer[0] == "/\xA4\xD0") {
    *talkType = TT_BROADCAST;
    offset = 3;
  } else if (tokenizer[0] == "/b") {
    *talkType = TT_BROADCAST;
    offset = 2;
  } else if (tokenizer[0] == "/" "lb") {
    *talkType = TT_LOCALBROADCAST;
    offset = 3;
  } else if (tokenizer[0] == "/" "\xA4\xD3" "\xA4\xD0") {
    *talkType = TT_LOCALBROADCAST;
    offset = 5;
  } else if (tokenizer[0] == "/" "nb") {
    *talkType = TT_NAMELESS_BROADCAST;
    offset = 3;
  } else if (tokenizer[0] == "/" "\xC6\xC4" "\xB6\xF5" "\xB8\xBB") {
    *talkType = TT_NAMELESS_BLUEBROADCAST;
    offset = 7;
  } else if (tokenizer[0] == "/" "\xA4\xCC" "\xA4\xD0") {
    *talkType = TT_NAMELESS_BROADCAST;
    offset = 5;
  } else if (tokenizer[0] == "/nlb") {
    *talkType = TT_NAMELESS_LOCALBROADCAST;
    offset = 4;
  } else if (tokenizer[0] == "/" "\xA4\xCF" "\xA4\xD0") {
    *talkType = TT_NAMELESS_LOCALBROADCAST;
    offset = 5;
  } else if (tokenizer[0] == "/" "bb") {
    *talkType = TT_NAMELESS_BLUEBROADCAST;
    offset = 3;
  } else if (tokenizer[0] == "/지역파란말") {
    *talkType = TT_NAMELESS_BLUELOCALBROADCAST;
    offset = 11;
  } else if (tokenizer[0] == "/" "mb") {
    *talkType = TT_NAMELESS_BLUELOCALBROADCAST;
    offset = 3;
  } else if (tokenizer[0] == "/kill") {
    *talkType = TT_DISCONNECT_CHARACTER;
    offset = 5;
  } else if (tokenizer[0] == "/v" || tokenizer[0] == "/" "\xA4\xBD") {
    *talkType = TT_VOLUME;
    if (tokenizer.TokenCount() < 2) {
      const int volumeValue = g_soundMgr->sampleVolume;
      char volume[36];
      _itoa(volumeValue, volume, 10);
      out[0] = volume;
    } else {
      out[0] = tokenizer[1];
    }
    offset = -1;
  } else if (tokenizer[0] == "/" "bv" || tokenizer[0] == "/" "\xA4\xD0" "\xA4\xBD") {
    *talkType = TT_BVOLUME;
    if (tokenizer.TokenCount() < 2) {
      const int volumeValue = g_soundMgr->Volume();
      char volume[36];
      _itoa(volumeValue, volume, 10);
      out[0] = volume;
    } else {
      out[0] = tokenizer[1];
    }
    offset = -1;
  } else if ((tokenizer[0] == "/" "gc" || tokenizer[0] == "/" "g" "u" "i" "l" "d" "c" "h" "a" "t") && tokenizer.TokenCount() >= 2) {
    *talkType = TT_GUILD_CHAT;
    out[0] = text + (tokenizer[0] != "/" "gc" ? 11 : 4);
    offset = -1;
  } else if ((tokenizer[0] == "/ex" || tokenizer[0] == "/\xC2\xF7\xB4\xDC") && tokenizer.TokenCount() >= 2) {
    *talkType = TT_REQ_WHISPER_PC_EX;
    if (tokenizer[0] == "/ex") {
      out[0] = text + 4;
    } else {
      out[0] = text + 6;
    }
    offset = -1;
  } else if ((tokenizer[0] == "/in" || tokenizer[0] == "/\xC7\xD8\xC1\xA6") && tokenizer.TokenCount() >= 2) {
    *talkType = TT_REQ_WHISPER_PC_IN;
    if (tokenizer[0] == "/in") {
      out[0] = text + 4;
    } else {
      out[0] = text + 6;
    }
    offset = -1;
  } else if (tokenizer[0] == "/red") {
    *talkType = TT_IS_REDCELL;
    offset = -1;
    for (int index = 1; index < tokenizer.TokenCount(); ++index) {
      const std::string& token = tokenizer[index];
      out[0] += token;
      out[0] += " ";
    }
  } else if ((tokenizer[0] == "/"
                              "\xB0\xC5"
                              "\xB7\xA1" ||
              tokenizer[0] == "/"
                              "r"
                              "j"
                              "f"
                              "o" ||
              tokenizer[0] == "/"
                              "\xB1\xB3"
                              "\xC8\xAF" ||
              tokenizer[0] == "/"
                              "r"
                              "y"
                              "g"
                              "h"
                              "k"
                              "s" ||
              tokenizer[0] == "/"
                              "deal" ||
              tokenizer[0] == "/"
                              "\xA4\xB7"
                              "\xA4\xA7"
                              "\xB9\xCC") &&
             tokenizer.TokenCount() == 2) {
    *talkType = TT_REQ_EXCHANGE_ITEM;
    out[0] = tokenizer[1];
    offset = -1;
  } else if ((tokenizer[0] == "/\xB1\xE6\xB5\xE5" || tokenizer[0] == "/rlfem" || tokenizer[0] == "/guild") && tokenizer.TokenCount() == 2) {
    *talkType = TT_REQ_MAKE_GUILD;
    out[0] = tokenizer[1];
    offset = -1;
  } else if ((tokenizer[0] == "/" "\xC7\xD8" "\xC3\xBC" || tokenizer[0] == "/gocp" || tokenizer[0] == "/breakguild") && tokenizer.TokenCount() == 2) {
    *talkType = TT_REQ_BREAK_GUILD;
    out[0] = tokenizer[1];
    offset = -1;
  } else if ((tokenizer[0] == "/결성" || tokenizer[0] == "/ruftjd" || tokenizer[0] == "/organize") && tokenizer.TokenCount() == 2) {
    *talkType = TT_REQ_MAKE_GROUP;
    out[0] = tokenizer[1];
    offset = -1;
  } else if ((tokenizer[0] == "/몬스터" || tokenizer[0] == "/아이템" || tokenizer[0] == "/item" || tokenizer[0] == "/monster") && tokenizer.TokenCount() >= 2) {
    *talkType = TT_REQ_ITEM_CREATE;
    out[0] = tokenizer[1];
    if (tokenizer.TokenCount() > 2) {
      std::string joined;
      for (int index = 1; index < tokenizer.TokenCount(); ++index) {
        if (index + 1 != tokenizer.TokenCount()) {
          joined.append(tokenizer[index] + " ");
        } else {
          joined.append(tokenizer[index]);
        }
      }
      out[0] = joined;
    }
    offset = -1;
  } else if ((tokenizer[0] == "/맵이동" || tokenizer[0] == "/mapmove" || tokenizer[0] == "/mm") && tokenizer.TokenCount() > 1) {
    *talkType = TT_REQ_MOVETO_MAP;
    out[0] = tokenizer[1];
    offset = -1;
    if (tokenizer.TokenCount() == 4) {
      out[1] = tokenizer[2];
      out[2] = tokenizer[3];
    } else {
      out[1] = out[2] = "0";
    }
  } else if ((tokenizer[0] == "/제명" || tokenizer[0] == "/wpaud" || tokenizer[0] == "/expel") && tokenizer.TokenCount() == 2) {
    *talkType = TT_REQ_EXPEL_GROUP_MEMBER;
    out[0] = tokenizer[1];
    offset = -1;
  } else if (tokenizer[0] == "/sm" && tokenizer.TokenCount() == 2) {
    *talkType = TT_TEST_SHOW_IMAGE;
    out[0] = tokenizer[1];
    offset = -1;
  } else if (tokenizer[0] == "/resetstate") {
    *talkType = TT_REQ_RESETSTATE;
    offset = -1;
  } else if (tokenizer[0] == "/resetskill") {
    *talkType = TT_REQ_RESETSKILL;
    if (tokenizer.TokenCount() >= 2) {
      out[0] = tokenizer[1];
    } else {
      out[0] = "1";
    }
    offset = -1;
  } else if ((tokenizer[0] == "/changemaptype" || tokenizer[0] == "/cmt") && tokenizer.TokenCount() == 4) {
    *talkType = TT_CHANGE_MAPTYPE;
    out[0] = tokenizer[1];
    out[1] = tokenizer[2];
    out[2] = tokenizer[3];
    offset = -1;
  } else if (tokenizer[0] == "/emblem" || tokenizer[0] == "/엠블렘" || tokenizer[0] == "/앰블렘" || tokenizer[0] == "/dpaqmffpa" || tokenizer[0] == "/doaqmffpa") {
    *talkType = TT_SHOW_EMBLEM_ON_OFF;
    offset = -1;
  } else if (tokenizer[0] == "/hide") {
    *talkType = TT_HIDE;
    offset = -1;
  } else if (tokenizer[0] == "/폰트" || tokenizer[0] == "/font") {
    *talkType = TT_NAME_ABOVE_HEAD_ON_OFF;
    offset = -1;
  } else if (tokenizer[0] == "/mineffect" || tokenizer[0] == LookupMessage(MSI_MINEFFECT)) {
    *talkType = TT_MIN_EFFECT_ON_OFF;
    offset = -1;
  } else if (tokenizer[0] == "/remove" && tokenizer.TokenCount() == 2) {
    *talkType = TT_REMOVE;
    out[0] = tokenizer[1];
    offset = -1;
  } else if (tokenizer[0] == "/summon" && tokenizer.TokenCount() == 2) {
    *talkType = TT_RECALL_GID;
    out[0] = tokenizer[1];
    offset = -1;
  } else if (tokenizer[0] == "/shift") {
    *talkType = TT_SHIFT;
    for (int index = 0; index < tokenizer.TokenCount() - 1; ++index) {
      out[index] = tokenizer[index + 1];
    }
    offset = -1;
  } else if (tokenizer[0] == "/recall" && tokenizer.TokenCount() == 2) {
    *talkType = TT_RECALL_AID;
    out[0] = tokenizer[1];
    offset = -1;
  } else if (tokenizer[0] == "/check" && tokenizer.TokenCount() == 2) {
    *talkType = TT_CHECK_ID;
    out[0] = tokenizer[1];
    offset = -1;
  } else if (tokenizer[0] == "/rc" && tokenizer.TokenCount() == 2) {
    *talkType = TT_RC_ID;
    out[0] = tokenizer[1];
    offset = -1;
  } else if (tokenizer[0] == "/요금") {
    *talkType = TT_BILLING_INFO;
    offset = -1;
  } else if (tokenizer[0] == "/이름표시" || tokenizer[0] == "/showname") {
    *talkType = TT_BOLD_NAME_TYPE_ON_OFF;
  } else if (tokenizer[0] == "/str+" && tokenizer.TokenCount() > 1) {
    *talkType = TT_SIYEON_STATUS;
    g_modeMgr.GetGameMode()->SendMsg(MM_STATUS_CHANGE, SP_STR, std::atoi(tokenizer[1].c_str()), 0, 0);
  } else if (tokenizer[0] == "/agi+" && tokenizer.TokenCount() > 1) {
    *talkType = TT_SIYEON_STATUS;
    g_modeMgr.GetGameMode()->SendMsg(MM_STATUS_CHANGE, SP_AGI, std::atoi(tokenizer[1].c_str()), 0, 0);
  } else if (tokenizer[0] == "/luk+" && tokenizer.TokenCount() > 1) {
    *talkType = TT_SIYEON_STATUS;
    g_modeMgr.GetGameMode()->SendMsg(MM_STATUS_CHANGE, SP_LUK, std::atoi(tokenizer[1].c_str()), 0, 0);
  } else if (tokenizer[0] == "/int+" && tokenizer.TokenCount() > 1) {
    *talkType = TT_SIYEON_STATUS;
    g_modeMgr.GetGameMode()->SendMsg(MM_STATUS_CHANGE, SP_INT, std::atoi(tokenizer[1].c_str()), 0, 0);
  } else if (tokenizer[0] == "/vit+" && tokenizer.TokenCount() > 1) {
    *talkType = TT_SIYEON_STATUS;
    g_modeMgr.GetGameMode()->SendMsg(MM_STATUS_CHANGE, SP_VIT, std::atoi(tokenizer[1].c_str()), 0, 0);
  } else if (tokenizer[0] == "/dex+" && tokenizer.TokenCount() > 1) {
    *talkType = TT_SIYEON_STATUS;
    g_modeMgr.GetGameMode()->SendMsg(MM_STATUS_CHANGE, SP_DEX, std::atoi(tokenizer[1].c_str()), 0, 0);
  } else if (tokenizer[0] == "/pow+" && tokenizer.TokenCount() > 1) {
    *talkType = TT_SIYEON_STATUS;
    g_modeMgr.GetGameMode()->SendMsg(MM_ADVANCED_STATUS_CHANGE, SP_POW, std::atoi(tokenizer[1].c_str()), 0, 0);
  } else if (tokenizer[0] == "/sta+" && tokenizer.TokenCount() > 1) {
    *talkType = TT_SIYEON_STATUS;
    g_modeMgr.GetGameMode()->SendMsg(MM_ADVANCED_STATUS_CHANGE, SP_STA, std::atoi(tokenizer[1].c_str()), 0, 0);
  } else if (tokenizer[0] == "/wis+" && tokenizer.TokenCount() > 1) {
    *talkType = TT_SIYEON_STATUS;
    g_modeMgr.GetGameMode()->SendMsg(MM_ADVANCED_STATUS_CHANGE, SP_WIS, std::atoi(tokenizer[1].c_str()), 0, 0);
  } else if (tokenizer[0] == "/spl+" && tokenizer.TokenCount() > 1) {
    *talkType = TT_SIYEON_STATUS;
    g_modeMgr.GetGameMode()->SendMsg(MM_ADVANCED_STATUS_CHANGE, SP_SPL, std::atoi(tokenizer[1].c_str()), 0, 0);
  } else if (tokenizer[0] == "/con+" && tokenizer.TokenCount() > 1) {
    *talkType = TT_SIYEON_STATUS;
    g_modeMgr.GetGameMode()->SendMsg(MM_ADVANCED_STATUS_CHANGE, SP_CON, std::atoi(tokenizer[1].c_str()), 0, 0);
  } else if (tokenizer[0] == "/crt+" && tokenizer.TokenCount() > 1) {
    *talkType = TT_SIYEON_STATUS;
    g_modeMgr.GetGameMode()->SendMsg(MM_ADVANCED_STATUS_CHANGE, SP_CRT, std::atoi(tokenizer[1].c_str()), 0, 0);
  } else if (tokenizer[0] == "/hi") {
    std::string message;
    message = "";
    *talkType = TT_EX_HI;
    if (tokenizer.TokenCount() > 1) {
      out[0] = tokenizer[1];
      for (int index = 1; index < tokenizer.TokenCount(); ++index) {
        message.append(tokenizer[index]);
        message.append(" ");
      }
      g_windowMgr.SetChatInputText(message.c_str());
    }
    offset = -1;
  } else if (tokenizer[0] == "/초대" || tokenizer[0] == "/cheo" || tokenizer[0] == "/invite") {
    *talkType = TT_REQ_INVITE_PARTY;
    std::string command(text);
    const std::size_t space = command.find(" ", 0);
    if (space != std::string::npos) {
      command.erase(0, space + 1);
      out[0] = command;
    } else {
      g_windowMgr.SetChatInputText(LookupMessage(MSI_PARTY_INVITE));
    }
    offset = -1;
  } else if (tokenizer[0] == "/길드초대" || tokenizer[0] == "/rlfemcheo" || tokenizer[0] == "/guildinvite") {
    *talkType = TT_REQ_INVITE_GUILD;
    std::string command(text);
    const std::size_t space = command.find(" ", 0);
    if (space != std::string::npos) {
      command.erase(0, space + 1);
      out[0] = command;
    } else {
      g_windowMgr.SetChatInputText(LookupMessage(MSI_GUILD_INVITE));
    }
    offset = -1;
  } else if (tokenizer[0] == "/web" && tokenizer.TokenCount() >= 2) {
    *talkType = TT_WEB_BROWSER;
    out[0] = tokenizer[1];
  } else if ((tokenizer[0] == "/navi" || tokenizer[0] == "/navigation") && tokenizer.TokenCount() >= 3) {
    *talkType = TT_NAVIGATION;
    offset = -1;
    out[0] = tokenizer[1];
    out[1] = tokenizer[2];
  } else if ((tokenizer[0] == "/navi2" || tokenizer[0] == "/navigation2") && tokenizer.TokenCount() >= 4) {
    *talkType = TT_NAVIGATION2;
    offset = -1;
    out[0] = tokenizer[1];
    out[1] = tokenizer[2];
    out[2] = tokenizer[3];
  } else if (tokenizer[0] == "/naviopen") {
    *talkType = TT_NAVIGATION3;
    offset = -1;
  } else if ((tokenizer[0] == "/cl" || tokenizer[0] == "/clanchat") && tokenizer.TokenCount() >= 2) {
    *talkType = TT_CLAN_CHAT;
    out[0] = text + (tokenizer[0] != "/cl" ? 10 : 4);
    offset = -1;
  } else if (tokenizer[0] == LookupMessage(MSI_BARGAINSALE_TOOLWND_CALL)) {
    *talkType = TT_REQ_BARGAINSALE;
    offset = -1;
  } else if (tokenizer[0] == "/cashshop") {
    *talkType = TT_SHOW_CASHSHOP_BTN_ON_OFF;
    offset = -1;
  } else if (tokenizer[0] == "/goldpc") {
    *talkType = TT_SHOW_GOLDPCCAFE_ON_OFF;
    offset = -1;
  } else if (tokenizer[0] == "/roulette") {
    *talkType = TT_SHOW_ROULETTE_BTN_ON_OFF;
    offset = -1;
  } else if (tokenizer[0] == "/quake") {
    *talkType = TT_QUAKE_ON_OFF;
    offset = -1;
  } else if (tokenizer[0] == "/매크로등록" || tokenizer[0] == "/macro_register" || tokenizer[0] == "/mr") {
    *talkType = TT_MACRO_REGISTER;
    offset = -1;
  } else if (tokenizer[0] == "/매크로확인" || tokenizer[0] == "/macro_preview" || tokenizer[0] == "/mp") {
    *talkType = TT_MACRO_PREVIEW;
    offset = -1;
    if (tokenizer.TokenCount() >= 2) {
      out[0] = tokenizer[1];
    }
  } else if (tokenizer[0] == "/매크로신고" || tokenizer[0] == "/macro_detector" || tokenizer[0] == "/md") {
    *talkType = TT_MACRO_DETECTOR;
    offset = -1;
    if (tokenizer.TokenCount() >= 2) {
      out[0] = tokenizer[1];
    }
  } else if (tokenizer[0] == "/setcamera" && tokenizer.TokenCount() > 2) {
    *talkType = TT_SET_CAMERA;
    out[0] = tokenizer[1];
    out[1] = tokenizer[2];
    offset = -1;
    if (tokenizer.TokenCount() == 4) {
      out[2] = tokenizer[3];
    }
  } else if (tokenizer[0] == "/resetcooltime" || tokenizer[0] == "/rct") {
    *talkType = TT_RESET_COOLTIME;
    offset = -1;
  } else if (tokenizer[0] == "/call" || tokenizer[0] == "/호출") {
    *talkType = TT_BLOCK_CALL_ON_OFF;
    offset = -1;
  } else if (tokenizer[0] == "/환복" || tokenizer[0] == "/changedress" || tokenizer[0] == "/nocosplay") {
    *talkType = TT_EX_NO_COS_PLAY;
    offset = -1;
  } else if (tokenizer[0] == "/노점보기" || tokenizer[0] == "/showshop") {
    *talkType = TT_SHOW_MERCHANT_SHOP_ON_OFF;
    offset = -1;
  } else if (tokenizer[0] == "/prison") {
    *talkType = TT_PRISON_USER;
    if (tokenizer.TokenCount() >= 2) {
      out[0] = tokenizer[1];
    }
    offset = -1;
  } else if (tokenizer[0] == "/계정한정" || tokenizer[0] == "/accountlimitedtool") {
    *talkType = TT_OPEN_ACCOUNT_LIMITED_TOOL;
    offset = -1;
  } else if (tokenizer[0] == "/모험가중개소" || tokenizer[0] == "/중개소" || tokenizer[0] == "/agency") {
    *talkType = TT_ADVEN_PARTY_BOARD;
    offset = -1;
  } else if (tokenizer[0] == "/removeon") {
    *talkType = TT_REMOVE_ON;
    out[0] = tokenizer.TokenCount() >= 2 ? tokenizer[1] : std::string("0");
    out[1] = tokenizer.TokenCount() >= 3 ? tokenizer[2] : std::string("0");
    offset = -1;
  } else if (tokenizer[0] == "/removeoff") {
    *talkType = TT_REMOVE_OFF;
    if (tokenizer.TokenCount() >= 2) {
      out[0] = tokenizer[1];
    }
    offset = -1;
  } else if ((tokenizer[0] == "/MacroChecker" || tokenizer[0] == "/macrochecker") && tokenizer.TokenCount() > 1) {
    *talkType = TT_MACRO_CHECKER_MAP;
    out[0] = tokenizer[1];
    offset = -1;
  } else if (tokenizer[0] == "/ProbabilityTest" || tokenizer[0] == "/확률테스트") {
    *talkType = TT_PROBABILITY_TEST;
    offset = -1;
  } else {
    *talkType = this->GetCommandId(tokenizer[0].c_str());
    offset = -1;
  }

  if (offset != -1 && *talkType != TT_NORMAL) {
    while (text[offset] == ' ') {
      ++offset;
    }
  }

  return offset;
}
// OFFSET: 0x00DDF890
// FUNCTION: fn_23426
int CSession::GetNumSellItems() const {
  return static_cast<int>(this->m_sellItems.size());
}

// OFFSET: 0x00DDFA50
// FUNCTION: fn_23442
ITEM_INFO CSession::GetItemSlot(int index) const {
  return this->m_itemSlots[index];
}

// OFFSET: 0x00DDF940
// FUNCTION: fn_52381
int CSession::ItemSlotCount() const {
  int count = 0;
  for (int index = 0; index < 10; ++index) {
    if (this->m_itemSlots[index].quantity != 0) {
      ++count;
    }
  }
  return count;
}

// OFFSET: 0x00DDFAC0
// FUNCTION: fn_23443
ITEM_INFO CSession::GetAlternateEquippedItemAt(int index) const {
  if (index == 15) {
    return ITEM_INFO(0);
  }

  if (index >= 0 && index < 10) {
    return this->alternateEquippedItems[index];
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DDFD00
// FUNCTION: fn_52039
unsigned char CSession::IsUniqueShopItem(const ITEM_INFO& item) const {
  for (auto it = this->m_shopItems.begin(); it != this->m_shopItems.end(); ++it) {
    if (it->itemIndex == item.itemIndex) {
      return it->uniqueItem;
    }
  }

  return false;
}

// OFFSET: 0x00DDFD30
// FUNCTION: fn_23445
int CSession::GetShopItemNumByItemId(const ITEM_INFO& item) const {
  for (std::list<ITEM_INFO>::const_iterator it = this->m_shopItems.begin(); it != this->m_shopItems.end(); ++it) {
    const int itemId = std::atoi(it->itemId.c_str());
    if (itemId == std::atoi(item.itemId.c_str())) {
      return it->quantity;
    }
  }

  return 0;
}

// OFFSET: 0x00DDFDB0
// FUNCTION: fn_23446
int CSession::GetShopItemNumOf(const ITEM_INFO& item) const {
  for (auto it = this->m_shopItems.begin(); it != this->m_shopItems.end(); ++it) {
    if (it->itemIndex == item.itemIndex) {
      return it->quantity;
    }
  }

  return 0;
}

// OFFSET: 0x00DDFDE0
// FUNCTION: fn_23447
std::uint16_t CSession::GetShopItemPriceFactorByItemId(const ITEM_INFO& item) const {
  for (std::list<ITEM_INFO>::const_iterator it = this->m_shopItems.begin(); it != this->m_shopItems.end(); ++it) {
    const int itemId = std::atoi(it->itemId.c_str());
    if (itemId == std::atoi(item.itemId.c_str())) {
      return it->priceFactor;
    }
  }

  return 0;
}

// OFFSET: 0x00DDFE60
// FUNCTION: fn_23448
std::uint16_t CSession::GetShopItemPriceFactor(const ITEM_INFO& item) const {
  for (auto it = this->m_shopItems.begin(); it != this->m_shopItems.end(); ++it) {
    if (it->itemIndex == item.itemIndex) {
      return it->priceFactor;
    }
  }

  return 0;
}

// OFFSET: 0x00DDFE90
// FUNCTION: fn_23449
std::uint16_t CSession::SumPurchasePriceFactorByItemId() const {
  std::uint16_t total = 0;
  for (std::list<ITEM_INFO>::const_iterator it = this->m_purchaseItems.begin(); it != this->m_purchaseItems.end(); ++it) {
    total += it->quantity * this->GetShopItemPriceFactorByItemId(*it);
  }

  return total;
}

// OFFSET: 0x00DDFF60
// FUNCTION: fn_23450
std::uint16_t CSession::SumPurchasePriceFactor() const {
  std::uint16_t total = 0;
  for (auto it = this->m_purchaseItems.begin(); it != this->m_purchaseItems.end(); ++it) {
    total += it->quantity * this->GetShopItemPriceFactor(*it);
  }

  return total;
}

// OFFSET: 0x00DE0620
// FUNCTION: fn_23456
ITEM_INFO CSession::GetPurchaseItemInfoByItemId(const char* itemId) const {
  for (std::list<ITEM_INFO>::const_iterator it = this->m_purchaseItems.begin(); it != this->m_purchaseItems.end(); ++it) {
    if (it->itemId == itemId) {
      return *it;
    }
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DE06E0
// FUNCTION: fn_23457
ITEM_INFO CSession::GetPurchaseItemInfoBySequence(int index) const {
  std::list<ITEM_INFO>::const_iterator it = this->m_purchaseItems.begin();
  int position = 0;
  while (it != this->m_purchaseItems.end()) {
    if (position == index) {
      return *it;
    }
    ++position;
    ++it;
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DE0770
// FUNCTION: fn_23458
int CSession::GetPurchaseItemNumByItemId(const char* itemId) const {
  for (auto it = this->m_purchaseItems.begin(); it != this->m_purchaseItems.end(); ++it) {
    const ITEM_INFO& item = *it;
    if (item.itemId == itemId) {
      return item.quantity;
    }
  }

  return 0;
}

// OFFSET: 0x00DE07D0
// FUNCTION: fn_23459
int CSession::GetPurchaseItemNum(std::uint32_t id) const {
  for (const ITEM_INFO& item : this->m_purchaseItems) {
    if (item.itemIndex == id) {
      return item.quantity;
    }
  }

  return 0;
}

// OFFSET: 0x00DE0800
// FUNCTION: fn_23460
int CSession::GetPurchaseItemTotalPrice() const {
  int total = 0;
  for (auto item = this->m_purchaseItems.begin(); item != this->m_purchaseItems.end(); ++item) {
    total += item->realPrice * item->quantity;
  }

  return total;
}

// OFFSET: 0x00DE08E0
// FUNCTION: fn_23462
const char* CSession::GetMonsterRmaName(int job) const {
  return "캐릭터\\칼질몬스터.rma";
}

// OFFSET: 0x00DE08F0
// FUNCTION: fn_23463
ITEM_INFO CSession::FindStorageItem(std::uint32_t id) const {
  for (auto item = this->m_storageItems.begin(); item != this->m_storageItems.end(); ++item) {
    if (item->itemIndex == id) {
      return *item;
    }
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DE0980
// FUNCTION: fn_23464
ITEM_INFO CSession::GetStorageItemInfoBySequence(int index) const {
  if (this->m_storageItems.empty()) {
    return ITEM_INFO(0);
  }

  std::list<ITEM_INFO>::const_iterator it = this->m_storageItems.begin();
  int position = 0;
  while (it != this->m_storageItems.end()) {
    if (position == index) {
      return *it;
    }
    ++position;
    ++it;
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DE0A20
// FUNCTION: fn_23465
int CSession::GetStorageItemNum(std::uint32_t id) const {
  for (const ITEM_INFO& item : this->m_storageItems) {
    if (item.itemIndex == id) {
      return item.quantity;
    }
  }

  return 0;
}

// OFFSET: 0x00DE0D30
// FUNCTION: fn_23470
ITEM_INFO CSession::GetShopItemInfoBySequence(int index) const {
  if (this->m_shopItems.empty()) {
    return ITEM_INFO(0);
  }

  std::list<ITEM_INFO>::const_iterator it = this->m_shopItems.begin();
  int position = 0;
  while (it != this->m_shopItems.end()) {
    if (position == index) {
      return *it;
    }
    ++position;
    ++it;
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DE0DD0
// FUNCTION: fn_23471
int CSession::GetShopItemNum(std::uint32_t id) const {
  for (const ITEM_INFO& item : this->m_shopItems) {
    if (item.itemIndex == id) {
      return item.quantity;
    }
  }

  return 0;
}

// OFFSET: 0x00DE0E00
// FUNCTION: fn_23472
const char* CSession::GetHotkeyDescription(int index) const {
  return this->m_hotkeyDescriptions[index].c_str();
}

// OFFSET: 0x00DE0E20
// FUNCTION: fn_23473
void CSession::ItemBitmapPath(const char* name, char* output) {
  std::sprintf(output, "유저인터페이스\\item\\%s.bmp", name);
}

// OFFSET: 0x00DE0EB0
// FUNCTION: fn_23475
ITEM_INFO CSession::FindCartItem(std::uint32_t id) const {
  for (auto item = this->m_cartItems.begin(); item != this->m_cartItems.end(); ++item) {
    if (item->itemIndex == id) {
      return *item;
    }
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DE0F40
// FUNCTION: fn_23476
ITEM_INFO CSession::GetCartItemInfoBySequence(int index) const {
  if (this->m_cartItems.empty()) {
    return ITEM_INFO(0);
  }

  std::list<ITEM_INFO>::const_iterator it = this->m_cartItems.begin();
  int position = 0;
  while (it != this->m_cartItems.end()) {
    if (position == index) {
      return *it;
    }
    ++position;
    ++it;
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00DE0FE0
// FUNCTION: fn_23477
int CSession::GetCartItemNum(std::uint32_t id) const {
  for (const ITEM_INFO& item : this->m_cartItems) {
    if (item.itemIndex == id) {
      return item.quantity;
    }
  }

  return 0;
}

// OFFSET: 0x00DDB540
// FUNCTION: fn_23353
BOOL CSession::RemoveFriendByCharacterId(std::uint32_t characterId) {
  using FriendList = std::list<MessengerMember>;
  for (FriendList::iterator it = this->m_friends.begin(); it != this->m_friends.end(); ++it) {
    if (it->characterId == characterId) {
      FriendList::iterator (FriendList::*erase)(FriendList::const_iterator) = &FriendList::erase;
      (this->m_friends.*erase)(it);
      return 1;
    }
  }

  return 0;
}

// OFFSET: 0x00DF9F10
// FUNCTION: fn_23568
int CSession::IsGuildMemberAccount(std::uint32_t accountId) const {
  std::list<GuildInfo::Member> members;
  members = g_guildInfo.m_members;
  for (const GuildInfo::Member& member : members) {
    if (static_cast<std::uint32_t>(member.accountId) == accountId) {
      return 1;
    }
  }

  return 0;
}

// OFFSET: 0x00DFA030
// FUNCTION: fn_23569
int CSession::IsGuildMemberCharacter(std::uint32_t characterId) const {
  std::list<GuildInfo::Member> members;
  members = g_guildInfo.m_members;
  for (const GuildInfo::Member& member : members) {
    if (static_cast<std::uint32_t>(member.characterId) == characterId) {
      return 1;
    }
  }

  return 0;
}

// OFFSET: 0x00DFA150
// FUNCTION: fn_23570
bool CSession::IsGuildMemberCharacter(int characterId, char* name) const {
  return false;
}

// OFFSET: 0x00DF9D90
// FUNCTION: fn_23567
int CSession::IsGuildMemberName(const char* name) const {
  std::list<GuildInfo::Member> members;
  members = g_guildInfo.m_members;
  for (const GuildInfo::Member& member : members) {
    if (member.name == name) {
      return 1;
    }
  }

  if (std::strcmp(g_guildInfo.masterName.c_str(), name) == 0) {
    return 1;
  }

  return 0;
}

// OFFSET: 0x00DFA160
// FUNCTION: fn_23571
bool CSession::IsIndoorMapName(const char* name) const {
  std::string value(name);
  const std::size_t position = value.rfind("@");
  if (position != std::string::npos && position >= 4) {
    value.erase(position - 4, 3);
  }

  auto found = std::lower_bound(this->m_indoorRswNames.begin(), this->m_indoorRswNames.end(), value.c_str(), [](const char* left, const char* right) {
    return std::strcmp(left, right) < 0;
  });
  return found != this->m_indoorRswNames.end() && std::strcmp(*found, value.c_str()) == 0;
}

// OFFSET: 0x00DDAD90
// FUNCTION: fn_52126
int CSession::UnscrambleValue(int value, int key) {
  int result = value;
  for (int round = key % 6 * 2 + 1; round >= 0; --round) {
    result = result ^ (((key & 0xF0000000) >> (round % 28 + 1)) + ((key & 0xF0000) >> (round % 16 + 1)) + ((key & 0xF000) << (round % 16 + 1)) +
             ((key & 0xF) << (round % 28 + 1)) + ((key & 0xF00000) >> (round % 20 + 1)) + ((key & 0xF00) << (round % 20 + 1)) +
             ((key & 0xF0) << (round % 24 + 1)) + ((key & 0xF000000) >> (round % 24 + 1)));
    result = ((result & 0xFF00) << 8) + ((result & 0xFF) << 8) + ((result & 0xFF0000) << 8) + ((result & 0xFF000000) >> 24);
  }

  return result;
}

// OFFSET: 0x00DDB660
// FUNCTION: fn_51675
int CSession::ScrambleValue(int value, int key) {
  const int rounds = key % 6 * 2 + 2;
  int result = value;
  for (int round = 0; round < rounds; ++round) {
    const unsigned int mask = ((key & 0xF0000000) >> (round % 28 + 1)) + ((key & 0xF0000) >> (round % 16 + 1)) + ((key & 0xF000) << (round % 16 + 1)) +
                              ((key & 0xF) << (round % 28 + 1)) + ((key & 0xF00000) >> (round % 20 + 1)) + ((key & 0xF00) << (round % 20 + 1)) +
                              ((key & 0xF0) << (round % 24 + 1)) + ((key & 0xF000000) >> (round % 24 + 1));
    result = (((result & 0xFF00) >> 8) + ((result & 0xFF000000) >> 8) + ((result & 0xFF0000) >> 8) + ((result & 0xFF) << 24)) ^ mask;
  }

  return result;
}

// OFFSET: 0x00DDAF00
// FUNCTION: fn_52124
int CSession::DecodeDigits(const std::string& text) {
  std::string value = text;
  value.erase(value.size() - 4, 1);

  std::map<char, char> digits;
  digits['0'] = '4';
  digits['1'] = '5';
  digits['2'] = '6';
  digits['3'] = '0';
  digits['4'] = '7';
  digits['5'] = '9';
  digits['6'] = '2';
  digits['7'] = '3';
  digits['8'] = '1';
  digits['9'] = '8';
  std::transform(value.begin(), value.end(), value.begin(), [&](char digit) { return digits[digit]; });

  return std::atoi(value.c_str());
}

// OFFSET: 0x00DDB580
// FUNCTION: fn_23354
void CSession::RemovePartyMemberByName(const char* name) {
  using PartyList = std::list<MessengerMember>;
  for (PartyList::iterator it = this->m_partyMembers.begin(); it != this->m_partyMembers.end(); ++it) {
    if (it->name != name) {
      continue;
    }

    CGameMode* mode = g_modeMgr.GetGameMode();
    if (mode == nullptr) {
      return;
    }

    CRenderObject* actor = mode->scene->GetGameActorByAidIncludeMe(it->accountId);
    if (actor != nullptr && static_cast<EffectActor*>(actor)->HasId(EF_PARTY) == true) {
      actor->SendMsg(nullptr, AM_DELETE_EFFECT, EF_PARTY, 0, 0, 0, 0, 0);
    }

    PartyList::iterator (PartyList::*erase)(PartyList::const_iterator) = &PartyList::erase;
    (this->m_partyMembers.*erase)(it);
    return;
  }
}

namespace {
#pragma pack(push, 1)
  struct PACKET_CZ_USE_SKILL_END {
    /* 0000 */ std::int16_t packetType;
    /* 0002 */ std::uint16_t skillId;
  };
#pragma pack(pop)
}

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(PACKET_CZ_USE_SKILL_END) == 4);
#endif

// OFFSET: 0x00E2ED90
// FUNCTION: fn_24151
void CSession::AddPendingActorName(std::uint32_t id) {
  this->pendingActorNames.ids.insert(static_cast<std::uint32_t>(id));
}

// OFFSET: 0x00E2F3B0
// FUNCTION: fn_24153
void CSession::EndSkillOption() {
  if (static_cast<int>(this->m_options.Get(2)) != 0) {
    this->automaticSkillHotkey = 0;
    PACKET_CZ_USE_SKILL_END packet;
    packet.packetType = ID_CZ_USE_SKILL_END;
    packet.skillId = GC_ROLLINGCUTTER;
    GetRagConnection().Send(sizeof(packet), &packet);
    this->m_options.m_values[2] = 0;
  }
}

// OFFSET: 0x00E2F520
// FUNCTION: fn_24154
void CSession::ClearNormalItemSlots() {
  std::memset(this->m_normalItemSlots, 0, sizeof(this->m_normalItemSlots));
}

// OFFSET: 0x00E2F540
// FUNCTION: fn_24155
void CSession::ResetSwapEquippedItems() {
  for (int index = 0; index < 10; ++index) {
    this->swapEquippedItems[index].Reset();
  }

  RefreshItemWindows(&g_windowMgr);
}

// OFFSET: 0x00E2F570
// FUNCTION: fn_24156
void CSession::ResetSwapCostumeItems() {
  for (int index = 0; index < 10; ++index) {
    this->swapCostumeItems[index].Reset();
  }

  RefreshItemWindows(&g_windowMgr);
}

// OFFSET: 0x00E2F5A0
// FUNCTION: fn_24157
bool CSession::IsPartyRecommendTarget(std::uint32_t aid) {
  if (g_session.m_level < 70 || g_session.IsBabyJob(g_session.GetDisplayJob()) == true || g_session.adoptionSkillAvailable == 0) {
    return false;
  }

  CGameActor* actor = g_session.FindGameActor(aid);
  if (!actor) {
    return false;
  }

  const std::string name = g_modeMgr.GetGameMode()->ActorName(aid);
  if (g_session.PartyByName(name.c_str()).valid == 0) {
    return false;
  }

  return 50 >= actor->characterLevel && g_session.IsBabyJob(aid) != true && static_cast<unsigned>(aid - JT_NOVICE_H) > 20;
}

// OFFSET: 0x00E2F710
// FUNCTION: fn_24158
int CSession::GetBodyStyle(int job, int style, int renderJob) {
  int bodyStyle = style;
  if (style < 2 && static_cast<unsigned>(renderJob - JT_RUNE_KNIGHT_2ND) > JT_SECOND_JOB_END - JT_RUNE_KNIGHT_2ND - 1) {
    if (job >= JT_NOVICE_H && job <= JT_CHICKEN2_H) {
      bodyStyle = job >= JT_NOVICE_H && job <= JT_THIEF_H;
    } else {
      const int bodyJob = g_session.GetBodyStyleJob(job);
      bodyStyle = bodyJob >= JT_NOVICE_H && bodyJob <= JT_THIEF_H;
    }
  }
  return bodyStyle;
}

// INLINED
static void AppendSerialized(std::vector<unsigned char>& records, const std::vector<unsigned char>& record) {
  records.insert(records.end(), record.begin(), record.end());
}

// OFFSET: 0x00E2F920
// FUNCTION: fn_24160
std::vector<unsigned char> SerializeItems(const std::list<ITEM_INFO>& items) {
  std::vector<unsigned char> result;

  for (std::list<ITEM_INFO>::const_iterator it = items.begin(); it != items.end(); ++it) {
    AppendSerialized(result, it->Serialize());
  }

  return result;
}

// OFFSET: 0x00E2F9E0
// FUNCTION: fn_24161
int CSession::GetSessionIndex() const {
  return this->sessionIndex;
}

// OFFSET: 0x00DFF060
// FUNCTION: fn_23606
void CSession::RefreshMessengerGroupWindow() {
  if (UIWindow* window = g_windowMgr.messengerGroupWnd) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00DFF080
// FUNCTION: fn_23607
void CSession::RefreshItem1740Window() {
  if (UIWindow* window = static_cast<UIWindow*>(g_windowMgr.merchantItemWnd)) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00DFF0A0
// FUNCTION: fn_23608
void CSession::RefreshItem1750Window(int type) {
  UIWindow* window;
  if (type == MERCHANT_MIRROR_BUYING) {
    window = g_windowMgr.buyingShopMirrorItemWnd;
  } else {
    window = type == MERCHANT_MIRROR_PURCHASE ? g_windowMgr.purchaseMirrorItemWnd : g_windowMgr.merchantMirrorItemWnd;
  }

  if (window) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00DFF120
// FUNCTION: fn_23610
void CSession::UpdateMonsterInfoEnabled(int enabled) {
  this->monsterInfoEnabled = g_serviceOptions.Get(enabled ? 45 : 46);
}

// OFFSET: 0x00DFF150
// FUNCTION: fn_23611
void __fastcall RefreshPartyWindows(CSession*) {
  if (UIWindow* window = g_windowMgr.messengerGroupWnd) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
  g_windowMgr.RebuildMiniPartyWindows();
}

// OFFSET: 0x00DFF180
// FUNCTION: fn_23612
void CSession::RefreshItem1738Window() {
  if (UIWindow* window = g_windowMgr.itemStoreWnd) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00DFF1A0
// FUNCTION: fn_23613
void CSession::EraseMiniPartyRecord(int id) {
  for (auto it = this->miniPartyRecords.begin(); it != this->miniPartyRecords.end(); ++it) {
    if (id == it->id) {
      this->miniPartyRecords.erase(it);
      return;
    }
  }
}

// OFFSET: 0x00DFF250
// FUNCTION: fn_23615
void CSession::IgnoreText(std::string text) {
  std::string ignored;
}

// OFFSET: 0x00DFF2A0
// FUNCTION: fn_23616
void CSession::SaveMiniPartyInfo() {
  std::string text("");
  for (auto it = this->miniPartyRecords.begin(); it != this->miniPartyRecords.end(); ++it) {
    char line[512];
    std::memset(line, 0, sizeof(line));
    sprintf_s(line, "{%s,%d,%d,%d}\n", g_session.DecodePlayerName(), it->active, it->id, it->cell);
    text += line;
  }

  FILE* file = std::fopen("savedata\\MiniPartyInfo.lua", "w");
  if (file) {
    std::fprintf(file, text.c_str());
    std::fclose(file);
  }
}

// OFFSET: 0x00DFF480
// FUNCTION: fn_23617
void CSession::SetItem1768Quantity(int index, int quantity) {
  int position = 0;
  for (ITEM_INFO& item : this->m_merchantPurchaseSavedItems) {
    if (position == index) {
      item.quantity = quantity;
      return;
    }
    ++position;
  }
}

// OFFSET: 0x00DFF4B0
// FUNCTION: fn_23618
void CSession::SetReplayPacketMode(int value) {
  this->cartType = value;
  if (UIWindow* window = g_windowMgr.equipWnd) {
    window->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00DFF4E0
// FUNCTION: fn_23619
void CSession::UpdateFriendName(std::uint32_t characterId, const char* name) {
  for (auto it = this->m_friends.begin(); it != this->m_friends.end(); ++it) {
    if (it->characterId == characterId) {
      if (std::strlen(name) == 0) {
        g_modeMgr.currentMode->SendMsg(MM_DELETE_FRIEND, it->accountId, it->characterId, 0, 0);
        this->m_friends.erase(it);
      } else {
        it->name = name;
      }
      break;
    }
  }

  if (UIWindow* window = g_windowMgr.LookupWindow(WID_MESSENGERGROUPWND)) {
    window->Invalidate();
  }
}

// OFFSET: 0x00DFF830
// FUNCTION: fn_23621
void CSession::SetCostumeItem(unsigned int index, const ITEM_INFO& item) {
  if (index <= 9) {
    this->costumeItems[index] = item;
    EquipmentProperties::CEquipmentPropertiesMgr::GetInstance()->RefreshWearable(item.wearLocation);
  }
}

// OFFSET: 0x00DFF870
// FUNCTION: fn_23622
void CSession::SetNavigationPlayerMap(const char* name) {
  if (name) {
    StringFormat(this->m_navigationPlayerMap, 20, _TRUNCATE, name);
  } else {
    this->m_navigationPlayerMap[0] = '\0';
  }
}

// OFFSET: 0x00DFF8A0
// FUNCTION: fn_23623
void SetMemberFlags(std::uint32_t* flags) {
  *flags |= 0x40;
}

// OFFSET: 0x00DFF8B0
// FUNCTION: fn_23624
void CSession::SetEquippedArrowIndex(std::uint32_t value) {
  this->equippedArrowIndex = value;
  this->InvalidateWindowFrames();
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (!mode) {
    return;
  }

  std::vector<ActiveSkillEffect>::iterator it = std::find_if(g_activeSkillEffects.begin(), g_activeSkillEffects.end(), [](const ActiveSkillEffect& effect) {
    return effect.id == EFST_CLIENT_ONLY_EQUIP_ARROW;
  });

  if (it == g_activeSkillEffects.end()) {
    if (value) {
      ActiveSkillEffect effect;
      effect.id = EFST_CLIENT_ONLY_EQUIP_ARROW;
      g_activeSkillEffects.push_back(effect);
    }
  } else if (!value) {
    g_activeSkillEffects.erase(it);
  }

  if (mode->scene && mode->scene->player && mode->scene->player->skillEffect) {
    mode->scene->player->skillEffect->SendMsg(nullptr, AM_SETCOUNT, 1, 0, 0);
  }
}

// OFFSET: 0x00DFF9C0
// FUNCTION: fn_23625
void CSession::SetEquippedItem(unsigned int index, const ITEM_INFO& item) {
  if (index <= 9) {
    this->equippedItems[index] = item;
    EquipmentProperties::CEquipmentPropertiesMgr::GetInstance()->RefreshWearable(item.wearLocation);
  }
}

// OFFSET: 0x00DFFA00
// FUNCTION: fn_23626
int CSession::SetFriendOffline(std::uint32_t accountId, std::uint32_t characterId, unsigned char offline) {
  for (MessengerMember& member : this->m_friends) {
    if (member.accountId == accountId && member.characterId == characterId) {
      member.offline = offline;
      if (g_serviceOptions.Get(TT_LOGINOUT_ON_OFF)) {
        if (member.name.empty() && g_modeMgr.GetGameMode()) {
          member.name.assign(LookupPlayerName(member.characterId));
        }

        char message[256];
        if (member.offline == 0) {
          std::sprintf(message, LookupMessage(MSI_LOGIN_FRIEND), member.name.c_str());
        } else {
          std::sprintf(message, LookupMessage(MSI_LOGOUT_FRIEND), member.name.c_str());
        }
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 0xFFFF00, 0, 0, 0);
      }
      return 1;
    }
  }

  return 0;
}

// OFFSET: 0x00DFFB40
// FUNCTION: fn_48660
void CSession::SetExtendedSkillLevel(int skillId, int level) {
  skillId -= 10000;
  if (skillId > -1) {
    this->extendedSkillLevels[skillId] = level;
  }
}

// OFFSET: 0x00DFFB70
// FUNCTION: fn_23627
void CSession::SetHomunSkillLevel(int skillId, int level) {
  skillId -= 8000;
  if (skillId > -1) {
    this->m_homunSkillLevels[skillId] = level;
  }
}

// OFFSET: 0x00DFFBA0
// FUNCTION: fn_23628
void CSession::UpdateInventoryItem(const ITEM_INFO& item, unsigned char refresh) {
  auto it = this->m_inventoryItems.begin();
  while (it != this->m_inventoryItems.end() && it->itemIndex != item.itemIndex) {
    ++it;
  }

  if (it == this->m_inventoryItems.end()) {
    this->m_inventoryItems.push_back(item);
    if (refresh) {
      RefreshItemWindows(&g_windowMgr);
    }
    return;
  }

  if (item.quantity == 0) {
    this->m_inventoryItems.erase(it);
  } else {
    *it = item;
  }

  if (refresh) {
    RefreshItemWindows(&g_windowMgr);
  }
}

// OFFSET: 0x00DFFC10
// FUNCTION: fn_23629
void CSession::SetMercSkillLevel(int skillId, int level) {
  skillId -= 8200;
  if (skillId > -1) {
    this->m_mercSkillLevels[skillId] = level;
  }
}

// OFFSET: 0x00DFFC40
// FUNCTION: fn_23630
void CSession::SetMerchantPurchaseSavedPrice(int index, std::uint32_t value) {
  int position = 0;
  for (ITEM_INFO& item : this->m_merchantPurchaseSavedItems) {
    if (position == index) {
      item.price = value;
      item.realPrice = value;
      return;
    }
    ++position;
  }
}

// OFFSET: 0x00DFFC80
// FUNCTION: fn_23631
void CSession::AddMiniPartyRecord(int id, std::uint32_t value) {
  SessionRecord0734 record;
  record.active = 1;
  record.id = id;
  record.cell = value;
  this->miniPartyRecords.push_back(record);
}

// OFFSET: 0x00DFFCB0
// FUNCTION: fn_23632
void CSession::SetExchangeMoney(int value) {
  this->exchangeMoney = value;
  if (UIWindow* window = g_windowMgr.LookupWindow(WID_EXCHANGEUI)) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00DFFD20
// FUNCTION: fn_23634
void CSession::SetOtherExchangeMoney(int value) {
  this->otherExchangeMoney = value;
  if (UIWindow* window = g_windowMgr.LookupWindow(WID_EXCHANGEUI)) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00DFFD60
// FUNCTION: fn_51078
void CSession::SetPlayerInfo(int job, int flag, const char* playerNameKey, int moveSpeed) {
  this->m_job = job;
  switch (job) {
  case JT_CHICKEN2:
    this->m_job = JT_CRUSADER;
    break;
  case JT_CHICKEN:
    this->m_job = JT_KNIGHT;
    break;
  case JT_CHICKEN_H:
    this->m_job = JT_KNIGHT_H;
    break;
  case JT_CHICKEN_B:
    this->m_job = JT_KNIGHT_B;
    break;
  case JT_STAR2:
    this->m_job = JT_STAR;
    break;
  case JT_CHICKEN2_H:
    this->m_job = JT_CRUSADER_H;
    break;
  case JT_CHICKEN2_B:
    this->m_job = JT_CRUSADER_B;
    break;
  case JT_ROYAL_CHICKEN_H:
    this->m_job = JT_ROYAL_GUARD_H;
    break;
  case JT_ROYAL_CHICKEN_B:
    this->m_job = JT_ROYAL_GUARD_B;
    break;
  case JT_ROYAL_CHICKEN:
    this->m_job = JT_ROYAL_GUARD;
    break;
  case JT_RUNE_CHICKEN_B:
    this->m_job = JT_RUNE_KNIGHT_B;
    break;
  case JT_RUNE_CHICKEN:
  case JT_RUNE_CHICKEN2:
  case JT_RUNE_CHICKEN3:
  case JT_RUNE_CHICKEN4:
  case JT_RUNE_CHICKEN5:
    this->m_job = JT_RUNE_KNIGHT;
    break;
  case JT_RUNE_CHICKEN_H:
  case JT_RUNE_CHICKEN2_H:
  case JT_RUNE_CHICKEN3_H:
  case JT_RUNE_CHICKEN4_H:
  case JT_RUNE_CHICKEN5_H:
    this->m_job = JT_RUNE_KNIGHT_H;
    break;
  case JT_WOLF_RANGER:
    this->m_job = JT_RANGER;
    break;
  case JT_WOLF_RANGER_H:
    this->m_job = JT_RANGER_H;
    break;
  case JT_WOLF_RANGER_B:
    this->m_job = JT_RANGER_B;
    break;
  case JT_MADOGEAR:
    this->m_job = JT_MECHANIC;
    break;
  case JT_MADOGEAR_H:
    this->m_job = JT_MECHANIC_H;
    break;
  case JT_MADOGEAR_B:
    this->m_job = JT_MECHANIC_B;
    break;
  case JT_STAR2_B:
    this->m_job = JT_STAR_B;
    break;
  case JT_STAR2_EMPEROR_B:
    this->m_job = JT_STAR_EMPEROR_B;
    break;
  case JT_WOLF_WINDHAWK:
    this->m_job = JT_WINDHAWK;
    break;
  case JT_MEISTER_MADOGEAR:
    this->m_job = JT_MEISTER;
    break;
  case JT_DRAGON_KNIGHT_CHICKEN:
    this->m_job = JT_DRAGON_KNIGHT;
    break;
  case JT_IMPERIAL_GUARD_CHICKEN:
    this->m_job = JT_IMPERIAL_GUARD;
    break;
  case JT_SKY_EMPEROR2:
    this->m_job = JT_SKY_EMPEROR;
    break;
  }

  this->SetFlag(flag);
  this->m_moveSpeed = moveSpeed;
  std::strcpy(reinterpret_cast<char*>(this->m_playerNameKey), playerNameKey);
}

// OFFSET: 0x00E000D0
// FUNCTION: fn_23635
void CSession::SetPlayerPosition(int x, int y, int direction) {
  this->m_playerDir = direction;
  this->m_playerX = x;
  this->m_playerY = y;
}

// OFFSET: 0x00E00100
// FUNCTION: fn_23636
void CSession::SetRecord0734Value(int id, std::uint32_t value) {
  for (SessionRecord0734& record : this->miniPartyRecords) {
    if (id == record.id) {
      record.cell = value;
      return;
    }
  }
}

// OFFSET: 0x00E31B20
// FUNCTION: fn_24174
ITEM_INFO CSession::GetSwapEquippedItem(int index) const {
  if (index == 15) {
    return ITEM_INFO(0);
  }

  if (static_cast<unsigned int>(index) <= 9) {
    return this->swapEquippedItems[index];
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00E31BB0
// FUNCTION: fn_24175
ITEM_INFO CSession::GetSwapCostumeItem(int index) const {
  if (index == 15) {
    return this->LookupClientItemByIdentity(this->swapArrowIndex);
  }

  if (static_cast<unsigned int>(index) <= 9) {
    return this->swapCostumeItems[index];
  }

  return ITEM_INFO(0);
}

// OFFSET: 0x00E31C60
// FUNCTION: fn_45612
int CSession::GetWeightPercent() const {
  if (this->m_weight > 0 && this->m_maxWeight > 0) {
    return this->m_weight * 100 / this->m_maxWeight;
  }
  return 0;
}

// OFFSET: 0x00E31C80
// FUNCTION: fn_45613
ITEM_INFO CSession::GetCardItemAt(std::size_t index) const {
  if (this->m_cardItems.empty()) {
    return ITEM_INFO(0);
  }
  if (this->m_cardItems.size() <= index) {
    return ITEM_INFO(0);
  }
  return this->m_cardItems[index];
}

// OFFSET: 0x00E31DE0
// FUNCTION: fn_24177
bool CSession::IsRequestReady(int requestId) {
  std::list<ShortcutCooldownRecord>::iterator it = std::find_if(this->m_requestTimers.begin(), this->m_requestTimers.end(), [requestId](const ShortcutCooldownRecord& record) {
      return requestId == record.id || record.id == 0x241;
    });
  if (it != this->m_requestTimers.end() && it->end - 100 > timeGetTime()) {
    return false;
  }
  return true;
}

// OFFSET: 0x00DF9400
// FUNCTION: fn_23514
void CSession::RefreshHpSpWindows() {
  if (!g_modeMgr.GetGameMode()) {
    return;
  }

  if (g_windowMgr.basicInfoWnd) {
    if (this->maxHp < this->hp || this->m_maxSp < this->m_sp) {
      return;
    }

    static_cast<UIWindow*>(g_windowMgr.basicInfoWnd)->Invalidate();
    static_cast<UIWindow*>(g_windowMgr.basicInfoWnd)->InvalidateChildren();
  }

  g_modeMgr.GetGameMode()->NotifyItemBounds();
}

// OFFSET: 0x00DD80A0
// FUNCTION: fn_23304
__declspec(noinline) void CSession::UpdateRandomStats() {
  if (g_resetMessengerRandomStats != 0) {
    g_resetMessengerRandomStats = 0;
    this->randomStatIndexC = std::ranges::max(std::rand() % 12, 0);
    this->randomStatIndexB = std::ranges::max(std::rand() % 12, 0);
    this->randomStatIndexE = std::ranges::max(std::rand() % 12, 0);
    this->randomStatIndexA = std::ranges::max(std::rand() % 12, 0);
    this->randomStatIndexD = std::ranges::max(std::rand() % 12, 0);
  }

  const int bound70 = this->m_sp;
  const int bound74 = this->m_maxSp;
  const int bound68 = this->hp;
  const int bound6C = this->maxHp;
  this->randomStatIndexC = std::ranges::max(std::rand() % 12, 0);
  this->randomStatIndexA = std::ranges::max(std::rand() % 12, 0);
  this->randomStatIndexD = std::ranges::max(std::rand() % 12, 0);
  this->randomStatIndexB = std::ranges::max(std::rand() % 12, 0);
  this->randomStatIndexE = std::ranges::max(std::rand() % 12, 0);
  for (int index = 0; index < 12; ++index) {
    this->randomStatValues[index] = std::ranges::max(std::rand() % -1, 0);
  }

  if (this->hp != bound68) {
    this->hp = bound68;
    this->RefreshHpSpWindows();
  }
  if (this->maxHp != bound6C) {
    this->maxHp = bound6C;
    this->RefreshHpSpWindows();
  }
  if (this->m_sp != bound70) {
    this->m_sp = bound70;
    this->RefreshHpSpWindows();
  }
  if (this->m_maxSp != bound74) {
    this->m_maxSp = bound74;
    this->RefreshHpSpWindows();
  }
}

// OFFSET: 0x00DF9460
// FUNCTION: fn_23515
void CSession::RefreshHomunculusInfo() {
  if (g_modeMgr.GetGameMode() && g_windowMgr.homunInfoWnd) {
    g_windowMgr.homunInfoWnd->Invalidate();
    g_windowMgr.homunInfoWnd->InvalidateChildren();
  }
}

// OFFSET: 0x00DF94D0
// FUNCTION: fn_23517
void CSession::RefreshMercenaryInfo() {
  if (g_modeMgr.GetGameMode() && g_windowMgr.mercenaryInfoWnd) {
    g_windowMgr.mercenaryInfoWnd->Invalidate();
    g_windowMgr.mercenaryInfoWnd->InvalidateChildren();
  }
}

// OFFSET: 0x00DF9520
// FUNCTION: fn_23519
bool CSession::IsBlankString(const char* text) const {
  const std::size_t length = std::strlen(text);
  if (length == 0) {
    return true;
  }

  if (text[0] == ' ') {
    return true;
  }

  if (text[length - 1] == ' ') {
    return true;
  }

  return false;
}

// OFFSET: 0x00DF9AA0
// FUNCTION: fn_23561
bool CSession::AreInventoryCategoriesEmpty() const {
  for (int i = 0; i < 11; ++i) {
    if (!this->inventoryCategories[i].empty()) {
      return false;
    }
  }

  return true;
}

// OFFSET: 0x00DFA3C0
// FUNCTION: fn_23573
bool CSession::HasItem1740Number(int value) const {
  std::list<ITEM_INFO>::const_iterator it = std::find_if(this->m_merchantShopItems.begin(), this->m_merchantShopItems.end(), [value](const ITEM_INFO& item) {
    return value == std::atoi(item.itemId.c_str());
  });

  return it != this->m_merchantShopItems.end();
}

// OFFSET: 0x00DFA420
// FUNCTION: fn_23574
bool CSession::HasCharacterName(std::string name) {
  for (std::vector<std::string>::iterator it = this->characterNames.begin(); it != this->characterNames.end(); ++it) {
    if (name == *it) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00DFA4C0
// FUNCTION: fn_23575
bool CSession::IsKnownName(std::string name) const {
  if (name == this->DecodePlayerName()) {
    return true;
  }

  const char* text = name.c_str();
  for (const MessengerMember& member : this->m_friends) {
    if (member.name == text) {
      return true;
    }
  }

  GuildInfo* guildInfo = &g_guildInfo;
  if (guildInfo->GetMemberAccountId(name.c_str()) != -1) {
    return true;
  }

  if (name.find(s_messageEndTag) != std::string::npos) {
    return true;
  }

  return false;
}

// OFFSET: 0x00DFC0B0
// FUNCTION: fn_23593
void CSession::FlagInventoryItem(std::uint32_t id) {
  for (ITEM_INFO& item : this->m_inventoryItems) {
    if (item.itemIndex == id) {
      item.flagged = 1;
      RefreshItemWindows(&g_windowMgr);
      return;
    }
  }
}

// OFFSET: 0x00DFC0F0
// FUNCTION: fn_23594
void CSession::FlagMerchantShopItem(std::uint32_t id) {
  for (ITEM_INFO& item : this->m_merchantShopItems) {
    if (item.itemIndex == id) {
      item.flagged = 1;
      RefreshItemWindows(&g_windowMgr);
      return;
    }
  }
}

// OFFSET: 0x00DFC130
// FUNCTION: fn_23595
void CSession::FlagCartItem(std::uint32_t id) {
  for (ITEM_INFO& item : this->m_cartItems) {
    if (item.itemIndex == id) {
      item.flagged = 1;
      RefreshItemWindows(&g_windowMgr);
      return;
    }
  }
}

// OFFSET: 0x00DFBD10
// FUNCTION: fn_48987
BOOL CSession::IsBuyingStoreItem(int itemId) {
  for (auto it = this->inventoryFilterIds.begin(); it != this->inventoryFilterIds.end(); ++it) {
    if (*it == itemId) {
      return TRUE;
    }
  }

  return FALSE;
}

// OFFSET: 0x00DFC170
// FUNCTION: fn_23596
void CSession::CollectFilteredMerchantMyShopItems() {
  this->m_merchantMyShopItems.erase(this->m_merchantMyShopItems.begin(), this->m_merchantMyShopItems.end());
  const int count = static_cast<int>(this->m_inventoryItems.size());
  for (int i = 0; i < count; ++i) {
    ITEM_INFO item = this->GetInventoryItemAt(i);
    if (item.itemIndex > 0) {
      const int itemId = std::atoi(item.itemId.c_str());
      if (this->IsBuyingStoreItem(itemId)) {
        this->m_merchantMyShopItems.push_back(item);
      }
    }
  }
}

// OFFSET: 0x00DFBD40
// FUNCTION: fn_48988
std::uint32_t CSession::GetMerchantMirrorItemPrice(int itemId) {
  for (auto it = this->m_merchantMirrorItems.begin(); it != this->m_merchantMirrorItems.end(); ++it) {
    if (std::atoi(it->itemId.c_str()) == itemId) {
      return it->price;
    }
  }

  return 0xFFFFFFFF;
}

// OFFSET: 0x00DFC330
// FUNCTION: fn_23597
void CSession::RefreshMerchantMyShopItems() {
  this->CollectFilteredMerchantMyShopItems();
  for (auto it = this->m_merchantMyShopItems.begin(); it != this->m_merchantMyShopItems.end();) {
    const int itemId = std::atoi(it->itemId.c_str());
    const std::uint32_t value = this->GetMerchantMirrorItemPrice(itemId);
    if (value == 0xFFFFFFFF) {
      it = this->m_merchantMyShopItems.erase(it);
    } else {
      const int hasSwapItem = g_session.HasSwapEquipmentItem(it->itemIndex);
      if (hasSwapItem == 1) {
        it = this->m_merchantMyShopItems.erase(it);
      } else {
        it->price = value;
        it->realPrice = value;
        ++it;
      }
    }
  }
}

// OFFSET: 0x00DDD2C0
// FUNCTION: fn_23383
std::uint32_t CSession::GetItemNameColor(const ITEM_INFO& item) const {
  if (item.identified) {
    const std::uint32_t color = ItemCardColor(&item);
    if (color != 0) {
      return color;
    }
    if (item.bindOnEquip == 2) {
      return 0xFFFFFF00;
    }
    return 0xFFFFFFFF;
  }
  return 0xFFAAAAAA;
}

// OFFSET: 0x00E30720
// FUNCTION: fn_24166
int CSession::CountDistinctCostumeItems() const {
  int count = 0;
  std::vector<int> itemIds;
  for (int i = 0; i < 10; ++i) {
    const std::uint32_t itemId = this->costumeItems[i].itemIndex;
    if (itemId != ITEMID_NONE && std::find(itemIds.begin(), itemIds.end(), itemId) == itemIds.end()) {
      itemIds.push_back(itemId);
      ++count;
    }
  }

  return count;
}

// OFFSET: 0x00E30830
// FUNCTION: fn_24167
int CSession::CountDistinctEquippedItems() const {
  int count = 0;
  std::vector<int> itemIds;
  for (int i = 0; i < 10; ++i) {
    const std::uint32_t itemId = this->equippedItems[i].itemIndex;
    if (itemId != ITEMID_NONE && std::find(itemIds.begin(), itemIds.end(), itemId) == itemIds.end()) {
      itemIds.push_back(itemId);
      ++count;
    }
  }

  return count;
}

// OFFSET: 0x00DF9490
// FUNCTION: fn_23516
void CSession::RefreshSkillTree() {
  this->InitializeSkillTree();
  if (g_windowMgr.skillListWnd) {
    g_windowMgr.skillListWnd->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }

  if (g_windowMgr.basicInfoWnd) {
    UIBasicInfoWnd* info = g_windowMgr.basicInfoWnd;
    info->SetHeight(info->geometry.height);
  }
}

// OFFSET: 0x00DF9500
// FUNCTION: fn_23518
void CSession::InvalidateWindowFrames() {
  g_windowMgr.InvalidateFrames();
}

// OFFSET: 0x00DF9510
// FUNCTION: fn_48658
bool CSession::IsPlayerSkillMode() const {
  return this->shapeShift != 0;
}

// OFFSET: 0x00DE3670
// FUNCTION: fn_23480
const char* CSession::GetMonsterW3dName(int job) const {
  return "캐릭터\\mdragon.w3d";
}

// OFFSET: 0x00DE38E0
// FUNCTION: fn_23483
unsigned char CSession::GetShopType(int id) {
  auto it = this->m_shops.find(id);
  if (it != this->m_shops.end()) {
    return it->second.flag;
  }

  return 0;
}

// OFFSET: 0x00DE3930
// FUNCTION: fn_23484
std::pair<int, int> CSession::GetShopEntry(unsigned int index, int key) {
  const unsigned int itemIndex = index;
  auto name = this->m_nameToId.find(std::string(this->m_navigationPlayerMap));
  if (name != this->m_nameToId.end()) {
    auto shop = this->m_shops.find(name->second);
    if (shop != this->m_shops.end() && shop->second.items.size() > itemIndex) {
      std::map<int, std::pair<int, int>>* entries[1] = {&shop->second.items[itemIndex]};
      auto entry = entries[0]->find(key);
      if (entry != entries[0]->end()) {
        return entry->second;
      }
    }
  }

  return std::pair<int, int>(0, 0);
}

enum ControlCharacter : unsigned char {
  CHAR_LAST_C0_CONTROL = 31,
  CHAR_DELETE = 127,
  CP1252_UNDEFINED_81 = 129,
  CP1252_UNDEFINED_8D = 141,
  CP1252_UNDEFINED_8F = 143,
  CP1252_UNDEFINED_90 = 144,
  CP1252_UNDEFINED_9D = 157,
  CHAR_SOFT_HYPHEN = 173,
};

// OFFSET: 0x00DE3CE0
// FUNCTION: fn_23487
bool CSession::HasControlCharacter(std::string text) {
  for (std::string::iterator it = text.begin(); it != text.end(); ++it) {
    const char c = *it;
    if (c >= 0) {
      const unsigned char value = static_cast<unsigned char>(c);
      if (value <= CHAR_LAST_C0_CONTROL || value == CHAR_DELETE || value == CP1252_UNDEFINED_81 || value == CP1252_UNDEFINED_8D ||
          value == CP1252_UNDEFINED_8F || value == CP1252_UNDEFINED_90 || value == CP1252_UNDEFINED_9D || value == CHAR_SOFT_HYPHEN) {
        return true;
      }
    }
  }

  return false;
}

// OFFSET: 0x00DE3D90
// FUNCTION: fn_23488
void CSession::HiFriends(char* text) {
  std::string greeting = "(Hi) ";
  if (text) {
    greeting += text;
  } else {
    greeting += "*^_^*";
  }

  for (auto it = this->m_friends.begin(); it != this->m_friends.end(); ++it) {
    g_windowMgr.chatInputText = greeting.c_str();
    g_modeMgr.currentMode->SendMsg(MM_WHISPERMSG, reinterpret_cast<int>(it->name.c_str()), 0, 0, 0);
    if (++g_pendingWhisperCount > 40) {
      g_pendingWhisperCount = 40;
    }
  }
}

// OFFSET: 0x00DE9430
// FUNCTION: fn_23501
void CSession::LoadMiniPartyInfo() {
  CFile file;
  if (!file.Open("savedata\\MiniPartyInfo.lua", 0, false, false)) {
    return;
  }

  const int size = file.GetSize();
  char* data = new char[size + 1];
  file.Read(data, size);
  data[size] = '\0';
  file.Close();
  enum MiniPartyParseState : int {
    MINI_PARTY_PARSE_ACTIVE = 1,
    MINI_PARTY_PARSE_ID = 2,
    MINI_PARTY_PARSE_CELL = 3,
  };
  int state = MINI_PARTY_PARSE_ACTIVE;
  char name[24] = {0};
  SessionRecord0734 record;
  for (int i = 0; i < size; ++i) {
    record.active = 1;
    switch (data[i]) {
    case ',': {
      if (_mbsstr(reinterpret_cast<const unsigned char*>(name), reinterpret_cast<const unsigned char*>(g_session.DecodePlayerName())) != nullptr) {
        if (state == MINI_PARTY_PARSE_ID) {
          ++i;
          record.id = std::atoi(&data[i]);
          state = MINI_PARTY_PARSE_CELL;
        } else if (state == MINI_PARTY_PARSE_CELL) {
          ++i;
          record.cell = std::atoi(&data[i]);
          state = MINI_PARTY_PARSE_ACTIVE;
        }
      }
      break;
    }
    case '}':
      this->miniPartyRecords.push_back(record);
      break;
    case '{': {
      ++i;
      std::memset(name, 0, sizeof(name) - 1);
      char token[24] = {0};
      int position = 0;
      while (data[i] != ',') {
        token[position] += data[i];
        ++position;
        ++i;
      }
      strcpy_s(name, sizeof(name), token);
      if (state == MINI_PARTY_PARSE_ACTIVE) {
        ++i;
        record.active = std::atoi(&data[i]);
        state = MINI_PARTY_PARSE_ID;
      }
      break;
    }
    case '\n':
    case '\r':
      continue;
    }
  }

  if (data) {
    delete[] data;
  }
}

// OFFSET: 0x00DFD060
// FUNCTION: fn_23603
void CSession::LoadExternalSettings() {
  switch (g_serviceType) {
  case ServiceKorea:
    switch (g_serviceMode) {
    case ServerSakray: {
        const char* fileName = std::strstr(g_session.m_launchServerName, "QmSakray") != nullptr ? "Lua Files\\service_korea\\ExternalSettings_kr_sak_qm" : "Lua Files\\service_korea\\ExternalSettings_kr_sak";
      this->m_hotkeyScript->Load(fileName, true, false);
    } break;
    case ServerLocal:
      this->m_hotkeyScript->Load("Lua Files\\service_korea\\ExternalSettings_kr_indoor", true, false);
      break;
    default:
      if (g_serviceMode == ServerPrimary && std::strstr(g_session.m_launchServerName, "Dev") != nullptr) {
        this->m_hotkeyScript->Load("Lua Files\\service_korea\\ExternalSettings_kr_qm", true, false);
      } else {
        this->m_hotkeyScript->Load("Lua Files\\service_korea\\ExternalSettings_kr", true, false);
      }
      break;
    }
    break;
  case ServiceAmerica:
    switch (g_serviceMode) {
    case ServerSakray:
      this->m_hotkeyScript->Load("Lua Files\\service_usa\\ExternalSettings_usa_sak", true, false);
      break;
    default:
      this->m_hotkeyScript->Load("Lua Files\\service_usa\\ExternalSettings_usa", true, false);
      break;
    }
    break;
  case ServiceJapan:
    switch (g_serviceMode) {
    case ServerSakray:
      this->m_hotkeyScript->Load("Lua Files\\service_japan\\ExternalSettings_jp_sak", true, false);
      break;
    default:
      this->m_hotkeyScript->Load("Lua Files\\service_japan\\ExternalSettings_jp", true, false);
      break;
    }
    break;
  case ServiceChina:
    switch (g_serviceMode) {
    case ServerSakray:
      this->m_hotkeyScript->Load("Lua Files\\service_china\\ExternalSettings_ch_sak", true, false);
      break;
    default:
      this->m_hotkeyScript->Load("Lua Files\\service_china\\ExternalSettings_ch", true, false);
      break;
    }
    break;
  case ServiceTaiwan:
    switch (g_serviceMode) {
    case ServerSakray:
      this->m_hotkeyScript->Load("Lua Files\\service_taiwan\\ExternalSettings_tw_sak", true, false);
      break;
    default:
      this->m_hotkeyScript->Load("Lua Files\\service_taiwan\\ExternalSettings_tw", true, false);
      break;
    }
    break;
  case ServiceThai:
    switch (g_serviceMode) {
    case ServerSakray:
      this->m_hotkeyScript->Load("Lua Files\\service_thailand\\ExternalSettings_th_sak", true, false);
      break;
    case ServerStage:
      this->m_hotkeyScript->Load("Lua Files\\service_thailand\\ExternalSettings_th_stage", true, false);
      break;
    default:
      this->m_hotkeyScript->Load("Lua Files\\service_thailand\\ExternalSettings_th", true, false);
      break;
    }
    break;
  case ServiceIndonesia:
    switch (g_serviceMode) {
    case ServerSakray:
      this->m_hotkeyScript->Load("Lua Files\\service_indonesia\\ExternalSettings_id_sak", true, false);
      break;
    default:
      this->m_hotkeyScript->Load("Lua Files\\service_indonesia\\ExternalSettings_id", true, false);
      break;
    }
    break;
  case ServicePhilippine:
    switch (g_serviceMode) {
    case ServerSakray:
      this->m_hotkeyScript->Load("Lua Files\\service_philippine\\ExternalSettings_ph_sak", true, false);
      break;
    default:
      this->m_hotkeyScript->Load("Lua Files\\service_philippine\\ExternalSettings_ph", true, false);
      break;
    }
    break;
  case ServiceBrazil:
    switch (g_serviceMode) {
    case ServerSakray:
      this->m_hotkeyScript->Load("Lua Files\\service_brazil\\ExternalSettings_br_sak", true, false);
      break;
    default:
      this->m_hotkeyScript->Load("Lua Files\\service_brazil\\ExternalSettings_br", true, false);
      break;
    }
    break;
  case ServiceFrance:
    switch (g_serviceMode) {
    case ServerSakray:
      this->m_hotkeyScript->Load("Lua Files\\service_france\\ExternalSettings_fr_sak", true, false);
      break;
    default:
      this->m_hotkeyScript->Load("Lua Files\\service_france\\ExternalSettings_fr", true, false);
      break;
    }
    break;
  case ServiceVietnam:
    switch (g_serviceMode) {
    case ServerSakray:
      this->m_hotkeyScript->Load("Lua Files\\service_vietnam\\ExternalSettings_vn_sak", true, false);
      break;
    default:
      this->m_hotkeyScript->Load("Lua Files\\service_vietnam\\ExternalSettings_vn", true, false);
      break;
    }
    break;
  case ServiceRussia:
    switch (g_serviceMode) {
    case ServerSakray:
      this->m_hotkeyScript->Load("Lua Files\\service_ru\\ExternalSettings_ru_sak", true, false);
      break;
    default:
      this->m_hotkeyScript->Load("Lua Files\\service_ru\\ExternalSettings_ru", true, false);
      break;
    }
    break;
  case ServiceEu:
    switch (g_serviceMode) {
    case ServerSakray:
      this->m_hotkeyScript->Load("Lua Files\\service_eu\\ExternalSettings_eu_sak", true, false);
      break;
    default:
      this->m_hotkeyScript->Load("Lua Files\\service_eu\\ExternalSettings_eu", true, false);
      break;
    }
    break;
  }

  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelTable", "BaseLevel", &this->m_maxBaseLevel);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelTable", "BaseLevel3rd", &this->m_maxLevel);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelTable", "BaseLevelExtend2", &this->m_maxBaseLevelExtend2);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelTable", "BaseLevelUpperJob", &this->m_maxBaseLevelUpperJob);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelTable", "BaseLevelHomun", &this->m_maxBaseLevelHomun);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelTable", "JobLevelNovice", &this->m_maxJobLevelNovice);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelTable", "JobLevelSuperNovice", &this->m_maxJobLevelSuperNovice);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelTable", "JobLevelBase", &this->m_maxJobLevelBase);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelTable", "JobLevel2nd", &this->m_maxJobLevel2nd);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelTable", "JobLevel3rd", &this->m_maxJobLevel3rd);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelTable", "JobLevelExtend2", &this->m_maxJobLevelExtend2);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelTable", "JobLevelUpperJob", &this->m_maxJobLevelUpperJob);
  if (this->m_maxBaseLevel == -1 || this->m_maxLevel == -1 || this->m_maxBaseLevelExtend2 == -1 || this->m_maxBaseLevelUpperJob == -1 ||
      this->m_maxBaseLevelHomun == -1 || this->m_maxJobLevelNovice == -1 || this->m_maxJobLevelSuperNovice == -1 || this->m_maxJobLevelBase == -1 ||
      this->m_maxJobLevel2nd == -1 || this->m_maxJobLevel3rd == -1 || this->m_maxJobLevelExtend2 == -1 || this->m_maxJobLevelUpperJob == -1) {
    ShowErrorDialog(OBFUSCATE_ARRAY_TEXT("Error ExternSettings Value", 0x655DBD856D95E95BULL, char), 0);
  }

  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelTable", "BaseLevel4th", &this->m_maxBaseLevel4th);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelTable", "JobLevel4th", &this->m_maxJobLevel4th);
  if (this->m_maxBaseLevel4th == -1 || this->m_maxJobLevel4th == -1) {
    ShowErrorDialog(OBFUSCATE_ARRAY_TEXT("Error ExternSettings Value", 0x9DA96FE53B211987ULL, char), 0);
  }

  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelTable", "BaseLevelDoram", &this->m_maxBaseLevelDoram);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelTable", "JobLevelDoram", &this->m_maxJobLevelDoram);
  if (this->m_maxJobLevelDoram == -1) {
    ShowErrorDialog(OBFUSCATE_ARRAY_TEXT("Error ExternSettings Value", 0xA78387FF5BD35BC1ULL, char), 0);
  }

  this->m_hotkeyScript->Call("GetTableBoolValueForC", "ss>b", "MakeableRace", "Doram", &this->m_makeableDoram);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "Level99AuraTable", "Default99LvAura", &this->m_default99LvAura);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "Level99AuraTable", "Default99LvAura_sub", &this->m_default99LvAuraSub);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "Level99AuraTable", "Baby99LvAura", &this->m_baby99LvAura);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "Level99AuraTable", "Baby99LvAura_sub", &this->m_baby99LvAuraSub);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "Level99AuraTable", "SecondHigh99LvAura", &this->m_secondHigh99LvAura);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "Level99AuraTable", "SecondHigh99LvAura_sub", &this->m_secondHigh99LvAuraSub);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "Level99AuraTable", "Homun99LvAura", &this->m_homun99LvAura);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "Level99AuraTable", "Homun99LvAura_sub", &this->m_homun99LvAuraSub);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "Level99AuraTable", "Boss99LvAura_sub", &this->m_boss99LvAuraSub);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelAuraTable", "Default150LvAura", &this->m_default150LvAura);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelAuraTable", "Default150LvAura_sub", &this->m_default150LvAuraSub);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelAuraTable", "Default160LvAura", &this->m_default160LvAura);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelAuraTable", "Default160LvAura_sub", &this->m_default160LvAuraSub);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelAuraTable", "HomunMaxLvAura", &this->m_homunMaxLvAura);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelAuraTable", "HomunMaxLvAura_sub", &this->m_homunMaxLvAuraSub);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelAuraTable", "Default185LvAura", &this->m_default185LvAura);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelAuraTable", "Default185LvAura_sub", &this->m_default185LvAuraSub);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelAuraTable", "MaxLevelEffect4th", &this->m_maxLevelEffect4th);
  this->m_hotkeyScript->Call("GetTableIntValueForC", "ss>d", "MaxLevelAuraTable", "MaxLevelEffect4th_sub", &this->m_maxLevelEffect4thSub);
  if (this->m_maxLevelEffect4th == -1 || this->m_maxLevelEffect4thSub == -1) {
    ShowErrorDialog(OBFUSCATE_ARRAY_TEXT("Error ExternSettings Value", 0x81D175D33BC75123ULL, char), 0);
  }
}

// OFFSET: 0x00DDC670
// FUNCTION: fn_51303
int GetSystemMilliseconds() {
  SYSTEMTIME systemTime;
  GetSystemTime(&systemTime);
  return ((systemTime.wYear & 0xff) * 32140800 + systemTime.wMonth * 2678400 + systemTime.wDay * 86400 + (systemTime.wHour + 9) * 3600 +
          systemTime.wMinute * 60 + systemTime.wSecond) *
           1000 +
         systemTime.wMilliseconds;
}

// OFFSET: 0x00DE3F20
// FUNCTION: fn_23489
void CSession::Init() {
  char modulePath[MAX_PATH];
  char directory[MAX_PATH];
  std::memset(modulePath, 0, sizeof(modulePath));
  std::memset(directory, 0, sizeof(directory));
  GetModuleFileNameA(nullptr, modulePath, MAX_PATH);
  const char* fileName = std::strrchr(modulePath, '\\') + 1;
  std::strncpy(directory, modulePath, std::strlen(modulePath) - std::strlen(fileName));
  if (HKEY key; RegCreateKeyExA(HKEY_CURRENT_USER, OBFUSCATE_ARRAY_TEXT("Software\\Gravity\\RagnarokOnline", 0x2FE993D1DDE1F197ULL, char), 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &key, nullptr) == ERROR_SUCCESS) {
    std::string valueName = OBFUSCATE_ARRAY_TEXT("RagPath", 0xE7978FB5A94DD7FDULL, char);
    if (g_serviceMode == ServerSakray) {
      std::string sakrayValueName = OBFUSCATE_ARRAY_TEXT("SakrayPath", 0xB7FD8F670FC7B96BULL, char);
    }

    RegSetValueExA(key, valueName.c_str(), 0, REG_SZ, reinterpret_cast<const BYTE*>(directory), static_cast<DWORD>(std::strlen(directory)));
  }

  this->m_averagePing = 0;
  this->m_chatTarget = 0;
  this->m_showEffects = 1;
  this->m_aid = 0;
  this->m_clientTimeOffset = GetSystemMilliseconds() - timeGetTime();
  this->m_guildTargetCharacter = 0;
  this->m_whisperOption0 = 0;
  this->m_timeAttackStart = 0;
  this->m_timeAttackCountdown = 0;
  this->m_timeAttackEnd = 0;
  this->m_timeAttackVisible = 0;
  this->m_serviceOption229 = 0;
  this->m_isSiegeZone = 0;
  this->m_isPvpZone = 0;
  this->partyBlocked = 0;
  this->m_timeAttackMode = TIME_ATTACK_STATIC;
  this->m_hotkeyPage = 0;
  this->m_autoSaveChat = 0;
  this->mapPropertyId = 0;
  g_mapPropertyMgr->Clear();
  g_activeSkillEffects.clear();
  this->m_whisperOption1 = 0;
  this->m_petNameModified = 0;
  this->petJob = -1;
  this->petLevel = 1;
  this->petHunger = 100;
  this->m_petMaxHunger = 100;
  this->m_petFriendly = 100;
  this->petEggIndex = -1;
  this->petPreviousHunger = 100;
  this->m_petAutoFeed = 0;
  this->m_monsterTalkId = -1;
  std::sprintf(this->petName, "");
  std::sprintf(this->m_homunName, "");
  this->m_homunStats[0] = 0;
  this->m_homunStats[1] = 0;
  this->m_homunStats[2] = 0;
  this->m_homunStats[3] = 0;
  this->m_homunStats[4] = 0;
  this->m_homunStats[5] = 0;
  this->m_homunStats[6] = 0;
  this->m_homunStats[7] = 0;
  this->m_homunJob = -1;
  this->m_homunLevel = 1;
  this->m_homunHp = 0;
  this->m_homunMaxHp = 999999;
  this->m_homunSp = 0;
  this->homunMaxSp = 999999;
  this->m_homunExp = 0;
  this->m_homunMaxExp = 999999;
  this->homunHunger = 100;
  this->homunMaxHunger = 100;
  this->homunFriendly = 100;
  this->homunNameModified = 0;
  this->homunAlive = 0;
  this->m_traceAi = 0;
  this->m_homunActionState = ST_STAND;
  this->m_homunHungerNotified = 0;
  this->m_homunAttackRange = 0;
  this->moveHomunEnemy = 0;
  this->selectHomunEnemy = 0;
  this->attackHomunEnemy = 0;
  this->homunEnemyGid = 0;
  this->homunEnemyX = 0;
  this->homunEnemyY = 0;

  this->m_mercenaryClass = -1;
  std::sprintf(this->m_mercenaryName, "용병");
  this->m_mercenaryAtk = 0;
  this->m_mercenaryMatk = 0;
  this->m_mercenaryHit = 0;
  this->m_mercenaryCritical = 0;
  this->m_mercenaryDef = 0;
  this->m_mercenaryMdef = 0;
  this->m_mercenaryFlee = 0;
  this->m_mercenaryAspd = 0;
  this->m_mercenaryLevel = 1;
  this->m_mercenaryHp = 0;
  this->m_mercenarySp = 0;
  this->m_mercenaryMaxHp = 999999;
  this->m_mercenaryMaxSp = 999999;
  this->m_mercenaryLoyalty = 0;
  this->m_mercenarySummons = 0;
  this->m_mercenaryKills = 0;
  this->m_mercenaryAttackRange = 0;
  this->m_mercenaryExpiration = 0;
  this->m_mercenaryActionState = ST_STAND;
  this->m_autoReplyEnabled = false;

  this->m_itemSendTick = GetTickCount();
  this->m_renameGid = 0;
  std::sprintf(this->m_renameName, "");
  this->replaySessionFlag = 0;
  this->memorialWindowOpen = 0;
  this->memorialWindowX = -1;
  this->memorialWindowY = -1;
  this->memorialDungeonName = "";
  this->memorialQueuePosition = 0;
  this->memorialCreationTime = 0;
  this->memorialExpirationTime = 0;
  this->memorialDungeonState = MEMORIAL_DUNGEON_STATE_WAITING;
  this->m_allowEquipView = 0;
  this->m_simplifiedSkillList = 0;
  this->m_showSkillDescription = 1;
  this->characterSlotState = 0;
  this->m_normalSlotCount = 0;
  this->m_premiumSlotCount = 0;
  this->m_billingSlotCount = 0;
  this->m_producibleSlotCount = 0;
  this->blockedCharacterCount = 0;
  this->m_validSlotCount = 0;
  this->m_noSubChatWnds.clear();
  this->m_subChatWnds.clear();
  this->m_hotkeyScript = nullptr;
  this->elementalGid = -1;
  this->LoadProhibitionLog();
  this->ClearStoreSearchResults();
  this->ClearPairValues(1, 1, 1);
  this->m_lockItemDrop = false;
  for (int index = 0; index < 11; ++index) {
    this->inventoryCategories[index].erase(this->inventoryCategories[index].begin(), this->inventoryCategories[index].end());
  }

  this->cartType = 0;
  this->m_monsterInfoActorId = 0;
  this->m_skipPriceWarning = true;
  this->m_buyingStoreMode = 0;
  this->m_buyingStoreDbNumber = 0;
  this->m_buyingStoreNoPermission = 0;
  this->mainShortcutRow = 0;
  this->alternateShortcutRow = 0;
  for (int index = 0; index < 5; ++index) {
    this->selectionItems[index].Reset();
  }

  this->rodexAttachedWeight = 0;
  this->m_mileageWndActive = 0;
  this->m_mileageWndPoint = 0;
  this->m_mileageWndElapsed = 0;
  this->m_mileageWndBonus = 1;
  this->m_muteSellSound = true;
  this->achievements.clear();
  this->achievementScore = 0;
  this->achievementLevel = 0;
  this->achievementCompleted = 0;
  this->achievementTotal = 0;
  this->jobTitles.clear();
  this->achievementIds.clear();
  this->jobTitle = 0;
  this->trackedAchievements.clear();
  this->dressUpState = 0;
  this->m_bodyCostume = 0;
  this->m_lastIntervalTime = timeGetTime();
  this->automaticSkillHotkey = 0;
  this->m_currentHotkey = 0;
  this->petGid = INVALID_AID;
  this->m_homunAid = INVALID_AID;
  this->m_mercenaryAid = INVALID_AID;
  this->m_guildMemberListSort = true;
  this->m_blockPrivateTab = false;
  this->m_sortPrivateTab = false;
  std::memset(this->m_itemSortModes, 0, sizeof(this->m_itemSortModes));
  this->m_showMenuIcon = true;
  this->m_homunculusAutoFeed = false;
  this->m_selectedIndex = -1;
  this->m_overweightThresholdPercent = 50;
  this->m_loginModeFlag = false;
  this->m_showRankingSchedule = -1;
  this->m_hideCostumes = 0;
}

// OFFSET: 0x00DF7C40
// FUNCTION: fn_23508
void CSession::InitVariables() {
  this->replayCharacterValues[1] = SquareRoot(50.0f);
  const int roll = std::rand() % 1024;
  const int randomValue = (roll >= 0 ? roll : 0) + 1;
  this->m_zeny = 0;
  this->m_exp = 0;
  this->m_jobExp = 0;
  this->m_maxWeight = 0;
  this->m_weight = 0;

  if (this->maxHp != randomValue) {
    this->maxHp = randomValue;
    this->RefreshHpSpWindows();
  }

  if (this->hp != randomValue) {
    this->hp = randomValue;
    this->RefreshHpSpWindows();
  }

  this->m_zeny = randomValue;
  this->m_level = randomValue;
  this->m_jobLevel = randomValue;

  std::memcpy(this->m_playerNameKey, "잠이들었던거야", sizeof("잠이들었던거야"));
  this->intelligenceBonus = 0;
  this->dexterityBonus = 0;
  this->luckBonus = 0;
  this->strengthBonus = 0;
  this->agilityBonus = 0;
  this->vitalityBonus = 0;

  this->m_statusPointCost[0] = 2;
  this->m_statusPointCost[1] = 2;
  this->m_statusPointCost[5] = 2;
  this->m_statusPointCost[2] = 2;
  this->m_statusPointCost[3] = 2;
  this->m_statusPointCost[4] = 2;

  this->m_statusPoint = 0;
  this->m_atk1 = 0;
  this->m_atk2 = 0;
  this->m_matk1 = 0;
  this->m_matk2 = 0;
  this->m_def1 = 0;
  this->m_def2 = 0;
  this->m_mdef1 = 0;
  this->m_mdef2 = 0;
  this->m_hit = 0;
  this->m_flee1 = 0;
  this->m_flee2 = 0;
  this->m_critical = 0;
  this->m_aspd = 0;
  this->m_plusAspd = 0;

  this->m_exp = 0;
  this->m_jobExp = 0;
  this->m_nextExp = 999999;
  this->m_nextJobExp = 999999;

  this->cartCount = 0;
  this->cartMaxCount = 0;
  this->cartWeight = 0;
  this->cartMaxWeight = 0;
  this->m_vendingSlotCount = 13;
  this->m_buyingStoreSlotCount = 5;
  this->playerTeam = 0;
  this->m_score1 = -1;
  this->m_score2 = -1;
  this->chatFont = 0;
  this->attackRange = 20;
  this->selectedCharacterSlot = 0;

  this->equippedArrowIndex = 0;
  this->partyExpShare = 0;
  this->partyItemCollect = PARTY_ITEM_PICKUP_INDIVIDUAL;
  this->partyItemDistribute = PARTY_ITEM_SHARE_INDIVIDUAL;
  this->monsterInfoEnabled = 1;
  this->quitBlocked = 0;
  this->battleChat = 0;
  this->quitAllowed = 0;
  this->sessionFlag = 0;
  g_session.m_mapTransitionFlag = 0;
  this->adoptionSkillAvailable = 0;
  this->m_randomLoadingScreen = 1;
  this->guildLeader = 0;
  this->showTimer = 0;
  this->m_playerMessage82Arg = 0;
  this->m_showBattleFieldIcon = true;

  MEMORYSTATUS memoryStatus = {};
  memoryStatus.dwLength = sizeof(memoryStatus);
  GlobalMemoryStatus(&memoryStatus);
  this->lowMemory = memoryStatus.dwTotalPhys < 0x9B72EC0 ? 1 : 0;

  std::memset(this->m_blockedCharacters, 0, sizeof(this->m_blockedCharacters));
  this->cartType = 0;

  std::map<int, int>& traitStats = this->m_traitStats;
  traitStats[0xE7] = 0;
  traitStats[0xDB] = 0;
  traitStats[0xDC] = 0;
  traitStats[0xDD] = 0;
  traitStats[0xDE] = 0;
  traitStats[0xDF] = 0;
  traitStats[0xE0] = 0;
  traitStats[0xE1] = 0;
  traitStats[0xE2] = 0;
  traitStats[0xE3] = 0;
  traitStats[0xE4] = 0;
  traitStats[0xE5] = 0;
  traitStats[0xE6] = 0;
}

// OFFSET: 0x00DF88B0
// FUNCTION: fn_23511
void CSession::ResetInventoryItems() {
  this->m_inventoryItems.erase(this->m_inventoryItems.begin(), this->m_inventoryItems.end());
  this->m_pingSamples.erase(this->m_pingSamples.begin(), this->m_pingSamples.end());
  for (int index = 0; index < 10; ++index) {
    this->equippedItems[index].Reset();
  }
}

// OFFSET: 0x00DF8940
// FUNCTION: fn_23512
void CSession::ClearItemContainers() {
  this->m_purchaseItems.erase(this->m_purchaseItems.begin(), this->m_purchaseItems.end());
  this->m_storageItems.erase(this->m_storageItems.begin(), this->m_storageItems.end());
  this->m_shopItems.erase(this->m_shopItems.begin(), this->m_shopItems.end());
  this->exchangeMoney = 0;

  for (int index = 0; index < 10; ++index) {
    this->m_exchangeItems[index].quantity = 0;
  }

  this->otherExchangeMoney = 0;

  for (int index = 0; index < 10; ++index) {
    this->m_itemSlots[index].quantity = 0;
  }

  this->m_cartItems.erase(this->m_cartItems.begin(), this->m_cartItems.end());
  g_session.m_skillBundle.skills.clear();
  this->m_friends.erase(this->m_friends.begin(), this->m_friends.end());
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (mode != nullptr) {
    for (std::list<MessengerMember>::iterator it = this->m_partyMembers.begin(); it != this->m_partyMembers.end(); ++it) {
      CRenderObject* actor = mode->scene->GetGameActorByAidIncludeMe(it->accountId);
      if (actor != nullptr && static_cast<EffectActor*>(actor)->HasId(EF_PARTY) == true) {
        actor->SendMsg(nullptr, AM_DELETE_EFFECT, EF_PARTY, 0, 0, 0, 0, 0);
      }
    }
  }

  this->m_partyMembers.clear();
  this->partyLeader = 0;
  this->partyName = "";
  this->ClearItemQuantities();
}

// OFFSET: 0x00DF3160
// FUNCTION: fn_23503
void CSession::ClearStoreSearchResults() {
  this->storeSearchResults.clear();
  this->storeSearchCount = 0;
  this->storeSearchPageFlags = 0;
  this->storeSearchX = -1;
  this->storeSearchY = -1;
  this->storeSearchOwnerAid = INVALID_AID;
}

namespace {
  struct ParameterNameLess {
    // INLINED
  bool operator()(const std::pair<std::string, std::vector<std::string>>& entry, const std::string& name) const {
    return std::strcmp(entry.first.c_str(), name.c_str()) < 0;
  }
  };
}

template <>
// OFFSET: 0x00DC22F0
// FUNCTION: fn_22751
constexpr auto std::lower_bound<std::vector<std::pair<std::string, std::vector<std::string>>>::iterator, const char*, ParameterNameLess>(std::vector<std::pair<std::string, std::vector<std::string>>>::iterator _First, const std::vector<std::pair<std::string, std::vector<std::string>>>::iterator _Last, const char* const& _Val, ParameterNameLess _Pred) -> std::vector<std::pair<std::string, std::vector<std::string>>>::iterator {
  std::_Adl_verify_range(_First, _Last);
  auto _UFirst = std::_Get_unwrapped(_First);
  std::_Iter_diff_t<std::vector<std::pair<std::string, std::vector<std::string>>>::iterator> _Count = std::distance(_UFirst, std::_Get_unwrapped(_Last));
  while (0 < _Count) {
    const std::_Iter_diff_t<std::vector<std::pair<std::string, std::vector<std::string>>>::iterator> _Count2 = _Count / 2;
    const auto _UMid = std::next(_UFirst, _Count2);
    if (_Pred(*_UMid, _Val)) {
      _UFirst = std::_Next_iter(_UMid);
      _Count -= _Count2 + 1;
    } else {
      _Count = _Count2;
    }
  }

  std::_Seek_wrapped(_First, _UFirst);
  return _First;
}

// OFFSET: 0x00DDC9D0
// FUNCTION: fn_23371
const std::vector<std::string>* CSession::GetFogParameters(const char* rswName, int* found) {
  *found = 0;
  // GLOBAL: gl_24841
  static std::vector<std::string> s_defaultFogParameters(4);
  std::string name = rswName;
  const std::size_t position = name.rfind("@");
  if (position != std::string::npos && position >= 4) {
    name.erase(position - 4, 3);
  }

  const char* key = name.c_str();
  auto it = std::lower_bound(this->m_fogParameters.begin(), this->m_fogParameters.end(), key, ParameterNameLess());
  if (it != this->m_fogParameters.end() && std::strcmp(it->first.c_str(), name.c_str()) == 0) {
    *found = 1;
    return &it->second;
  }

  return &s_defaultFogParameters;
}

// OFFSET: 0x00DDCD20
// FUNCTION: fn_52037
int CSession::GetExtendedSkillLevel(int skillId) const {
  skillId -= GD_APPROVAL;
  if (skillId > -1) {
    return this->extendedSkillLevels[skillId];
  }

  return 0;
}

// OFFSET: 0x00DE3410
// FUNCTION: fn_23479
const std::vector<std::string>* CSession::GetMapViewParameters(const char* rswName, int* found) {
  *found = 0;
  // GLOBAL: gl_24993
  static std::vector<std::string> s_defaultParameters(9);
  std::string name = rswName;
  const std::size_t position = name.rfind("@");
  if (position != std::string::npos && position >= 4) {
    name.erase(position - 4, 3);
  }

  const char* key = name.c_str();
  auto it = std::lower_bound(this->m_mapViewParameters.begin(), this->m_mapViewParameters.end(), key, ParameterNameLess());
  if (it != this->m_mapViewParameters.end() && std::strcmp(it->first.c_str(), name.c_str()) == 0) {
    *found = 1;
    return &it->second;
  }

  return &s_defaultParameters;
}

// OFFSET: 0x00DF8150
// FUNCTION: fn_23509
BOOL CSession::LoadMapViewParameters() {
  this->m_mapViewParameters.clear();
  CFile file;
  if (!file.Open("ViewPointTable.txt", 0, true, false)) {
    return FALSE;
  }

  const char* cursor = static_cast<const char*>(file.GetData());
  const char* end = cursor + file.GetSize();
  const char* start = cursor;
  std::vector<std::string> values;
  std::string name;

  for (; cursor < end; ++cursor) {
    switch (*cursor) {
    case '#':
      if (name.empty()) {
        name.assign(start, cursor);
      } else if (values.size() < 8) {
        values.push_back(std::string(start, cursor));
      } else {
        values.push_back(std::string(start, cursor));
        this->m_mapViewParameters.push_back(std::pair<std::string, std::vector<std::string>>(name, values));
        name.erase();
        values.clear();
      }
      start = cursor + 1;
      break;
    case '\n':
    case '\r':
      start = cursor + 1;
      break;
    }
  }

  std::sort(this->m_mapViewParameters.begin(), this->m_mapViewParameters.end(), SessionParameterNameLess());
  file.Close();
  return TRUE;
}

// OFFSET: 0x00DF8670
// FUNCTION: fn_23510
void CSession::InitWeaponHitWaveNames() {
  std::vector<std::string>& weaponWaves = this->m_weaponHitWaves;
  weaponWaves.clear();
  weaponWaves.resize(105, "_hit_mace.wav");
  for (int weapon = 0; weapon < 105; ++weapon) {
    const char* name = nullptr;
    if (this->m_hotkeyScript->Call("ReqWeaponHitWaveName", "d>s", weapon, &name) && std::strcmp(name, "") != 0) {
      weaponWaves[weapon] = name;
    }
  }
}

// OFFSET: 0x00DF8C40
// FUNCTION: fn_23513
void CSession::InitJobKeyNames() {
  std::vector<const char*>& names = this->m_jobKeyNames;
  names.resize(JT_2004_JOB_LAST, "NOVICE");
  names[JT_NOVICE] = "NOVICE";
  names[JT_SUPERNOVICE] = "SUPERNOVICE";
  names[JT_PORING_NOVICE] = "PORING_NOVICE";
  names[JT_PORING_SNOVICE] = "PORING_SNOVICE";
  names[JT_GUNSLINGER] = "GUNSLINGER";
  names[JT_REBELLION] = "REBELLION";
  names[JT_NINJA] = "NINJA";
  names[JT_KAGEROU] = "KAGEROU";
  names[JT_OBORO] = "OBORO";
  names[JT_TAEKWON] = "TAEKWON";
  names[JT_STAR] = "STAR";
  names[JT_STAR_EMPEROR] = "STAR_EMPEROR";
  names[JT_LINKER] = "LINKER";
  names[JT_SOUL_REAPER] = "SOUL_REAPER";
  names[JT_STAR2] = "STAR2";
  names[JT_STAR2_EMPEROR] = "STAR2_EMPEROR";
  names[JT_PECO_GUNNER] = "PECO_GUNNER";
  names[JT_PECO_REBELLION] = "PECO_REBELLION";
  names[JT_FROG_NINJA] = "FROG_NINJA";
  names[JT_FROG_KAGEROU] = "FROG_KAGEROU";
  names[JT_FROG_OBORO] = "FROG_OBORO";
  names[JT_PORING_TAEKWON] = "PORING_TAEKWON";
  names[JT_PORING_STAR] = "PORING_STAR";
  names[JT_HAETAE_STAR_EMPEROR] = "HAETAE_STAR_EMPEROR";
  names[JT_FROG_LINKER] = "FROG_LINKER";
  names[JT_HAETAE_SOUL_REAPER] = "HAETAE_SOUL_REAPER";
  names[JT_SWORDMAN] = "SWORDMAN";
  names[JT_KNIGHT] = "KNIGHT";
  names[JT_KNIGHT_H] = "KNIGHT_H";
  names[JT_RUNE_KNIGHT] = "RUNE_KNIGHT";
  names[JT_CRUSADER] = "CRUSADER";
  names[JT_CRUSADER_H] = "CRUSADER_H";
  names[JT_ROYAL_GUARD] = "ROYAL_GUARD";
  names[JT_CHICKEN] = "CHICKEN";
  names[JT_CHICKEN_H] = "CHICKEN_H";
  names[JT_RUNE_CHICKEN] = "RUNE_CHICKEN";
  names[JT_CHICKEN2] = "CHICKEN2";
  names[JT_CHICKEN2_H] = "CHICKEN2_H";
  names[JT_ROYAL_CHICKEN] = "ROYAL_CHICKEN";
  names[JT_PECO_SWORD] = "PECO_SWORD";
  names[JT_LION_KNIGHT] = "LION_KNIGHT";
  names[JT_LION_KNIGHT_H] = "LION_KNIGHT_H";
  names[JT_LION_RUNE_KNIGHT] = "LION_RUNE_KNIGHT";
  names[JT_LION_CRUSADER] = "LION_CRUSADER";
  names[JT_LION_CRUSADER_H] = "LION_CRUSADER_H";
  names[JT_LION_ROYAL_GUARD] = "LION_ROYAL_GUARD";
  names[JT_RUNE_CHICKEN2] = "RUNE_CHICKEN2";
  names[JT_RUNE_CHICKEN3] = "RUNE_CHICKEN3";
  names[JT_RUNE_CHICKEN4] = "RUNE_CHICKEN4";
  names[JT_RUNE_CHICKEN5] = "RUNE_CHICKEN5";
  names[JT_MAGICIAN] = "MAGICIAN";
  names[JT_WIZARD] = "WIZARD";
  names[JT_WIZARD_H] = "WIZARD_H";
  names[JT_WARLOCK] = "WARLOCK";
  names[JT_SAGE] = "SAGE";
  names[JT_SAGE_H] = "SAGE_H";
  names[JT_SORCERER] = "SORCERER";
  names[JT_FOX_MAGICIAN] = "FOX_MAGICIAN";
  names[JT_FOX_WIZ] = "FOX_WIZ";
  names[JT_FOX_HWIZ] = "FOX_HWIZ";
  names[JT_FOX_WARLOCK] = "FOX_WARLOCK";
  names[JT_FOX_SAGE] = "FOX_SAGE";
  names[JT_FOX_PROF] = "FOX_PROF";
  names[JT_FOX_SORCERER] = "FOX_SORCERER";
  names[JT_ACOLYTE] = "ACOLYTE";
  names[JT_PRIEST] = "PRIEST";
  names[JT_PRIEST_H] = "PRIEST_H";
  names[JT_ARCHBISHOP] = "ARCHBISHOP";
  names[JT_MONK] = "MONK";
  names[JT_MONK_H] = "MONK_H";
  names[JT_SURA] = "SURA";
  names[JT_SHEEP_ACO] = "SHEEP_ACO";
  names[JT_SHEEP_PRIEST] = "SHEEP_PRIEST";
  names[JT_SHEEP_HPRIEST] = "SHEEP_HPRIEST";
  names[JT_SHEEP_ARCB] = "SHEEP_ARCB";
  names[JT_SHEEP_MONK] = "SHEEP_MONK";
  names[JT_SHEEP_CHAMP] = "SHEEP_CHAMP";
  names[JT_SHEEP_SURA] = "SHEEP_SURA";
  names[JT_MERCHANT] = "MERCHANT";
  names[JT_BLACKSMITH] = "BLACKSMITH";
  names[JT_BLACKSMITH_H] = "BLACKSMITH_H";
  names[JT_MECHANIC] = "MECHANIC";
  names[JT_ALCHEMIST] = "ALCHEMIST";
  names[JT_ALCHEMIST_H] = "ALCHEMIST_H";
  names[JT_GENETIC] = "GENETIC";
  names[JT_MADOGEAR] = "MADOGEAR";
  names[JT_PIG_MERCHANT] = "PIG_MERCHANT";
  names[JT_PIG_BLACKSMITH] = "PIG_BLACKSMITH";
  names[JT_PIG_WHITESMITH] = "PIG_WHITESMITH";
  names[JT_PIG_MECHANIC] = "PIG_MECHANIC";
  names[JT_PIG_ALCHE] = "PIG_ALCHE";
  names[JT_PIG_CREATOR] = "PIG_CREATOR";
  names[JT_PIG_GENETIC] = "PIG_GENETIC";
  names[JT_THIEF] = "THIEF";
  names[JT_ASSASSIN] = "ASSASSIN";
  names[JT_ASSASSIN_H] = "ASSASSIN_H";
  names[JT_GUILLOTINE_CROSS] = "GUILLOTINE_CROSS";
  names[JT_ROGUE] = "ROGUE";
  names[JT_ROGUE_H] = "ROGUE_H";
  names[JT_SHADOW_CHASER] = "SHADOW_CHASER";
  names[JT_DOG_THIEF] = "DOG_THIEF";
  names[JT_DOG_ASSASSIN] = "DOG_ASSASSIN";
  names[JT_DOG_ASSA_X] = "DOG_ASSA_X";
  names[JT_DOG_G_CROSS] = "DOG_G_CROSS";
  names[JT_DOG_ROGUE] = "DOG_ROGUE";
  names[JT_DOG_STALKER] = "DOG_STALKER";
  names[JT_DOG_CHASER] = "DOG_CHASER";
  names[JT_ARCHER] = "ARCHER";
  names[JT_HUNTER] = "HUNTER";
  names[JT_HUNTER_H] = "HUNTER_H";
  names[JT_RANGER] = "RANGER";
  names[JT_BARD] = "BARD";
  names[JT_BARD_H] = "BARD_H";
  names[JT_MINSTREL] = "MINSTREL";
  names[JT_DANCER] = "DANCER";
  names[JT_DANCER_H] = "DANCER_H";
  names[JT_WANDERER] = "WANDERER";
  names[JT_WOLF_RANGER] = "WOLF_RANGER";
  names[JT_OSTRICH_ARCHER] = "OSTRICH_ARCHER";
  names[JT_OSTRICH_HUNTER] = "OSTRICH_HUNTER";
  names[JT_OSTRICH_SNIPER] = "OSTRICH_SNIPER";
  names[JT_OSTRICH_RANGER] = "OSTRICH_RANGER";
  names[JT_OSTRICH_BARD] = "OSTRICH_BARD";
  names[JT_OSTRICH_CROWN] = "OSTRICH_CROWN";
  names[JT_OSTRICH_MINSTREL] = "OSTRICH_MINSTREL";
  names[JT_OSTRICH_DANCER] = "OSTRICH_DANCER";
  names[JT_OSTRICH_ZIPSI] = "OSTRICH_ZIPSI";
  names[JT_OSTRICH_WANDER] = "OSTRICH_WANDER";
  names[JT_DO_SUMMONER] = "DO_SUMMONER";
  names[JT_DO_CART_SUMMONER] = "DO_CART_SUMMONER";
  names[JT_MARRIED] = "MARRIED";
  names[JT_SANTA] = "SANTA";
  names[JT_SUMMER] = "SUMMER";
  names[JT_HANBOK] = "HANBOK";
  names[JT_OKTOBERFEST] = "OKTOBERFEST";
  names[JT_SUMMER2] = "SUMMER2";
  names[JT_CHICKEN2_B] = "CHICKEN2_B";
  names[309] = "BIOLO";
  names[322] = "BIOLO_RIDING";
  names[303] = "MEISTER";
  names[316] = "MEISTER_RIDING";
  names[329] = "MEISTER_MADOGEAR1";
  names[302] = "DRAGON_KNIGHT";
  names[315] = "DRAGON_KNIGHT_RIDING";
  names[330] = "DRAGON_KNIGHT_CHICKEN";
  names[308] = "IMPERIAL_GUARD";
  names[321] = "IMPERIAL_GUARD_RIDING";
  names[JT_IMPERIAL_GUARD_CHICKEN_SPRITE] = "IMPERIAL_GUARD_CHICKEN";
  names[352] = "SKY_EMPEROR";
  names[366] = "SKY_EMPEROR2";
  names[359] = "SKY_EMPEROR_RIDING";
  names[353] = "SOUL_ASCETIC";
  names[360] = "SOUL_ASCETIC_RIDING";
  names[354] = "SHINKIRO";
  names[361] = "SHINKIRO_RIDING";
  names[355] = "SHIRANUI";
  names[362] = "SHIRANUI_RIDING";
  names[356] = "NIGHT_WATCH";
  names[363] = "NIGHT_WATCH_RIDING";
  names[357] = "HYPER_NOVICE";
  names[364] = "HYPER_NOVICE_RIDING";
  names[358] = "SPIRIT_HANDLER";
  names[365] = "SPIRIT_HANDLER_RIDING";
}

// OFFSET: 0x00E2F860
// FUNCTION: fn_24159
std::vector<unsigned char> SerializeMessengerMembers(const std::list<MessengerMember>& members) {
  std::vector<unsigned char> records;
  for (std::list<MessengerMember>::const_iterator it = members.begin(); it != members.end(); ++it) {
    AppendSerialized(records, it->Serialize());
  }
  return records;
}

// OFFSET: 0x00DF3850
// FUNCTION: fn_23507
void CSession::InitCommandTables() {
  this->m_commandIds.clear();
  this->m_commandIds.push_back(std::pair<const char*, int>("/help", 14));
  this->m_commandIds.push_back(std::pair<const char*, int>("/h", 14));
  this->m_commandIds.push_back(std::pair<const char*, int>("/killall", 5));
  this->m_commandIds.push_back(std::pair<const char*, int>("/wjqthrwk", 6));
  this->m_commandIds.push_back(std::pair<const char*, int>("/snrn", 6));
  this->m_commandIds.push_back(std::pair<const char*, int>("/who", 6));
  this->m_commandIds.push_back(std::pair<const char*, int>("/w", 6));
  this->m_commandIds.push_back(std::pair<const char*, int>("/dmadkr", 7));
  this->m_commandIds.push_back(std::pair<const char*, int>("/bgm", 7));
  this->m_commandIds.push_back(std::pair<const char*, int>("/effect", 8));
  this->m_commandIds.push_back(std::pair<const char*, int>("/dlvprxm", 8));
  this->m_commandIds.push_back(std::pair<const char*, int>("/sound", 11));
  this->m_commandIds.push_back(std::pair<const char*, int>("/tingonly", 195));
  this->m_commandIds.push_back(std::pair<const char*, int>("/gyrhkdma", 11));
  this->m_commandIds.push_back(std::pair<const char*, int>("/skip", 10));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ex", 15));
  this->m_commandIds.push_back(std::pair<const char*, int>("/inall", 17));
  this->m_commandIds.push_back(std::pair<const char*, int>("/exall", 16));
  this->m_commandIds.push_back(std::pair<const char*, int>("/sit", 22));
  this->m_commandIds.push_back(std::pair<const char*, int>("/dkswrl", 22));
  this->m_commandIds.push_back(std::pair<const char*, int>("/stand", 22));
  this->m_commandIds.push_back(std::pair<const char*, int>("/tjrl", 22));
  this->m_commandIds.push_back(std::pair<const char*, int>("/coxldqkd", 23));
  this->m_commandIds.push_back(std::pair<const char*, int>("/chat", 23));
  this->m_commandIds.push_back(std::pair<const char*, int>("/xkfxhl", 27));
  this->m_commandIds.push_back(std::pair<const char*, int>("/leave", 27));
  this->m_commandIds.push_back(std::pair<const char*, int>("/stat", 2));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_SURPRISE), 29));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_QUESTION), 30));
  this->m_commandIds.push_back(std::pair<const char*, int>("/delight", 31));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ghk", 36));
  this->m_commandIds.push_back(std::pair<const char*, int>("/fret", 35));
  this->m_commandIds.push_back(std::pair<const char*, int>("/Wkwmd", 35));
  this->m_commandIds.push_back(std::pair<const char*, int>("/q", 24));
  this->m_commandIds.push_back(std::pair<const char*, int>("/rlQma", 31));
  this->m_commandIds.push_back(std::pair<const char*, int>("/heart", 32));
  this->m_commandIds.push_back(std::pair<const char*, int>("/gkxm", 32));
  this->m_commandIds.push_back(std::pair<const char*, int>("/sweat", 33));
  this->m_commandIds.push_back(std::pair<const char*, int>("/Eka", 33));
  this->m_commandIds.push_back(std::pair<const char*, int>("/wnajr", 40));
  this->m_commandIds.push_back(std::pair<const char*, int>("/qh", 41));
  this->m_commandIds.push_back(std::pair<const char*, int>("/bo", 41));
  this->m_commandIds.push_back(std::pair<const char*, int>("/rkdnl", 39));
  this->m_commandIds.push_back(std::pair<const char*, int>("/gawi", 39));
  this->m_commandIds.push_back(std::pair<const char*, int>("/bawi", 40));
  this->m_commandIds.push_back(std::pair<const char*, int>("/qkdnl", 40));
  this->m_commandIds.push_back(std::pair<const char*, int>("/whkvy", 9));
  this->m_commandIds.push_back(std::pair<const char*, int>("/wkdth", 9));
  this->m_commandIds.push_back(std::pair<const char*, int>("/where", 9));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_THINK), 38));
  this->m_commandIds.push_back(std::pair<const char*, int>("/money", 37));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ehs", 37));
  this->m_commandIds.push_back(std::pair<const char*, int>("/anger", 36));
  this->m_commandIds.push_back(std::pair<const char*, int>("/aha", 34));
  this->m_commandIds.push_back(std::pair<const char*, int>("/dkgk", 34));
  this->m_commandIds.push_back(std::pair<const char*, int>("/tip", 42));
  this->m_commandIds.push_back(std::pair<const char*, int>("/rldjr", 43));
  this->m_commandIds.push_back(std::pair<const char*, int>("/memo", 43));
  this->m_commandIds.push_back(std::pair<const char*, int>("/snap", 46));
  this->m_commandIds.push_back(std::pair<const char*, int>("/tmsoq", 46));
  this->m_commandIds.push_back(std::pair<const char*, int>("/skillsnap", 45));
  this->m_commandIds.push_back(std::pair<const char*, int>("/tmzlftmsoq", 45));
  this->m_commandIds.push_back(std::pair<const char*, int>("/itemsnap", 47));
  this->m_commandIds.push_back(std::pair<const char*, int>("/dkdlxpatmsoq", 47));
  this->m_commandIds.push_back(std::pair<const char*, int>("/rkfanfl", 51));
  this->m_commandIds.push_back(std::pair<const char*, int>("/savechat", 51));
  this->m_commandIds.push_back(std::pair<const char*, int>("/miss", 53));
  if (g_serviceMode != ServerInstantEvent) {
    this->m_commandIds.push_back(std::pair<const char*, int>("/noshift", 105));
    this->m_commandIds.push_back(std::pair<const char*, int>("/noctrl", 109));
    this->m_commandIds.push_back(std::pair<const char*, int>("/ns", 105));
    this->m_commandIds.push_back(std::pair<const char*, int>("/nc", 109));
  }
  this->m_commandIds.push_back(std::pair<const char*, int>("/window", 141));
  this->m_commandIds.push_back(std::pair<const char*, int>("/wi", 141));
  this->m_commandIds.push_back(std::pair<const char*, int>("/aura", 106));
  this->m_commandIds.push_back(std::pair<const char*, int>("/aura2", 107));
  this->m_commandIds.push_back(std::pair<const char*, int>("/doridori", 110));
  this->m_commandIds.push_back(std::pair<const char*, int>("/bingbing", 111));
  this->m_commandIds.push_back(std::pair<const char*, int>("/bangbang", 112));
  this->m_commandIds.push_back(std::pair<const char*, int>("/skillfail", 113));
  this->m_commandIds.push_back(std::pair<const char*, int>("/sf", 113));
  this->m_commandIds.push_back(std::pair<const char*, int>("/loginout", 165));
  this->m_commandIds.push_back(std::pair<const char*, int>("/li", 165));
  this->m_commandIds.push_back(std::pair<const char*, int>("/shopping", 167));
  this->m_commandIds.push_back(std::pair<const char*, int>("/sh", 167));
  this->m_commandIds.push_back(std::pair<const char*, int>("/quickspell", 120));
  this->m_commandIds.push_back(std::pair<const char*, int>("/q1", 120));
  this->m_commandIds.push_back(std::pair<const char*, int>("/quickspell2", 121));
  this->m_commandIds.push_back(std::pair<const char*, int>("/q2", 121));
  this->m_commandIds.push_back(std::pair<const char*, int>("/q3", 122));
  this->m_commandIds.push_back(std::pair<const char*, int>("/notalkmsg", 114));
  this->m_commandIds.push_back(std::pair<const char*, int>("/nm", 114));
  this->m_commandIds.push_back(std::pair<const char*, int>("/notalkmsg2", 148));
  this->m_commandIds.push_back(std::pair<const char*, int>("/nm2", 148));
  this->m_commandIds.push_back(std::pair<const char*, int>("/notrade", 136));
  this->m_commandIds.push_back(std::pair<const char*, int>("/nt", 136));
  this->m_commandIds.push_back(std::pair<const char*, int>("/set1", 115));
  this->m_commandIds.push_back(std::pair<const char*, int>("/set2", 138));
  this->m_commandIds.push_back(std::pair<const char*, int>("/set3", 166));
  this->m_commandIds.push_back(std::pair<const char*, int>("/camera", 54));
  this->m_commandIds.push_back(std::pair<const char*, int>("/tp", 59));
  this->m_commandIds.push_back(std::pair<const char*, int>("/fog", 60));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㅗ", 14));
  this->m_commandIds.push_back(std::pair<const char*, int>("/채팅방", 23));
  this->m_commandIds.push_back(std::pair<const char*, int>("/촘ㅅ", 23));
  this->m_commandIds.push_back(std::pair<const char*, int>("/접속자", 6));
  this->m_commandIds.push_back(std::pair<const char*, int>("/누구", 6));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㅈ", 6));
  this->m_commandIds.push_back(std::pair<const char*, int>("/좨", 6));
  this->m_commandIds.push_back(std::pair<const char*, int>("/음악", 7));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㅠ흐", 7));
  this->m_commandIds.push_back(std::pair<const char*, int>("/이펙트", 8));
  this->m_commandIds.push_back(std::pair<const char*, int>("/효과음", 11));
  this->m_commandIds.push_back(std::pair<const char*, int>("/나ㅑㅔ", 10));
  this->m_commandIds.push_back(std::pair<const char*, int>("/차단", 15));
  this->m_commandIds.push_back(std::pair<const char*, int>("/해제전부", 17));
  this->m_commandIds.push_back(std::pair<const char*, int>("/차단전부", 16));
  this->m_commandIds.push_back(std::pair<const char*, int>("/앉기", 22));
  this->m_commandIds.push_back(std::pair<const char*, int>("/냣", 22));
  this->m_commandIds.push_back(std::pair<const char*, int>("/서기", 22));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㄴㅅ뭉", 22));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㅂ", 24));
  this->m_commandIds.push_back(std::pair<const char*, int>("/탈퇴", 27));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_DELIGHT), 31));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_THROB), 32));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_SWEAT), 33));
  this->m_commandIds.push_back(std::pair<const char*, int>("/주먹", 40));
  this->m_commandIds.push_back(std::pair<const char*, int>("/보", 41));
  this->m_commandIds.push_back(std::pair<const char*, int>("/가위", 39));
  this->m_commandIds.push_back(std::pair<const char*, int>("/바위", 40));
  this->m_commandIds.push_back(std::pair<const char*, int>("/좌표", 9));
  this->m_commandIds.push_back(std::pair<const char*, int>("/장소", 9));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_MONEY), 37));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_ANGER), 36));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_FRET), 35));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_AHA), 34));
  this->m_commandIds.push_back(std::pair<const char*, int>("/샤ㅔ", 42));
  this->m_commandIds.push_back(std::pair<const char*, int>("/기억", 43));
  this->m_commandIds.push_back(std::pair<const char*, int>("/누메", 46));
  this->m_commandIds.push_back(std::pair<const char*, int>("/스냅", 46));
  this->m_commandIds.push_back(std::pair<const char*, int>("/나ㅑㅣㅣ누메", 45));
  this->m_commandIds.push_back(std::pair<const char*, int>("/스킬스냅", 45));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㅑㅅ드누메", 47));
  this->m_commandIds.push_back(std::pair<const char*, int>("/아이템스냅", 47));
  this->m_commandIds.push_back(std::pair<const char*, int>("/갈무리", 51));
  this->m_commandIds.push_back(std::pair<const char*, int>("/autosavechat", 104));
  this->m_commandIds.push_back(std::pair<const char*, int>("/objlight", 65));
  this->m_commandIds.push_back(std::pair<const char*, int>("/loading", 145));
  this->m_commandIds.push_back(std::pair<const char*, int>("/minigame", 173));
  this->m_commandIds.push_back(std::pair<const char*, int>("/battlemode", 135));
  this->m_commandIds.push_back(std::pair<const char*, int>("/bm", 135));
  this->m_commandIds.push_back(std::pair<const char*, int>("/battlechat", 186));
  this->m_commandIds.push_back(std::pair<const char*, int>("/전장", 186));
  this->m_commandIds.push_back(std::pair<const char*, int>("/자동응답", 153));
  this->m_commandIds.push_back(std::pair<const char*, int>("/automsg", 153));
  this->m_commandIds.push_back(std::pair<const char*, int>("/am", 153));
  this->m_commandIds.push_back(std::pair<const char*, int>("/traceai", 162));
  this->m_commandIds.push_back(std::pair<const char*, int>("/호문지능", 164));
  this->m_commandIds.push_back(std::pair<const char*, int>("/hoai", 164));
  this->m_commandIds.push_back(std::pair<const char*, int>("/용병지능", 174));
  this->m_commandIds.push_back(std::pair<const char*, int>("/merai", 174));
  this->m_commandIds.push_back(std::pair<const char*, int>("/상태정보", 201));
  this->m_commandIds.push_back(std::pair<const char*, int>("/stateinfo", 201));
  this->m_commandIds.push_back(std::pair<const char*, int>("/monsterhp", 213));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㅡㅐㅜㄴㅅㄷ고ㅔ", 213));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_BIGTHROB), 79));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_THANKS), 66));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㄳ", 66));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_KEK), 67));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_SORRY), 68));
  this->m_commandIds.push_back(std::pair<const char*, int>("/sorry", 68));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_SMILE), 69));
  this->m_commandIds.push_back(std::pair<const char*, int>("/하하", 69));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㅇ", 69));
  this->m_commandIds.push_back(std::pair<const char*, int>("/smile", 69));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㄱ", 31));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_PROFUSELY_SWEAT), 70));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_SCRATCH), 71));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_BEST), 72));
  this->m_commandIds.push_back(std::pair<const char*, int>("/원츄", 72));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㅊ", 72));
  this->m_commandIds.push_back(std::pair<const char*, int>("/emotion", 86));
  this->m_commandIds.push_back(std::pair<const char*, int>("/lightmap", 119));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_STARE_ABOUT), 73));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_HUK), 74));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㅎ", 74));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_O), 75));
  this->m_commandIds.push_back(std::pair<const char*, int>("/o", 75));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_X), 76));
  this->m_commandIds.push_back(std::pair<const char*, int>("/x", 76));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_HELP), 77));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㅊㅊ", 77));
  this->m_commandIds.push_back(std::pair<const char*, int>("/help", 77));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_GO), 78));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_CRY), 80));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_KIK), 81));
  this->m_commandIds.push_back(std::pair<const char*, int>("/킥", 81));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㅋ", 81));
  this->m_commandIds.push_back(std::pair<const char*, int>("/케케", 81));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_CHUP), 82));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_CHUPCHUP), 83));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_HNG), 84));
  this->m_commandIds.push_back(std::pair<const char*, int>("/끄덕", 85));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_OK), 85));
  this->m_commandIds.push_back(std::pair<const char*, int>("/이모션", 86));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_STARE), 123));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㅉ", 123));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_HUNGRY), 124));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_COOL), 125));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_MERONG), 126));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_SHY), 127));
  this->m_commandIds.push_back(std::pair<const char*, int>("/부", 127));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_GOODBOY), 128));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_SPTIME), 129));
  this->m_commandIds.push_back(std::pair<const char*, int>("/엠", 129));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_SEXY), 130));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_COMEON), 131));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_SLEEPY), 132));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㅈ", 132));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_CONGRATULATION), 133));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㅊㅋ", 133));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_HPTIME), 134));
  this->m_commandIds.push_back(std::pair<const char*, int>("/피", 134));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e1", 123));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e2", 124));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e3", 125));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e4", 126));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e5", 127));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e6", 128));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e7", 129));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e8", 130));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e9", 131));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e10", 132));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e11", 133));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e12", 134));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_SPARK), 154));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_CONFUSE), 155));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_OHNO), 156));
  this->m_commandIds.push_back(std::pair<const char*, int>("/한숨", 156));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_HUM), 157));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_BLABLA), 158));
  this->m_commandIds.push_back(std::pair<const char*, int>("/시끌시끌", 158));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_OTL), 159));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EMOTION_DICE), 160));
  this->m_commandIds.push_back(std::pair<const char*, int>("/dice", 160));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e19", 160));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e13", 154));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e14", 155));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e15", 156));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e16", 157));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e17", 158));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e18", 159));
  this->m_commandIds.push_back(std::pair<const char*, int>("/otl", 159));
  this->m_commandIds.push_back(std::pair<const char*, int>("/러브", 171));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e20", 171));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e27", 187));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e28", 188));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e29", 189));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e30", 190));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e31", 191));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e32", 192));
  this->m_commandIds.push_back(std::pair<const char*, int>("/e33", 193));
  this->m_commandIds.push_back(std::pair<const char*, int>("/흠", 187));
  this->m_commandIds.push_back(std::pair<const char*, int>("/멍", 188));
  this->m_commandIds.push_back(std::pair<const char*, int>("/웁", 189));
  this->m_commandIds.push_back(std::pair<const char*, int>("/웩", 190));
  this->m_commandIds.push_back(std::pair<const char*, int>("/탈력", 191));
  this->m_commandIds.push_back(std::pair<const char*, int>("/공황", 192));
  this->m_commandIds.push_back(std::pair<const char*, int>("/위스퍼", 193));
  this->m_commandIds.push_back(std::pair<const char*, int>("/hum", 187));
  this->m_commandIds.push_back(std::pair<const char*, int>("/abs", 188));
  this->m_commandIds.push_back(std::pair<const char*, int>("/oops", 189));
  this->m_commandIds.push_back(std::pair<const char*, int>("/spit", 190));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ene", 191));
  this->m_commandIds.push_back(std::pair<const char*, int>("/panic", 192));
  this->m_commandIds.push_back(std::pair<const char*, int>("/whisp", 193));
  this->m_commandIds.push_back(std::pair<const char*, int>("/hw", 163));
  this->m_commandIds.push_back(std::pair<const char*, int>("/ㅗㅈ", 163));
  this->m_commandIds.push_back(std::pair<const char*, int>("/blacksmith", 146));
  this->m_commandIds.push_back(std::pair<const char*, int>("/alchemist", 147));
  this->m_commandIds.push_back(std::pair<const char*, int>("/taekwon", 152));
  this->m_commandIds.push_back(std::pair<const char*, int>("/lv", 149));
  this->m_commandIds.push_back(std::pair<const char*, int>("/sp", 150));
  this->m_commandIds.push_back(std::pair<const char*, int>("/pk", 161));
  this->m_commandIds.push_back(std::pair<const char*, int>("/cn", 181));
  this->m_commandIds.push_back(std::pair<const char*, int>("/초대거부", 183));
  this->m_commandIds.push_back(std::pair<const char*, int>("/초대수락", 182));
  this->m_commandIds.push_back(std::pair<const char*, int>("/refuse", 183));
  this->m_commandIds.push_back(std::pair<const char*, int>("/accept", 182));
  this->m_commandIds.push_back(std::pair<const char*, int>("/장비공개", 185));
  this->m_commandIds.push_back(std::pair<const char*, int>("/wkdqlrhdro", 185));
  this->m_commandIds.push_back(std::pair<const char*, int>("/eqopen", 185));
  this->m_commandIds.push_back(std::pair<const char*, int>("/show_addressbar", 205));
  this->m_commandIds.push_back(std::pair<const char*, int>("/buildinfo", 207));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_MINIMAP_BUTTON_ONOFF), 223));
  this->m_commandIds.push_back(std::pair<const char*, int>("/viewpointvalue", 227));
  this->m_commandIds.push_back(std::pair<const char*, int>("/mable", 240));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_EXPAND_SIGHT), 241));
  this->m_commandIds.push_back(std::pair<const char*, int>(LookupMessage(MSI_DRAW_EMBLEM_FRAME_ONOFF), 243));
  std::stable_sort(this->m_commandIds.begin(), this->m_commandIds.end(), [](const std::pair<const char*, int>& left, const std::pair<const char*, int>& right) {
    return std::strcmp(left.first, right.first) < 0;
  });
  this->m_chatCommands.push_back(std::pair<const char*, int>("/taekwon", 152));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/hi", 151));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/blacksmith", 146));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/alchemist", 147));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/help", 14));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/sit", 22));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/stand", 22));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/q", 24));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/leave", 27));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/where", 9));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/memo", 43));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/chat", 23));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/savechat", 51));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/doridori", 110));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/bangbang", 112));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/bingbing", 111));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/ex", 15));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/inall", 17));
  this->m_chatCommands.push_back(std::pair<const char*, int>("/exall", 16));
  if (g_serviceType == ServiceBrazil) {
    this->m_windowCommands.push_back(std::pair<const char*, int>("Sala de Chat", 67));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Atributos", 65));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Detalhes", 68));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Configura\xE7\xE3o", 79));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Invent?io", 69));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Carrinho", 87));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Habilidades", 83));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Equipamentos", 81));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Inf. B?icas", 86));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Cl?", 71));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Conf. Grupo", 80));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Conf. Contatos", 73));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Grupo", 90));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Contatos", 72));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Atalhos", 77));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Lista Emoticons", 76));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Bicho de Est.", 74));
  } else {
    this->m_windowCommands.push_back(std::pair<const char*, int>("Chat", 67));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Status", 65));
    this->m_windowCommands.push_back(std::pair<const char*, int>("DetailLevel", 68));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Option", 79));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Items", 69));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Merchant", 87));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Skill", 83));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Equipment", 81));
    this->m_windowCommands.push_back(std::pair<const char*, int>("BasicInfo", 86));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Guild", 71));
    this->m_windowCommands.push_back(std::pair<const char*, int>("PartySetting", 80));
    this->m_windowCommands.push_back(std::pair<const char*, int>("FriendOption", 73));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Messenger", 90));
    this->m_windowCommands.push_back(std::pair<const char*, int>("WhisperList", 72));
    this->m_windowCommands.push_back(std::pair<const char*, int>("Emotion", 77));
    this->m_windowCommands.push_back(std::pair<const char*, int>("EmotionList", 76));
    this->m_windowCommands.push_back(std::pair<const char*, int>("PetInfo", 74));
  }
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + C"));
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + A"));
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + D"));
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + O"));
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + E"));
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + W"));
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + S"));
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + Q"));
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + V"));
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + G"));
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + P"));
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + I"));
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + Z"));
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + H"));
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + M"));
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + L"));
  this->m_shortcutCommands.push_back(const_cast<char*>("Alt + J"));
}

union SessionShopMapDtor {
  /* 0000 */ std::map<int, SessionShop> m_shops;
  ~SessionShopMapDtor();
};

// OFFSET: 0x00DC5750
// FUNCTION: fn_48403
SessionShopMapDtor::~SessionShopMapDtor() {
  this->m_shops.~map();
}

// OFFSET: 0x00DC2B20
// FUNCTION: fn_22763
CSession::CSession()
  : m_launchPassCommandLine(false), m_channelCopId(CHANNEL_COP_GRAVITY), showCameraInfo(0), m_priorityClass(32), m_pingLiveSchedule(0),
    m_lastReceiveTick(0), m_lastSendTick(0), m_rodexSpamFilter(false), m_genderChangeBlocked(false), m_itemSlotActive(true),
    shapeShift(0), m_startTimeTicks(0), m_loginTimeTicks(0), sessionIndex(-1) {
  this->skyMapNames.clear();
  CItemInfoMgr::Create();
  CSpecialPopupMgr::Create();
  CRuneSystemMgr::Create();
  if (!CUserHotkeyMgr::Initialize()) {
    const char* captionText = OBFUSCATE_ARRAY_TEXT("Error", 0xED796785D1DF137FULL, char);
    MessageBoxA(nullptr, OBFUSCATE_ARRAY_TEXT("CUserHotkeyMgr::CreateInstance()", 0xF14F79170939C7F1ULL, char), captionText, MB_OK);
  }
  if (!CBarterMarketItemMgr::CreateInstance()) {
    const char* captionText = OBFUSCATE_ARRAY_TEXT("Error", 0xBF2B4B31397FF5A7ULL, char);
    MessageBoxA(nullptr, OBFUSCATE_ARRAY_TEXT("InstanceCBarterMarketItemMgr::CreateInstance()", 0xD97D5DBDBB2F2709ULL, char), captionText, MB_OK);
  }
  if (!CExpandedBarterMarketItemMgr::CreateInstance()) {
    const char* captionText = OBFUSCATE_ARRAY_TEXT("Error", 0x050505679903579BULL, char);
    MessageBoxA(nullptr, OBFUSCATE_ARRAY_TEXT("InstanceCBarterMarketItem2Mgr::CreateInstance()", 0x83EFBFBB37EDBDBDULL, char), captionText, MB_OK);
  }
  if (!CPetEvolutionMgr::Create()) {
    const char* captionText = OBFUSCATE_ARRAY_TEXT("Error", 0xAD075B8DB599F1CDULL, char);
    MessageBoxA(nullptr, OBFUSCATE_ARRAY_TEXT("CPetEvolutionMgr file Init", 0xDD3913D5D7F97BE1ULL, char), captionText, MB_OK);
  }
  if (!CAchievementMgr::CreateInstance()) {
    const char* captionText = OBFUSCATE_ARRAY_TEXT("Error", 0x39FF7FB50DEB998FULL, char);
    MessageBoxA(nullptr, OBFUSCATE_ARRAY_TEXT("CAchievementMgr file init", 0x2F8B0F37118D157FULL, char), captionText, MB_OK);
  }

  this->m_newRobeDrawOnTop = false;
  this->m_localMapMove = 0;
  this->m_swapEquipmentMode = 0;
  this->m_makeableDoram = 1;
  this->m_swapEquipmentTick = 0;
  CPrivateAirplaneMgr::Create();
  CCheckAttendanceMgr::Create();
  this->m_equipViewLook[9] = 0;
  this->extraInventorySlots = 0;
  CMapInfoMgr::Create();
  this->madogearType = MADOGEAR_TYPE_NONE;
  this->m_maxBaseLevel4th = 0;
  this->m_maxJobLevel4th = 0;
  CChangeMaterialMgr::CreateInstance();
  this->m_options.Clear();
  this->m_limitedSaleRequestTick = 0;
  this->m_damageSkinIndex = 0;
  this->m_damageSkinMode = DAMAGE_SKIN_DRIFT_OWNER_FACING;
  this->m_damageMillionUnit = 0;
  this->m_navigationPlayerMap[0] = '\0';
}

// OFFSET: 0x00DC61D0
// FUNCTION: fn_50447
CSession::~CSession() {
  CChangeMaterialMgr::DestroyInstance();
  CUserHotkeyMgr::Shutdown();
  CBarterMarketItemMgr::DestroyInstance();
  CExpandedBarterMarketItemMgr::DestroyInstance();
  this->m_prohibitionLog.clear();
  if (this->m_hotkeyScript != nullptr) {
    this->m_hotkeyScript->Close();
    delete this->m_hotkeyScript;
  }

  const int listCount = static_cast<int>(this->m_mapPosBounds.size());
  for (int i = 0; i < listCount; ++i) {
    this->m_mapPosLists[i].clear();
  }
  delete[] this->m_mapPosLists;

  if (g_serviceType == 0) {
    FreeEmbedFont();
  }
  CItemInfoMgr::Destroy();
  CPetEvolutionMgr::Destroy();
  CAchievementMgr::DestroyInstance();
  this->m_robeAlpha.clear();
  this->m_maxBaseLevel = 0;
  this->m_maxLevel = 0;
  this->m_maxBaseLevelExtend2 = 0;
  this->m_maxBaseLevelUpperJob = 0;
  this->m_maxBaseLevelHomun = 0;
  this->m_maxJobLevelNovice = 0;
  this->m_maxJobLevelSuperNovice = 0;
  this->m_maxJobLevelBase = 0;
  this->m_maxJobLevel2nd = 0;
  this->m_maxJobLevel3rd = 0;
  this->m_maxJobLevelExtend2 = 0;
  this->m_maxJobLevelUpperJob = 0;
  this->m_maxBaseLevelDoram = 0;
  this->m_maxJobLevelDoram = 0;
  CPrivateAirplaneMgr::Destroy();
  CCheckAttendanceMgr::Destroy();
  CTipBoxMgr::Destroy();
  this->m_default185LvAura = 0;
  this->m_default185LvAuraSub = 0;
  CSpecialPopupMgr::Destroy();
  CRuneSystemMgr::Destroy();
}

// OFFSET: 0x00DE7290
// FUNCTION: fn_23497
void CSession::LoadLuaDataFiles() {
  if (this->m_hotkeyScript == nullptr) {
    this->m_hotkeyScript = new LuaScript();
    this->m_hotkeyScript->Open();
  }

  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\ChangeDirectoryList", true, false);
  this->m_hotkeyScript->Load("Lua Files\\MsgString_KR", true, false);
  this->m_hotkeyScript->Load("Lua Files\\Common", true, false);
  this->m_hotkeyScript->Load("Lua Files\\wndInfo", true, false);
  this->m_hotkeyScript->Load("Lua Files\\HotKey", true, false);
  WIN32_FIND_DATAA findData;
  HANDLE find = FindFirstFileA("data", &findData);
  if (find == INVALID_HANDLE_VALUE) {
    CreateDirectoryA("data", nullptr);
  } else {
    FindClose(find);
  }

  this->m_hotkeyScript->Load("SaveData\\UserKeys", false, true);
  this->ResetHotkeySlots();
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\NPCIdentity", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\jobName_F", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\jobName", true, false);
  this->m_hotkeyScript->Load(OBFUSCATE_ARRAY("Lua Files\\DataInfo\\PetInfo", 0x35E5656B5DEDCD75ULL, char).Text(), true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\AccessoryId", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\accName_F", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\accName", true, false);
  std::string chatWndInfo("ChatWndInfo_U");
  chatWndInfo = "SaveData\\ChatWndInfo_U";
  if (!this->m_hotkeyScript->Load(chatWndInfo.c_str(), false, true)) {
    this->m_hotkeyScript->Load("Lua Files\\ChatWndInfo\\ChatWndInfo", true, false);
  } else if (!this->m_hotkeyScript->HasTable("ChatSubWnd_1")) {
    this->m_hotkeyScript->Load("Lua Files\\ChatWndInfo\\ChatWndInfo", true, false);
  }

  this->m_hotkeyScript->Load("Lua Files\\ChatWndInfo\\ChatWndInfo_F", true, false);
  if (this->m_hotkeyScript->GlobalInteger("CanDragWnd") == 1) {
    this->m_canDragWnd = true;
  } else {
    this->m_canDragWnd = false;
  }
  this->m_hotkeyScript->Load("Lua Files\\SkillInfoz\\jobinheritlist", true, false);
  this->m_hotkeyScript->Load("Lua Files\\SkillInfoz\\SkillID", true, false);
  this->m_hotkeyScript->Load(OBFUSCATE_ARRAY("Lua Files\\SkillInfoz\\SkillInfoList", 0x4941FD9F21BBB9FDULL, char).Text(), true, false);
  this->m_hotkeyScript->Load(OBFUSCATE_ARRAY("Lua Files\\SkillInfoz\\SkillDescript", 0x891B232D09451965ULL, char).Text(), true, false);
  this->m_hotkeyScript->Load("Lua Files\\SkillInfoz\\SkillDelayList", true, false);
  this->m_hotkeyScript->Load("Lua Files\\SkillInfoz\\SkillInfo_F", true, false);
  this->m_hotkeyScript->Load("Lua Files\\SkillInfoz\\skilltreeview", true, false);
  this->m_hotkeyScript->Load("Lua Files\\StateIcon\\EFSTIDs", true, false);
  this->m_hotkeyScript->Load(OBFUSCATE_ARRAY("Lua Files\\StateIcon\\StateIconInfo", 0x758F1D0B4F7705B9ULL, char).Text(), true, false);
  this->m_hotkeyScript->Load("Lua Files\\StateIcon\\StateIconInfo_F", true, false);
  this->m_hotkeyScript->Load("Lua Files\\StateIcon\\StateIconImgInfo", true, false);
  this->m_hotkeyScript->Load("System\\LuaFiles514\\OptionInfo", false, true);
  this->m_hotkeyScript->Load("Lua Files\\OptionInfo\\CmdInfo", true, false);
  this->m_hotkeyScript->Load("Lua Files\\OptionInfo\\OptionInfo_F", true, false);
  this->m_hotkeyScript->Load("SaveData\\OptionInfo", false, true);
  this->ApplySaveDataOptions();
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\SpriteRobeId", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\SpriteRobeName_F", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\SpriteRobeName", true, false);
  this->m_hotkeyScript->Load("Lua Files\\SprEditInfo\\2DLayerDir_F", true, false);
  this->m_hotkeyScript->Load("Lua Files\\SprEditInfo\\BigLayerDir_male", true, false);
  this->m_hotkeyScript->Load("Lua Files\\SprEditInfo\\BigLayerDir_female", true, false);
  this->m_hotkeyScript->Load("Lua Files\\SprEditInfo\\SmallLayerDir_male", true, false);
  this->m_hotkeyScript->Load("Lua Files\\SprEditInfo\\SmallLayerDir_female", true, false);
  if (this->m_hotkeyScript->Load("Lua Files\\SprEditInfo\\_New_2DLayerDir_F", true, false)) {
    this->m_hotkeyScript->Load("Lua Files\\SprEditInfo\\_New_BigLayerDir_male", true, false);
    this->m_hotkeyScript->Load("Lua Files\\SprEditInfo\\_New_BigLayerDir_female", true, false);
    this->m_hotkeyScript->Load("Lua Files\\SprEditInfo\\_New_SmallLayerDir_male", true, false);
    this->m_hotkeyScript->Load("Lua Files\\SprEditInfo\\_New_SmallLayerDir_female", true, false);
    this->m_newRobeDrawOnTop = true;
  } else {
    MessageBoxA(nullptr, "NO!! 2D_LAYER_NEW_TABLE", "알림", MB_OK);
  }

  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\PCJobName", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\PCJobNameGender_F", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\PCJobNameGender", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\NpcLocationRadius", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\NpcLocationRadius_F", true, false);
  this->m_hotkeyScript->Load("Lua Files\\EffectTool\\effectmsgid", true, false);
  this->m_hotkeyScript->Load("Lua Files\\EffectTool\\effectfunc", true, false);
  this->m_hotkeyScript->Load("Lua Files\\EffectTool\\EffectToolUtil_ver_2", true, false);
  this->m_hotkeyScript->Load("Lua Files\\SkillEffectInfo\\EffectID", true, false);
  this->m_hotkeyScript->Load("Lua Files\\SkillEffectInfo\\ActorState", true, false);
  this->m_hotkeyScript->Load("Lua Files\\SkillEffectInfo\\SkillEffectInfoList", true, false);
  this->m_hotkeyScript->Load("Lua Files\\SkillEffectInfo\\SkillEffectInfo_F", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\KafraMoveMapServiceList", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\KafraMoveMapServiceList_F", true, false);
  this->LoadNavigationScripts();
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\HelpMsgStr", true, false);
  this->m_hotkeyScript->Load(OBFUSCATE_ARRAY("Lua Files\\EntryQueue\\EntryQueueList", 0xD1413DBB01CD8B51ULL, char).Text(), true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\WeaponTable", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\WeaponTable_F", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\JobIdentity", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\ShadowTable", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\ShadowTable_F", true, false);
  g_worldViewMgr.Load(*this->m_hotkeyScript);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\EnumVAR", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\AddRandomOptionNameTable", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\AddRandomOption_F", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DressRoom\\Dress_f", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DressRoom\\jobDressList", true, false);
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\TitleTable", true, false);
  if (!this->m_hotkeyScript->Load("Lua Files\\HatEffectInfo\\HatEffectIDs", true, false)) {
    MessageBoxA(hWnd, "Fail to load HatEffectInfo\\HatEffectIDs.lua", "Error", MB_OK);
  }
  if (!this->m_hotkeyScript->Load("Lua Files\\HatEffectInfo\\EffectHatItemTable", true, false)) {
    MessageBoxA(hWnd, "Fail to load HatEffectInfo\\EffectHatItemTable.lua", "Error", MB_OK);
  }
  if (!this->m_hotkeyScript->Load("Lua Files\\HatEffectInfo\\HatEffectInfo", true, false)) {
    MessageBoxA(hWnd, "Fail to load HatEffectInfo\\HatEffectInfo.lua", "Error", MB_OK);
  }
  if (!this->m_hotkeyScript->Load("Lua Files\\HatEffectInfo\\FootPrintEffectInfo", true, false)) {
    MessageBoxA(hWnd, "Fail to load HatEffectInfo\\FootPrintEffectInfo.lua", "Error", MB_OK);
  }
  if (!this->m_hotkeyScript->Load("Lua Files\\HatEffectInfo\\HatEffect_F", true, false)) {
    MessageBoxA(hWnd, "Fail to load HatEffectInfo\\HatEffect_F.lua", "Error", MB_OK);
  }

  this->m_hotkeyScript->Load("Lua Files\\SignBoardList_F", true, false);
  this->m_hotkeyScript->Load(OBFUSCATE_ARRAY("Lua Files\\SignBoardList", 0x637B959D55771F69ULL, char).Text(), true, false);
  this->m_hotkeyScript->Load("Lua Files\\StylingShop\\StylingShopInfo_F", true, false);
  this->m_hotkeyScript->Load("Lua Files\\StylingShop\\StylingShopInfo", true, false);
  this->m_hotkeyScript->Load("Lua Files\\EffectTool\\ForceRenderEffect", true, false);
  this->m_hotkeyScript->Load("Lua Files\\OffsetItemPos\\OffsetItemPos_F", true, false);
  this->m_hotkeyScript->Load("Lua Files\\OffsetItemPos\\OffsetItemPos", true, false);
  this->m_hotkeyScript->Load(OBFUSCATE_ARRAY("Lua Files\\datainfo\\LapineDdukDDakBox", 0x2BAD156DE3E1F9D9ULL, char).Text(), true, false);
  this->m_hotkeyScript->Load(OBFUSCATE_ARRAY("Lua Files\\datainfo\\LapineUpgradeBox", 0x75ADC57D87EFBD8FULL, char).Text(), true, false);
  this->m_hotkeyScript->Load("Lua Files\\transparentItem\\transparentItem", true, false);
  this->m_hotkeyScript->Load("Lua Files\\transparentItem\\transparentItem_f", true, false);
  this->LoadRobeAlpha();
  this->LoadExternalSettings();
  this->m_hotkeyScript->Load("Lua Files\\DataInfo\\TB_Layer_Priority", true, false);
  this->m_hotkeyScript->Load("Lua Files\\datainfo\\tb_cashshop_banner", true, false);
  this->m_hotkeyScript->Load("Lua Files\\datainfo\\tb_stoveshop_banner", true, false);
  this->m_hotkeyScript->Load(OBFUSCATE_ARRAY("Lua Files\\Agit\\AgitConfig", 0xEDC74F6D13DF71EFULL, char).Text(), true, false);
  this->m_hotkeyScript->Load(OBFUSCATE_ARRAY("Lua Files\\Agit\\AgitConfig_F", 0xF161095D0DE18F95ULL, char).Text(), true, false);
  this->m_hotkeyScript->Load("Lua Files\\datainfo\\tb_checkAttendance_banner", true, false);
  this->m_hotkeyScript->Load(OBFUSCATE_ARRAY("Lua Files\\DamageSkin\\DamageSkinList", 0x0B7109397F6B1387ULL, char).Text(), true, false);
  this->m_hotkeyScript->Load(OBFUSCATE_ARRAY("Lua Files\\DamageSkin\\DamageSkinInfo", 0x03772763F96D9DA5ULL, char).Text(), true, false);
  this->m_hotkeyScript->Load(OBFUSCATE_ARRAY("Lua Files\\DamageSkin\\DamageSkinInfo_F", 0xC517FB932D95BB6DULL, char).Text(), true, false);
  g_cashEmotionMgr->LoadScripts();
  this->m_hotkeyScript->Load("Lua Files\\AdventureGuide\\AvailableJobList_F", true, false);
  this->m_hotkeyScript->Load("Lua Files\\AdventureGuide\\AvailableJobList", true, false);
}

// OFFSET: 0x00DE98B0
// FUNCTION: fn_23502
void CSession::InitResourceNameTables() {
  this->m_bodyJobNames.resize(28053, "초보자");
  this->m_bodyJobNames[0] = "초보자";
  this->m_bodyJobNames[26] = "산타";
  this->m_bodyJobNames[27] = "여름";
  this->m_bodyJobNames[28] = "한복";
  this->m_bodyJobNames[29] = "옥토버패스트";
  this->m_bodyJobNames[30] = "여름2";
  this->m_bodyJobNames[1] = "검사";
  this->m_bodyJobNames[2] = "마법사";
  this->m_bodyJobNames[3] = "궁수";
  this->m_bodyJobNames[4] = "성직자";
  this->m_bodyJobNames[5] = "상인";
  this->m_bodyJobNames[6] = "도둑";
  this->m_bodyJobNames[7] = "기사";
  this->m_bodyJobNames[8] = "프리스트";
  this->m_bodyJobNames[9] = "위저드";
  this->m_bodyJobNames[10] = "제철공";
  this->m_bodyJobNames[11] = "헌터";
  this->m_bodyJobNames[12] = "어세신";
  this->m_bodyJobNames[13] = "페코페코_기사";
  this->m_bodyJobNames[14] = "크루세이더";
  this->m_bodyJobNames[15] = "몽크";
  this->m_bodyJobNames[16] = "세이지";
  this->m_bodyJobNames[17] = "로그";
  this->m_bodyJobNames[18] = "연금술사";
  this->m_bodyJobNames[19] = "바드";
  this->m_bodyJobNames[20] = "무희";
  this->m_bodyJobNames[21] = "신페코크루세이더";
  this->m_bodyJobNames[23] = "슈퍼노비스";
  this->m_bodyJobNames[22] = "결혼";
  this->m_bodyJobNames[24] = "건너";
  this->m_bodyJobNames[25] = "닌자";
  this->m_bodyJobNames[164] = "두꺼비닌자";
  this->m_bodyJobNames[167] = "두꺼비소울링커";
  this->m_bodyJobNames[165] = "페코건너";
  this->m_bodyJobNames[166] = "페코검사";
  this->m_bodyJobNames[168] = "화이트스미스멧돼지";
  this->m_bodyJobNames[169] = "상인멧돼지";
  this->m_bodyJobNames[170] = "제네릭멧돼지";
  this->m_bodyJobNames[171] = "크리에이터멧돼지";
  this->m_bodyJobNames[172] = "타조궁수";
  this->m_bodyJobNames[173] = "권성포링";
  this->m_bodyJobNames[174] = "노비스포링";
  this->m_bodyJobNames[175] = "몽크알파카";
  this->m_bodyJobNames[176] = "복사알파카";
  this->m_bodyJobNames[177] = "슈라알파카";
  this->m_bodyJobNames[178] = "슈퍼노비스포링";
  this->m_bodyJobNames[179] = "아크비숍알파카";
  this->m_bodyJobNames[180] = "여우마법사";
  this->m_bodyJobNames[181] = "여우세이지";
  this->m_bodyJobNames[182] = "여우소서러";
  this->m_bodyJobNames[183] = "여우워록";
  this->m_bodyJobNames[184] = "여우위저드";
  this->m_bodyJobNames[185] = "여우프로페서";
  this->m_bodyJobNames[186] = "여우하이위저드";
  this->m_bodyJobNames[187] = "연금술사멧돼지";
  this->m_bodyJobNames[188] = "제철공멧돼지";
  this->m_bodyJobNames[189] = "챔피온알파카";
  this->m_bodyJobNames[190] = "켈베로스길로틴크로스";
  this->m_bodyJobNames[191] = "켈베로스도둑";
  this->m_bodyJobNames[192] = "켈베로스로그";
  this->m_bodyJobNames[193] = "켈베로스쉐도우체이서";
  this->m_bodyJobNames[194] = "켈베로스스토커";
  this->m_bodyJobNames[195] = "켈베로스어쎄신";
  this->m_bodyJobNames[196] = "켈베로스어쎄신크로스";
  this->m_bodyJobNames[197] = "타조무희";
  this->m_bodyJobNames[198] = "타조민스트럴";
  this->m_bodyJobNames[199] = "타조바드";
  this->m_bodyJobNames[200] = "타조스나이퍼";
  this->m_bodyJobNames[201] = "타조원더러";
  this->m_bodyJobNames[202] = "타조짚시";
  this->m_bodyJobNames[203] = "타조크라운";
  this->m_bodyJobNames[204] = "타조헌터";
  this->m_bodyJobNames[205] = "태권소년포링";
  this->m_bodyJobNames[206] = "프리스트알파카";
  this->m_bodyJobNames[207] = "하이프리스트알파카";
  this->m_bodyJobNames[208] = "노비스포링";
  this->m_bodyJobNames[209] = "페코검사";
  this->m_bodyJobNames[210] = "여우마법사";
  this->m_bodyJobNames[211] = "타조궁수";
  this->m_bodyJobNames[212] = "복사알파카";
  this->m_bodyJobNames[213] = "상인멧돼지";
  this->m_bodyJobNames[214] = "타조헌터";
  this->m_bodyJobNames[215] = "켈베로스어쎄신";
  this->m_bodyJobNames[216] = "몽크알파카";
  this->m_bodyJobNames[217] = "여우세이지";
  this->m_bodyJobNames[218] = "켈베로스로그";
  this->m_bodyJobNames[219] = "연금술사멧돼지";
  this->m_bodyJobNames[220] = "타조바드";
  this->m_bodyJobNames[221] = "타조무희";
  this->m_bodyJobNames[222] = "슈퍼노비스포링";
  this->m_bodyJobNames[223] = "여우워록";
  this->m_bodyJobNames[224] = "아크비숍알파카";
  this->m_bodyJobNames[225] = "켈베로스길로틴크로스";
  this->m_bodyJobNames[226] = "여우소서러";
  this->m_bodyJobNames[227] = "타조민스트럴";
  this->m_bodyJobNames[228] = "타조원더러";
  this->m_bodyJobNames[229] = "슈라알파카";
  this->m_bodyJobNames[230] = "제네릭멧돼지";
  this->m_bodyJobNames[232] = "켈베로스쉐도우체이서";
  this->m_bodyJobNames[233] = "노비스포링";
  this->m_bodyJobNames[234] = "페코검사";
  this->m_bodyJobNames[235] = "여우마법사";
  this->m_bodyJobNames[236] = "타조궁수";
  this->m_bodyJobNames[237] = "복사알파카";
  this->m_bodyJobNames[238] = "상인멧돼지";
  this->m_bodyJobNames[239] = "켈베로스도둑";
  this->m_bodyJobNames[231] = "켈베로스도둑";
  this->m_bodyJobNames[51] = "초보자";
  this->m_bodyJobNames[52] = "검사";
  this->m_bodyJobNames[53] = "마법사";
  this->m_bodyJobNames[54] = "궁수";
  this->m_bodyJobNames[55] = "성직자";
  this->m_bodyJobNames[56] = "상인";
  this->m_bodyJobNames[57] = "도둑";
  this->m_bodyJobNames[58] = "로드나이트";
  this->m_bodyJobNames[64] = "로드페코";
  this->m_bodyJobNames[60] = "하이위저드";
  this->m_bodyJobNames[61] = "화이트스미스";
  this->m_bodyJobNames[63] = "어쌔신크로스";
  this->m_bodyJobNames[59] = "하이프리";
  this->m_bodyJobNames[62] = "스나이퍼";
  this->m_bodyJobNames[68] = "스토커";
  this->m_bodyJobNames[67] = "프로페서";
  this->m_bodyJobNames[69] = "크리에이터";
  this->m_bodyJobNames[66] = "챔피온";
  this->m_bodyJobNames[70] = "클라운";
  this->m_bodyJobNames[71] = "집시";
  this->m_bodyJobNames[65] = "팔라딘";
  this->m_bodyJobNames[72] = "페코팔라딘";
  this->m_bodyJobNames[73] = "초보자";
  this->m_bodyJobNames[100] = "성직자";
  this->m_bodyJobNames[101] = "기사";
  this->m_bodyJobNames[102] = "세이지";
  this->m_bodyJobNames[74] = "검사";
  this->m_bodyJobNames[75] = "마법사";
  this->m_bodyJobNames[76] = "궁수";
  this->m_bodyJobNames[77] = "성직자";
  this->m_bodyJobNames[78] = "상인";
  this->m_bodyJobNames[79] = "도둑";
  this->m_bodyJobNames[80] = "기사";
  this->m_bodyJobNames[81] = "프리스트";
  this->m_bodyJobNames[82] = "위저드";
  this->m_bodyJobNames[83] = "제철공";
  this->m_bodyJobNames[84] = "헌터";
  this->m_bodyJobNames[85] = "어세신";
  this->m_bodyJobNames[86] = "페코페코_기사";
  this->m_bodyJobNames[87] = "크루세이더";
  this->m_bodyJobNames[88] = "몽크";
  this->m_bodyJobNames[89] = "세이지";
  this->m_bodyJobNames[90] = "로그";
  this->m_bodyJobNames[91] = "연금술사";
  this->m_bodyJobNames[92] = "바드";
  this->m_bodyJobNames[93] = "무희바지";
  this->m_bodyJobNames[94] = "구페코크루세이더";
  this->m_bodyJobNames[95] = "슈퍼노비스";
  this->m_bodyJobNames[96] = "태권소년";
  this->m_bodyJobNames[97] = "권성";
  this->m_bodyJobNames[98] = "권성융합";
  this->m_bodyJobNames[99] = "소울링커";
  this->m_bodyJobNames[104] = "룬나이트";
  this->m_bodyJobNames[110] = "룬나이트";
  this->m_bodyJobNames[130] = "룬나이트쁘띠";
  this->m_bodyJobNames[131] = "룬나이트쁘띠";
  this->m_bodyJobNames[159] = "룬나이트쁘띠";
  this->m_bodyJobNames[138] = "룬나이트쁘띠2";
  this->m_bodyJobNames[139] = "룬나이트쁘띠2";
  this->m_bodyJobNames[140] = "룬나이트쁘띠3";
  this->m_bodyJobNames[141] = "룬나이트쁘띠3";
  this->m_bodyJobNames[142] = "룬나이트쁘띠4";
  this->m_bodyJobNames[143] = "룬나이트쁘띠4";
  this->m_bodyJobNames[144] = "룬나이트쁘띠5";
  this->m_bodyJobNames[145] = "룬나이트쁘띠5";
  this->m_bodyJobNames[105] = "워록";
  this->m_bodyJobNames[111] = "워록";
  this->m_bodyJobNames[106] = "레인져";
  this->m_bodyJobNames[112] = "레인져";
  this->m_bodyJobNames[134] = "레인져늑대";
  this->m_bodyJobNames[135] = "레인져늑대";
  this->m_bodyJobNames[161] = "레인져늑대";
  this->m_bodyJobNames[107] = "아크비숍";
  this->m_bodyJobNames[113] = "아크비숍";
  this->m_bodyJobNames[108] = "미케닉";
  this->m_bodyJobNames[114] = "미케닉";
  this->m_bodyJobNames[136] = "마도기어";
  this->m_bodyJobNames[137] = "마도기어";
  this->m_bodyJobNames[162] = "마도기어";
  this->m_bodyJobNames[109] = "길로틴크로스";
  this->m_bodyJobNames[115] = "길로틴크로스";
  this->m_bodyJobNames[116] = "가드";
  this->m_bodyJobNames[123] = "가드";
  this->m_bodyJobNames[132] = "그리폰가드";
  this->m_bodyJobNames[133] = "그리폰가드";
  this->m_bodyJobNames[160] = "그리폰가드";
  this->m_bodyJobNames[117] = "소서러";
  this->m_bodyJobNames[124] = "소서러";
  this->m_bodyJobNames[118] = "민스트럴";
  this->m_bodyJobNames[125] = "민스트럴";
  this->m_bodyJobNames[119] = "원더러";
  this->m_bodyJobNames[126] = "원더러";
  this->m_bodyJobNames[120] = "슈라";
  this->m_bodyJobNames[127] = "슈라";
  this->m_bodyJobNames[121] = "제네릭";
  this->m_bodyJobNames[128] = "제네릭";
  this->m_bodyJobNames[122] = "쉐도우체이서";
  this->m_bodyJobNames[129] = "쉐도우체이서";
  this->m_bodyJobNames[146] = "룬나이트";
  this->m_bodyJobNames[147] = "워록";
  this->m_bodyJobNames[148] = "레인져";
  this->m_bodyJobNames[149] = "아크비숍";
  this->m_bodyJobNames[150] = "미케닉";
  this->m_bodyJobNames[151] = "길로틴크로스";
  this->m_bodyJobNames[152] = "가드";
  this->m_bodyJobNames[153] = "소서러";
  this->m_bodyJobNames[154] = "민스트럴";
  this->m_bodyJobNames[155] = "원더러";
  this->m_bodyJobNames[156] = "슈라";
  this->m_bodyJobNames[157] = "제네릭";
  this->m_bodyJobNames[158] = "쉐도우체이서";
  this->m_bodyJobNames[240] = "슈퍼노비스";
  this->m_bodyJobNames[241] = "슈퍼노비스";
  this->m_bodyJobNames[242] = "슈퍼노비스포링";
  this->m_bodyJobNames[243] = "슈퍼노비스포링";
  this->m_bodyJobNames[244] = "프리스트알파카";
  this->m_bodyJobNames[245] = "여우위저드";
  this->m_bodyJobNames[246] = "제철공멧돼지";
  this->m_bodyJobNames[247] = "미케닉멧돼지";
  this->m_bodyJobNames[255] = "미케닉멧돼지";
  this->m_bodyJobNames[248] = "타조레인져";
  this->m_bodyJobNames[256] = "타조레인져";
  this->m_bodyJobNames[249] = "사자기사";
  this->m_bodyJobNames[257] = "사자기사";
  this->m_bodyJobNames[250] = "사자로드나이트";
  this->m_bodyJobNames[251] = "사자로얄가드";
  this->m_bodyJobNames[258] = "사자로얄가드";
  this->m_bodyJobNames[252] = "사자룬나이트";
  this->m_bodyJobNames[259] = "사자룬나이트";
  this->m_bodyJobNames[253] = "사자크루세이더";
  this->m_bodyJobNames[260] = "사자크루세이더";
  this->m_bodyJobNames[254] = "사자팔라딘";
  this->m_bodyJobNames[261] = "kagerou";
  this->m_bodyJobNames[262] = "oboro";
  this->m_bodyJobNames[263] = "frog_kagerou";
  this->m_bodyJobNames[264] = "frog_oboro";
  this->m_bodyJobNames[265] = "rebellion";
  this->m_bodyJobNames[266] = "peco_rebellion";
  this->m_bodyJobNames[268] = "summoner";
  this->m_bodyJobNames[269] = "cart_summoner";
  this->m_bodyJobNames[270] = "summoner";
  this->m_bodyJobNames[271] = "cart_summoner";
  this->m_bodyJobNames[272] = "닌자";
  this->m_bodyJobNames[280] = "두꺼비닌자";
  this->m_bodyJobNames[273] = "kagerou";
  this->m_bodyJobNames[281] = "frog_kagerou";
  this->m_bodyJobNames[274] = "oboro";
  this->m_bodyJobNames[282] = "frog_oboro";
  this->m_bodyJobNames[275] = "태권소년";
  this->m_bodyJobNames[283] = "태권소년포링";
  this->m_bodyJobNames[276] = "권성";
  this->m_bodyJobNames[288] = "권성융합";
  this->m_bodyJobNames[284] = "권성포링";
  this->m_bodyJobNames[277] = "소울링커";
  this->m_bodyJobNames[285] = "두꺼비소울링커";
  this->m_bodyJobNames[278] = "건너";
  this->m_bodyJobNames[286] = "페코건너";
  this->m_bodyJobNames[279] = "rebellion";
  this->m_bodyJobNames[287] = "peco_rebellion";
  this->m_bodyJobNames[289] = "성제";
  this->m_bodyJobNames[290] = "소울리퍼";
  this->m_bodyJobNames[291] = "성제";
  this->m_bodyJobNames[292] = "소울리퍼";
  this->m_bodyJobNames[293] = "성제융합";
  this->m_bodyJobNames[294] = "성제융합";
  this->m_bodyJobNames[295] = "해태성제";
  this->m_bodyJobNames[296] = "해태소울리퍼";
  this->m_bodyJobNames[297] = "해태성제";
  this->m_bodyJobNames[298] = "해태소울리퍼";
  this->m_bodyJobNames[302] = "DRAGON_KNIGHT";
  this->m_bodyJobNames[315] = "DRAGON_KNIGHT_RIDING";
  this->m_bodyJobNames[330] = "DRAGON_KNIGHT_CHICKEN";
  this->m_bodyJobNames[308] = "IMPERIAL_GUARD";
  this->m_bodyJobNames[321] = "IMPERIAL_GUARD_RIDING";
  this->m_bodyJobNames[JT_IMPERIAL_GUARD_CHICKEN_SPRITE] = "IMPERIAL_GUARD_CHICKEN";
  this->m_bodyJobNames[305] = "ARCH_MAGE";
  this->m_bodyJobNames[318] = "ARCH_MAGE_RIDING";
  this->m_bodyJobNames[311] = "ELEMETAL_MASTER";
  this->m_bodyJobNames[324] = "ELEMETAL_MASTER_RIDING";
  this->m_bodyJobNames[307] = "WINDHAWK";
  this->m_bodyJobNames[328] = "WOLF_WINDHAWK";
  this->m_bodyJobNames[320] = "WINDHAWK_RIDING";
  this->m_bodyJobNames[313] = "TROUBADOUR";
  this->m_bodyJobNames[326] = "TROUBADOUR_RIDING";
  this->m_bodyJobNames[314] = "TROUVERE";
  this->m_bodyJobNames[327] = "TROUVERE_RIDING";
  this->m_bodyJobNames[306] = "CARDINAL";
  this->m_bodyJobNames[319] = "CARDINAL_RIDING";
  this->m_bodyJobNames[312] = "INQUISITOR";
  this->m_bodyJobNames[325] = "INQUISITOR_RIDING";
  this->m_bodyJobNames[309] = "BIOLO";
  this->m_bodyJobNames[322] = "BIOLO_RIDING";
  this->m_bodyJobNames[303] = "MEISTER";
  this->m_bodyJobNames[316] = "MEISTER_RIDING";
  this->m_bodyJobNames[329] = "MEISTER_MADOGEAR1";
  this->m_bodyJobNames[304] = "SHADOW_CROSS";
  this->m_bodyJobNames[317] = "SHADOW_CROSS_RIDING";
  this->m_bodyJobNames[310] = "ABYSS_CHASER";
  this->m_bodyJobNames[323] = "ABYSS_CHASER_RIDING";
  this->m_bodyJobNames[352] = "SKY_EMPEROR";
  this->m_bodyJobNames[366] = "SKY_EMPEROR2";
  this->m_bodyJobNames[359] = "SKY_EMPEROR_RIDING";
  this->m_bodyJobNames[353] = "SOUL_ASCETIC";
  this->m_bodyJobNames[360] = "SOUL_ASCETIC_RIDING";
  this->m_bodyJobNames[354] = "SHINKIRO";
  this->m_bodyJobNames[361] = "SHINKIRO_RIDING";
  this->m_bodyJobNames[355] = "SHIRANUI";
  this->m_bodyJobNames[362] = "SHIRANUI_RIDING";
  this->m_bodyJobNames[356] = "NIGHT_WATCH";
  this->m_bodyJobNames[363] = "NIGHT_WATCH_RIDING";
  this->m_bodyJobNames[357] = "HYPER_NOVICE";
  this->m_bodyJobNames[364] = "HYPER_NOVICE_RIDING";
  this->m_bodyJobNames[358] = "SPIRIT_HANDLER";
  this->m_bodyJobNames[365] = "SPIRIT_HANDLER_RIDING";
  this->m_bodyJobNames[401] = OBFUSCATE_ARRAY_SIZED("DRUID", 0xB39FA7917BCFBB8DULL).Text();
  this->m_bodyJobNames[402] = OBFUSCATE_ARRAY_KEYED("DRUID", 0x8D1D0FF1AF2B13F7ULL).Text();
  this->m_bodyJobNames[403] = OBFUSCATE_ARRAY_SIZED("KARNOS", 0x4F637DC51307B759ULL).Text();
  this->m_bodyJobNames[404] = OBFUSCATE_ARRAY_SIZED("KARNOS", 0x2DCB7567394DC1ABULL).Text();
  this->m_bodyJobNames[405] = OBFUSCATE_ARRAY_KEYED("ALITEA", 0x6BA1C1132F033B75ULL).Text();
  this->m_bodyJobNames[406] = OBFUSCATE_ARRAY_KEYED("WEREWOLF", 0xA12DAB392545D72FULL).Text();
  this->m_bodyJobNames[407] = OBFUSCATE_ARRAY_KEYED("WERERAPTOR", 0x33133B977BCD03CDULL).Text();
  this->m_bodyJobNames[408] = OBFUSCATE_ARRAY_SIZED("DRUID_RIDING", 0x2FEB8739E5975BD1ULL).Text();
  this->m_bodyJobNames[409] = OBFUSCATE_ARRAY_SIZED("KARNOS_RIDING", 0x39A39F87DD5F535BULL).Text();
  this->m_bodyJobNames[410] = OBFUSCATE_ARRAY("ALITEA_RIDING", 0x6FE153231D879777ULL, char).Text();
  this->m_imfNames.resize(28053, "초보자");
  this->m_imfNames[1] = "검사";
  this->m_imfNames[2] = "마법사";
  this->m_imfNames[3] = "궁수";
  this->m_imfNames[4] = "성직자";
  this->m_imfNames[5] = "상인";
  this->m_imfNames[6] = "도둑";
  this->m_imfNames[7] = "기사";
  this->m_imfNames[8] = "프리스트";
  this->m_imfNames[9] = "위저드";
  this->m_imfNames[10] = "제철공";
  this->m_imfNames[11] = "헌터";
  this->m_imfNames[12] = "어세신";
  this->m_imfNames[13] = "페코페코_기사";
  this->m_imfNames[14] = "크루세이더";
  this->m_imfNames[15] = "몽크";
  this->m_imfNames[16] = "세이지";
  this->m_imfNames[17] = "로그";
  this->m_imfNames[18] = "연금술사";
  this->m_imfNames[19] = "바드";
  this->m_imfNames[20] = "무희";
  this->m_imfNames[21] = "신페코크루세이더";
  this->m_imfNames[23] = "초보자";
  this->m_imfNames[22] = "결혼";
  this->m_imfNames[26] = "결혼";
  this->m_imfNames[27] = "결혼";
  this->m_imfNames[28] = "결혼";
  this->m_imfNames[29] = "결혼";
  this->m_imfNames[30] = "결혼";
  this->m_imfNames[24] = "건너";
  this->m_imfNames[25] = "닌자";
  this->m_imfNames[164] = "두꺼비닌자";
  this->m_imfNames[167] = "두꺼비소울링커";
  this->m_imfNames[165] = "페코건너";
  this->m_imfNames[166] = "페코페코_기사";
  this->m_imfNames[168] = "화이트스미스멧돼지";
  this->m_imfNames[169] = "상인멧돼지";
  this->m_imfNames[170] = "제네릭멧돼지";
  this->m_imfNames[171] = "크리에이터멧돼지";
  this->m_imfNames[172] = "타조궁수";
  this->m_imfNames[173] = "권성포링";
  this->m_imfNames[174] = "노비스포링";
  this->m_imfNames[175] = "몽크알파카";
  this->m_imfNames[176] = "복사알파카";
  this->m_imfNames[177] = "슈라알파카";
  this->m_imfNames[178] = "슈퍼노비스포링";
  this->m_imfNames[179] = "아크비숍알파카";
  this->m_imfNames[180] = "여우마법사";
  this->m_imfNames[181] = "여우세이지";
  this->m_imfNames[182] = "여우소서러";
  this->m_imfNames[183] = "여우워록";
  this->m_imfNames[184] = "여우위저드";
  this->m_imfNames[185] = "여우프로페서";
  this->m_imfNames[186] = "여우하이위저드";
  this->m_imfNames[187] = "연금술사멧돼지";
  this->m_imfNames[188] = "제철공멧돼지";
  this->m_imfNames[189] = "챔피온알파카";
  this->m_imfNames[190] = "켈베로스길로틴크로스";
  this->m_imfNames[191] = "켈베로스도둑";
  this->m_imfNames[192] = "켈베로스로그";
  this->m_imfNames[193] = "켈베로스쉐도우체이서";
  this->m_imfNames[194] = "켈베로스스토커";
  this->m_imfNames[195] = "켈베로스어쎄신";
  this->m_imfNames[196] = "켈베로스어쎄신크로스";
  this->m_imfNames[197] = "타조무희";
  this->m_imfNames[198] = "타조민스트럴";
  this->m_imfNames[199] = "타조바드";
  this->m_imfNames[200] = "타조스나이퍼";
  this->m_imfNames[201] = "타조원더러";
  this->m_imfNames[202] = "타조짚시";
  this->m_imfNames[203] = "타조크라운";
  this->m_imfNames[204] = "타조헌터";
  this->m_imfNames[205] = "태권소년포링";
  this->m_imfNames[206] = "프리스트알파카";
  this->m_imfNames[207] = "하이프리스트알파카";
  this->m_imfNames[208] = "노비스포링";
  this->m_imfNames[209] = "페코페코_기사";
  this->m_imfNames[210] = "여우마법사";
  this->m_imfNames[211] = "타조궁수";
  this->m_imfNames[212] = "복사알파카";
  this->m_imfNames[213] = "상인멧돼지";
  this->m_imfNames[214] = "타조헌터";
  this->m_imfNames[215] = "켈베로스어쎄신";
  this->m_imfNames[216] = "몽크알파카";
  this->m_imfNames[217] = "여우세이지";
  this->m_imfNames[218] = "켈베로스로그";
  this->m_imfNames[219] = "연금술사멧돼지";
  this->m_imfNames[220] = "타조바드";
  this->m_imfNames[221] = "타조무희";
  this->m_imfNames[222] = "슈퍼노비스포링";
  this->m_imfNames[223] = "여우워록";
  this->m_imfNames[224] = "아크비숍알파카";
  this->m_imfNames[225] = "켈베로스길로틴크로스";
  this->m_imfNames[226] = "여우소서러";
  this->m_imfNames[227] = "타조민스트럴";
  this->m_imfNames[228] = "타조원더러";
  this->m_imfNames[229] = "슈라알파카";
  this->m_imfNames[230] = "제네릭멧돼지";
  this->m_imfNames[232] = "켈베로스쉐도우체이서";
  this->m_imfNames[233] = "노비스포링";
  this->m_imfNames[234] = "페코페코_기사";
  this->m_imfNames[235] = "여우마법사";
  this->m_imfNames[236] = "타조궁수";
  this->m_imfNames[237] = "복사알파카";
  this->m_imfNames[238] = "상인멧돼지";
  this->m_imfNames[239] = "켈베로스도둑";
  this->m_imfNames[231] = "켈베로스도둑";
  this->m_imfNames[51] = "초보자";
  this->m_imfNames[52] = "검사";
  this->m_imfNames[53] = "마법사";
  this->m_imfNames[54] = "궁수";
  this->m_imfNames[55] = "성직자";
  this->m_imfNames[56] = "상인";
  this->m_imfNames[57] = "도둑";
  this->m_imfNames[58] = "기사";
  this->m_imfNames[59] = "프리스트";
  this->m_imfNames[60] = "하이위저드";
  this->m_imfNames[61] = "제철공";
  this->m_imfNames[62] = "헌터";
  this->m_imfNames[63] = "어세신크로스";
  this->m_imfNames[64] = "페코페코_기사";
  this->m_imfNames[65] = "크루세이더";
  this->m_imfNames[66] = "몽크";
  this->m_imfNames[67] = "세이지";
  this->m_imfNames[68] = "로그";
  this->m_imfNames[69] = "연금술사";
  this->m_imfNames[70] = "바드";
  this->m_imfNames[71] = "무희";
  this->m_imfNames[72] = "신페코크루세이더";
  this->m_imfNames[73] = "초보자";
  this->m_imfNames[74] = "검사";
  this->m_imfNames[75] = "마법사";
  this->m_imfNames[76] = "궁수";
  this->m_imfNames[77] = "성직자";
  this->m_imfNames[78] = "상인";
  this->m_imfNames[79] = "도둑";
  this->m_imfNames[80] = "기사";
  this->m_imfNames[81] = "프리스트";
  this->m_imfNames[82] = "위저드";
  this->m_imfNames[83] = "제철공";
  this->m_imfNames[84] = "헌터";
  this->m_imfNames[85] = "어세신";
  this->m_imfNames[86] = "페코페코_기사";
  this->m_imfNames[87] = "크루세이더";
  this->m_imfNames[88] = "몽크";
  this->m_imfNames[89] = "세이지";
  this->m_imfNames[90] = "로그";
  this->m_imfNames[91] = "연금술사";
  this->m_imfNames[92] = "바드";
  this->m_imfNames[93] = "무희";
  this->m_imfNames[94] = "신페코크루세이더";
  this->m_imfNames[95] = "초보자";
  this->m_imfNames[96] = "태권소년";
  this->m_imfNames[97] = "태권소년";
  this->m_imfNames[98] = "태권소년";
  this->m_imfNames[99] = "위저드";
  this->m_imfNames[100] = "성직자";
  this->m_imfNames[101] = "기사";
  this->m_imfNames[102] = "세이지";
  this->m_imfNames[104] = "기사";
  this->m_imfNames[110] = "기사";
  this->m_imfNames[130] = "페코페코_기사";
  this->m_imfNames[131] = "페코페코_기사";
  this->m_imfNames[159] = "페코페코_기사";
  this->m_imfNames[138] = "페코페코_기사";
  this->m_imfNames[139] = "페코페코_기사";
  this->m_imfNames[140] = "페코페코_기사";
  this->m_imfNames[141] = "페코페코_기사";
  this->m_imfNames[142] = "페코페코_기사";
  this->m_imfNames[143] = "페코페코_기사";
  this->m_imfNames[144] = "페코페코_기사";
  this->m_imfNames[145] = "페코페코_기사";
  this->m_imfNames[107] = "프리스트";
  this->m_imfNames[113] = "프리스트";
  this->m_imfNames[105] = "워록";
  this->m_imfNames[111] = "워록";
  this->m_imfNames[108] = "마도기어";
  this->m_imfNames[114] = "마도기어";
  this->m_imfNames[136] = "마도기어";
  this->m_imfNames[137] = "마도기어";
  this->m_imfNames[162] = "마도기어";
  this->m_imfNames[106] = "헌터";
  this->m_imfNames[112] = "헌터";
  this->m_imfNames[134] = "레인져늑대";
  this->m_imfNames[135] = "레인져늑대";
  this->m_imfNames[161] = "레인져늑대";
  this->m_imfNames[109] = "어세신크로스";
  this->m_imfNames[115] = "어세신크로스";
  this->m_imfNames[123] = "가드";
  this->m_imfNames[116] = "크루세이더";
  this->m_imfNames[120] = "몽크";
  this->m_imfNames[127] = "몽크";
  this->m_imfNames[117] = "프로페서";
  this->m_imfNames[124] = "프로페서";
  this->m_imfNames[122] = "로그";
  this->m_imfNames[129] = "로그";
  this->m_imfNames[121] = "연금술사";
  this->m_imfNames[128] = "연금술사";
  this->m_imfNames[119] = "무희";
  this->m_imfNames[126] = "무희";
  this->m_imfNames[118] = "바드";
  this->m_imfNames[125] = "바드";
  this->m_imfNames[132] = "신페코크루세이더";
  this->m_imfNames[133] = "신페코크루세이더";
  this->m_imfNames[160] = "신페코크루세이더";
  this->m_imfNames[146] = "기사";
  this->m_imfNames[147] = "위저드";
  this->m_imfNames[148] = "헌터";
  this->m_imfNames[149] = "프리스트";
  this->m_imfNames[150] = "마도기어";
  this->m_imfNames[151] = "어세신크로스";
  this->m_imfNames[152] = "가드";
  this->m_imfNames[153] = "프로페서";
  this->m_imfNames[154] = "바드";
  this->m_imfNames[155] = "무희";
  this->m_imfNames[156] = "몽크";
  this->m_imfNames[157] = "연금술사";
  this->m_imfNames[158] = "로그";
  this->m_imfNames[240] = "초보자";
  this->m_imfNames[241] = "초보자";
  this->m_imfNames[242] = "슈퍼노비스포링";
  this->m_imfNames[243] = "슈퍼노비스포링";
  this->m_imfNames[244] = "프리스트알파카";
  this->m_imfNames[245] = "여우위저드";
  this->m_imfNames[246] = "제철공멧돼지";
  this->m_imfNames[247] = "마도기어";
  this->m_imfNames[255] = "마도기어";
  this->m_imfNames[248] = "타조레인져";
  this->m_imfNames[256] = "타조레인져";
  this->m_imfNames[249] = "사자기사";
  this->m_imfNames[257] = "사자기사";
  this->m_imfNames[250] = "사자로드나이트";
  this->m_imfNames[251] = "사자로얄가드";
  this->m_imfNames[258] = "사자로얄가드";
  this->m_imfNames[252] = "사자룬나이트";
  this->m_imfNames[259] = "사자룬나이트";
  this->m_imfNames[253] = "사자크루세이더";
  this->m_imfNames[260] = "사자크루세이더";
  this->m_imfNames[254] = "사자팔라딘";
  this->m_imfNames[261] = "닌자";
  this->m_imfNames[262] = "닌자";
  this->m_imfNames[263] = "frog_kagerou";
  this->m_imfNames[264] = "frog_oboro";
  this->m_imfNames[265] = "rebellion";
  this->m_imfNames[266] = "peco_rebellion";
  this->m_imfNames[268] = "summoner";
  this->m_imfNames[269] = "cart_summoner";
  this->m_imfNames[270] = "summoner";
  this->m_imfNames[271] = "cart_summoner";
  this->m_imfNames[272] = "닌자";
  this->m_imfNames[280] = "두꺼비닌자";
  this->m_imfNames[273] = "닌자";
  this->m_imfNames[281] = "frog_kagerou";
  this->m_imfNames[274] = "닌자";
  this->m_imfNames[282] = "frog_oboro";
  this->m_imfNames[275] = "태권소년";
  this->m_imfNames[283] = "태권소년포링";
  this->m_imfNames[276] = "태권소년";
  this->m_imfNames[288] = "태권소년";
  this->m_imfNames[284] = "권성포링";
  this->m_imfNames[277] = "위저드";
  this->m_imfNames[285] = "두꺼비소울링커";
  this->m_imfNames[278] = "건너";
  this->m_imfNames[286] = "페코건너";
  this->m_imfNames[279] = "rebellion";
  this->m_imfNames[287] = "peco_rebellion";
  this->m_imfNames[289] = "태권소년";
  this->m_imfNames[290] = "위저드";
  this->m_imfNames[291] = "태권소년";
  this->m_imfNames[292] = "위저드";
  this->m_imfNames[293] = "태권소년";
  this->m_imfNames[294] = "태권소년";
  this->m_imfNames[295] = "태권소년";
  this->m_imfNames[296] = "태권소년";
  this->m_imfNames[297] = "태권소년";
  this->m_imfNames[298] = "태권소년";
  this->m_imfNames[302] = "기사";
  this->m_imfNames[308] = "크루세이더";
  this->m_imfNames[305] = "워록";
  this->m_imfNames[318] = "워록";
  this->m_imfNames[311] = "프로페서";
  this->m_imfNames[324] = "프로페서";
  this->m_imfNames[307] = "WINDHAWK";
  this->m_imfNames[328] = "WOLF_WINDHAWK";
  this->m_imfNames[320] = "WINDHAWK_RIDING";
  this->m_imfNames[313] = "TROUBADOUR";
  this->m_imfNames[326] = "TROUBADOUR_RIDING";
  this->m_imfNames[314] = "TROUVERE";
  this->m_imfNames[327] = "TROUVERE_RIDING";
  this->m_imfNames[306] = "CARDINAL";
  this->m_imfNames[319] = "CARDINAL_RIDING";
  this->m_imfNames[312] = "INQUISITOR";
  this->m_imfNames[325] = "INQUISITOR_RIDING";
  this->m_imfNames[309] = "BIOLO";
  this->m_imfNames[322] = "BIOLO_RIDING";
  this->m_imfNames[303] = "MEISTER";
  this->m_imfNames[316] = "MEISTER_RIDING";
  this->m_imfNames[329] = "MEISTER_MADOGEAR1";
  this->m_imfNames[302] = "DRAGON_KNIGHT";
  this->m_imfNames[315] = "DRAGON_KNIGHT_RIDING";
  this->m_imfNames[330] = "DRAGON_KNIGHT_CHICKEN";
  this->m_imfNames[308] = "IMPERIAL_GUARD";
  this->m_imfNames[321] = "IMPERIAL_GUARD_RIDING";
  this->m_imfNames[JT_IMPERIAL_GUARD_CHICKEN_SPRITE] = "IMPERIAL_GUARD_CHICKEN";
  this->m_imfNames[304] = "SHADOW_CROSS";
  this->m_imfNames[317] = "SHADOW_CROSS_RIDING";
  this->m_imfNames[310] = "ABYSS_CHASER";
  this->m_imfNames[323] = "ABYSS_CHASER_RIDING";
  this->m_imfNames[352] = "SKY_EMPEROR";
  this->m_imfNames[366] = "SKY_EMPEROR2";
  this->m_imfNames[359] = "SKY_EMPEROR_RIDING";
  this->m_imfNames[353] = "SOUL_ASCETIC";
  this->m_imfNames[360] = "SOUL_ASCETIC_RIDING";
  this->m_imfNames[354] = "SHINKIRO";
  this->m_imfNames[361] = "SHINKIRO_RIDING";
  this->m_imfNames[355] = "SHIRANUI";
  this->m_imfNames[362] = "SHIRANUI_RIDING";
  this->m_imfNames[356] = "NIGHT_WATCH";
  this->m_imfNames[363] = "NIGHT_WATCH_RIDING";
  this->m_imfNames[357] = "HYPER_NOVICE";
  this->m_imfNames[364] = "HYPER_NOVICE_RIDING";
  this->m_imfNames[358] = "SPIRIT_HANDLER";
  this->m_imfNames[365] = "SPIRIT_HANDLER_RIDING";
  this->m_imfNames[401] = "DRUID";
  this->m_imfNames[402] = "DRUID";
  this->m_imfNames[403] = "KARNOS";
  this->m_imfNames[404] = "KARNOS";
  this->m_imfNames[405] = "ALITEA";
  this->m_imfNames[406] = "WEREWOLF";
  this->m_imfNames[407] = "WERERAPTOR";
  this->m_imfNames[408] = "DRUID_RIDING";
  this->m_imfNames[409] = "KARNOS_RIDING";
  this->m_imfNames[410] = "ALITEA_RIDING";
  this->m_sexNames.resize(2, "여");
  this->m_sexNames[0] = "여";
  this->m_sexNames[1] = "남";
  this->m_humanMaleHeadNames.resize(46, "2");
  this->m_humanMaleHeadNames[0] = "2";
  this->m_humanMaleHeadNames[1] = "2";
  this->m_humanMaleHeadNames[2] = "1";
  this->m_humanMaleHeadNames[3] = "7";
  this->m_humanMaleHeadNames[4] = "5";
  this->m_humanMaleHeadNames[5] = "4";
  this->m_humanMaleHeadNames[6] = "3";
  this->m_humanMaleHeadNames[7] = "6";
  this->m_humanMaleHeadNames[8] = "8";
  this->m_humanMaleHeadNames[9] = "9";
  this->m_humanMaleHeadNames[10] = "10";
  this->m_humanMaleHeadNames[11] = "12";
  this->m_humanMaleHeadNames[12] = "11";
  this->m_humanMaleHeadNames[13] = "13";
  this->m_humanMaleHeadNames[14] = "14";
  this->m_humanMaleHeadNames[15] = "15";
  this->m_humanMaleHeadNames[16] = "16";
  this->m_humanMaleHeadNames[17] = "17";
  this->m_humanMaleHeadNames[18] = "18";
  this->m_humanMaleHeadNames[19] = "19";
  this->m_humanMaleHeadNames[20] = "20";
  this->m_humanMaleHeadNames[21] = "21";
  this->m_humanMaleHeadNames[22] = "22";
  this->m_humanMaleHeadNames[23] = "23";
  this->m_humanMaleHeadNames[24] = "24";
  this->m_humanMaleHeadNames[25] = "25";
  this->m_humanMaleHeadNames[26] = "26";
  this->m_humanMaleHeadNames[27] = "27";
  this->m_humanMaleHeadNames[28] = "28";
  this->m_humanMaleHeadNames[29] = "29";
  this->m_humanMaleHeadNames[30] = "30";
  this->m_humanMaleHeadNames[31] = "31";
  this->m_humanMaleHeadNames[32] = "32";
  this->m_humanMaleHeadNames[33] = "33";
  this->m_humanMaleHeadNames[34] = "34";
  this->m_humanMaleHeadNames[35] = "35";
  this->m_humanMaleHeadNames[36] = "36";
  this->m_humanMaleHeadNames[37] = "37";
  this->m_humanMaleHeadNames[38] = "38";
  this->m_humanMaleHeadNames[39] = "39";
  this->m_humanMaleHeadNames[40] = "40";
  this->m_humanMaleHeadNames[41] = "41";
  this->m_humanMaleHeadNames[42] = "42";
  this->m_humanMaleHeadNames[43] = "43";
  this->m_humanMaleHeadNames[44] = "44";
  this->m_humanMaleHeadNames[45] = "45";
  this->m_humanFemaleHeadNames.resize(46, "2");
  this->m_humanFemaleHeadNames[0] = "2";
  this->m_humanFemaleHeadNames[1] = "2";
  this->m_humanFemaleHeadNames[2] = "4";
  this->m_humanFemaleHeadNames[3] = "7";
  this->m_humanFemaleHeadNames[4] = "1";
  this->m_humanFemaleHeadNames[5] = "5";
  this->m_humanFemaleHeadNames[6] = "3";
  this->m_humanFemaleHeadNames[7] = "6";
  this->m_humanFemaleHeadNames[8] = "12";
  this->m_humanFemaleHeadNames[9] = "10";
  this->m_humanFemaleHeadNames[10] = "9";
  this->m_humanFemaleHeadNames[11] = "11";
  this->m_humanFemaleHeadNames[12] = "8";
  this->m_humanFemaleHeadNames[13] = "13";
  this->m_humanFemaleHeadNames[14] = "14";
  this->m_humanFemaleHeadNames[15] = "15";
  this->m_humanFemaleHeadNames[16] = "16";
  this->m_humanFemaleHeadNames[17] = "17";
  this->m_humanFemaleHeadNames[18] = "18";
  this->m_humanFemaleHeadNames[19] = "19";
  this->m_humanFemaleHeadNames[20] = "20";
  this->m_humanFemaleHeadNames[21] = "21";
  this->m_humanFemaleHeadNames[22] = "22";
  this->m_humanFemaleHeadNames[23] = "23";
  this->m_humanFemaleHeadNames[24] = "24";
  this->m_humanFemaleHeadNames[25] = "25";
  this->m_humanFemaleHeadNames[26] = "26";
  this->m_humanFemaleHeadNames[27] = "27";
  this->m_humanFemaleHeadNames[28] = "28";
  this->m_humanFemaleHeadNames[29] = "29";
  this->m_humanFemaleHeadNames[30] = "30";
  this->m_humanFemaleHeadNames[31] = "31";
  this->m_humanFemaleHeadNames[32] = "32";
  this->m_humanFemaleHeadNames[33] = "33";
  this->m_humanFemaleHeadNames[34] = "34";
  this->m_humanFemaleHeadNames[35] = "35";
  this->m_humanFemaleHeadNames[36] = "36";
  this->m_humanFemaleHeadNames[37] = "37";
  this->m_humanFemaleHeadNames[38] = "38";
  this->m_humanFemaleHeadNames[39] = "39";
  this->m_humanFemaleHeadNames[40] = "40";
  this->m_humanFemaleHeadNames[41] = "41";
  this->m_humanFemaleHeadNames[42] = "42";
  this->m_humanFemaleHeadNames[43] = "43";
  this->m_humanFemaleHeadNames[44] = "44";
  this->m_humanFemaleHeadNames[45] = "45";
  this->m_doramMaleHeadNames.resize(11, "1");
  this->m_doramMaleHeadNames[1] = "1";
  this->m_doramMaleHeadNames[2] = "2";
  this->m_doramMaleHeadNames[3] = "3";
  this->m_doramMaleHeadNames[4] = "4";
  this->m_doramMaleHeadNames[5] = "5";
  this->m_doramMaleHeadNames[6] = "6";
  this->m_doramMaleHeadNames[7] = "7";
  this->m_doramMaleHeadNames[8] = "8";
  this->m_doramMaleHeadNames[9] = "9";
  this->m_doramMaleHeadNames[10] = "10";
  this->m_doramFemaleHeadNames.resize(11, "1");
  this->m_doramFemaleHeadNames[1] = "1";
  this->m_doramFemaleHeadNames[2] = "2";
  this->m_doramFemaleHeadNames[3] = "3";
  this->m_doramFemaleHeadNames[4] = "4";
  this->m_doramFemaleHeadNames[5] = "5";
  this->m_doramFemaleHeadNames[6] = "6";
  this->m_doramFemaleHeadNames[7] = "7";
  this->m_doramFemaleHeadNames[8] = "8";
  this->m_doramFemaleHeadNames[9] = "9";
  this->m_doramFemaleHeadNames[10] = "10";
  this->m_accessoryNames.resize(3000, "_병아리모자");
  this->m_accessoryNames[0] = "";
  for (int index = 1; index < 3000; ++index) {
    const char* name = nullptr;
    if (this->m_hotkeyScript->Call(std::string("ReqAccName"), "d>s", index, &name)) {
      this->m_accessoryNames[index] = name;
    }
  }
  this->m_shieldJobNames.resize(28053, OBFUSCATE_ARRAY("초보자\\초보자", 0x234977DDB54BC71DULL, char).Text());
  this->m_shieldJobNames[0] = OBFUSCATE_ARRAY_SIZED("초보자\\초보자", 0xEF6D1D893F2B2DC5ULL).Text();
  this->m_shieldJobNames[1] = OBFUSCATE_ARRAY_SIZED("검사\\검사", 0xE55723712993051DULL).Text();
  this->m_shieldJobNames[2] = OBFUSCATE_ARRAY_SIZED("마법사\\마법사", 0x793F370985ED674FULL).Text();
  this->m_shieldJobNames[3] = OBFUSCATE_ARRAY_KEYED("궁수\\궁수", 0xCB1D253B7FE1F563ULL).Text();
  this->m_shieldJobNames[4] = OBFUSCATE_ARRAY("성직자\\성직자", 0x7115D9F973F913C9ULL, char).Text();
  this->m_shieldJobNames[5] = OBFUSCATE_ARRAY_SIZED("상인\\상인", 0x7321C3814F8799E1ULL).Text();
  this->m_shieldJobNames[6] = OBFUSCATE_ARRAY_SIZED("도둑\\도둑", 0x7941D76335CFA14FULL).Text();
  this->m_shieldJobNames[7] = OBFUSCATE_ARRAY("기사\\기사", 0x0F15B16B5BAFD57FULL, char).Text();
  this->m_shieldJobNames[8] = OBFUSCATE_ARRAY("프리스트\\프리스트", 0x7DE349D717D7F123ULL, char).Text();
  this->m_shieldJobNames[9] = OBFUSCATE_ARRAY_SIZED("위저드\\위저드", 0x9FED7DA189490D5DULL).Text();
  this->m_shieldJobNames[10] = OBFUSCATE_ARRAY_SIZED("제철공\\제철공", 0x452FEF0D7FC95565ULL).Text();
  this->m_shieldJobNames[11] = OBFUSCATE_ARRAY("헌터\\헌터", 0xF3CB6F7711A71B6DULL, char).Text();
  this->m_shieldJobNames[12] = OBFUSCATE_ARRAY_SIZED("어세신\\어세신", 0x839B27DF8F5967B3ULL).Text();
  this->m_shieldJobNames[13] = OBFUSCATE_ARRAY_KEYED("페코페코_기사\\페코페코_기사", 0x0F41EBBDA32D1B17ULL).Text();
  this->m_shieldJobNames[14] = OBFUSCATE_ARRAY_SIZED("크루세이더\\크루세이더", 0x2D51E3B7236175EDULL).Text();
  this->m_shieldJobNames[15] = OBFUSCATE_ARRAY_SIZED("몽크\\몽크", 0x176F138D5DD7F365ULL).Text();
  this->m_shieldJobNames[16] = OBFUSCATE_ARRAY("세이지\\세이지", 0xFBD599E117C547C1ULL, char).Text();
  this->m_shieldJobNames[17] = OBFUSCATE_ARRAY_SIZED("로그\\로그", 0x192D654D29337BE5ULL).Text();
  this->m_shieldJobNames[18] = OBFUSCATE_ARRAY_SIZED("연금술사\\연금술사", 0xB3E307A5F753D5E3ULL).Text();
  this->m_shieldJobNames[19] = OBFUSCATE_ARRAY_SIZED("바드\\바드", 0x79E915E9AF6F55DDULL).Text();
  this->m_shieldJobNames[20] = OBFUSCATE_ARRAY_KEYED("무희\\무희", 0xB7AFBD2FD9FD7501ULL).Text();
  this->m_shieldJobNames[21] = OBFUSCATE_ARRAY_SIZED("신페코크루세이더\\신페코크루세이더", 0x6BDF334F2BFDAD51ULL).Text();
  this->m_shieldJobNames[23] = OBFUSCATE_ARRAY_SIZED("초보자\\초보자", 0x674D9F3975573D41ULL).Text();
  this->m_shieldJobNames[22] = OBFUSCATE_ARRAY("결혼\\결혼", 0x0B23D10F2F49D72BULL, char).Text();
  this->m_shieldJobNames[26] = OBFUSCATE_ARRAY("결혼\\결혼", 0x136F2F9915D1DBCFULL, char).Text();
  this->m_shieldJobNames[27] = OBFUSCATE_ARRAY("결혼\\결혼", 0x114901C7E37F6D49ULL, char).Text();
  this->m_shieldJobNames[28] = OBFUSCATE_ARRAY_SIZED("결혼\\결혼", 0x7D5D0F110B6B8371ULL).Text();
  this->m_shieldJobNames[29] = OBFUSCATE_ARRAY_KEYED("결혼\\결혼", 0xADC51BF9C98B413DULL).Text();
  this->m_shieldJobNames[30] = OBFUSCATE_ARRAY_KEYED("결혼\\결혼", 0xDF8117FF49CFF551ULL).Text();
  this->m_shieldJobNames[24] = OBFUSCATE_ARRAY_SIZED("건너\\건너", 0x87E3D1C50D572DEFULL).Text();
  this->m_shieldJobNames[25] = OBFUSCATE_ARRAY_KEYED("닌자\\닌자", 0x51BB39B763BBBD8DULL).Text();
  this->m_shieldJobNames[164] = OBFUSCATE_ARRAY_SIZED("닌자\\닌자", 0xDB27CB557D038759ULL).Text();
  this->m_shieldJobNames[167] = OBFUSCATE_ARRAY("위저드\\위저드", 0x3FA3AFA7035DE3FFULL, char).Text();
  this->m_shieldJobNames[165] = OBFUSCATE_ARRAY_SIZED("건너\\건너", 0x0399459DAF454F0FULL).Text();
  this->m_shieldJobNames[166] = OBFUSCATE_ARRAY_SIZED("검사\\검사", 0xD5A78DB38D8DAFABULL).Text();
  this->m_shieldJobNames[168] = OBFUSCATE_ARRAY_SIZED("제철공\\제철공", 0xA597A7E7492B39D5ULL).Text();
  this->m_shieldJobNames[169] = OBFUSCATE_ARRAY_SIZED("상인\\상인", 0xFFABE3D5D1BBEF73ULL).Text();
  this->m_shieldJobNames[170] = OBFUSCATE_ARRAY_KEYED("연금술사\\연금술사", 0xC70319B5EB61598FULL).Text();
  this->m_shieldJobNames[171] = OBFUSCATE_ARRAY_SIZED("연금술사\\연금술사", 0x0B8745519B1F95D7ULL).Text();
  this->m_shieldJobNames[172] = OBFUSCATE_ARRAY_SIZED("궁수\\궁수", 0x8783C33941E15117ULL).Text();
  this->m_shieldJobNames[173] = OBFUSCATE_ARRAY_KEYED("태권소년\\태권소년", 0x271B45771F83DD9FULL).Text();
  this->m_shieldJobNames[174] = OBFUSCATE_ARRAY_SIZED("초보자\\초보자", 0xC1BB8111EDD183E1ULL).Text();
  this->m_shieldJobNames[175] = OBFUSCATE_ARRAY("몽크\\몽크", 0x1767DDE18D779D8BULL, char).Text();
  this->m_shieldJobNames[176] = OBFUSCATE_ARRAY("성직자\\성직자", 0x01CB4F1DF9D3F931ULL, char).Text();
  this->m_shieldJobNames[177] = OBFUSCATE_ARRAY_KEYED("몽크\\몽크", 0xC5B1BBCD9BC9C997ULL).Text();
  this->m_shieldJobNames[178] = OBFUSCATE_ARRAY_KEYED("초보자\\초보자", 0x792FFD1325418FB5ULL).Text();
  this->m_shieldJobNames[179] = OBFUSCATE_ARRAY_KEYED("프리스트\\프리스트", 0x49D33529F1556333ULL).Text();
  this->m_shieldJobNames[180] = OBFUSCATE_ARRAY_SIZED("마법사\\마법사", 0xE33F2FF779878559ULL).Text();
  this->m_shieldJobNames[181] = OBFUSCATE_ARRAY_SIZED("세이지\\세이지", 0xF15F8785CDE369BFULL).Text();
  this->m_shieldJobNames[182] = OBFUSCATE_ARRAY_SIZED("세이지\\세이지", 0x81F58DED5D470D01ULL).Text();
  this->m_shieldJobNames[183] = OBFUSCATE_ARRAY_SIZED("위저드\\위저드", 0x454D31872BB3EDCBULL).Text();
  this->m_shieldJobNames[184] = OBFUSCATE_ARRAY_KEYED("위저드\\위저드", 0x41CFCB831F6B6B91ULL).Text();
  this->m_shieldJobNames[185] = OBFUSCATE_ARRAY_KEYED("세이지\\세이지", 0x5DE7712FAB613F75ULL).Text();
  this->m_shieldJobNames[186] = OBFUSCATE_ARRAY_KEYED("위저드\\위저드", 0x0F97E779A933D917ULL).Text();
  this->m_shieldJobNames[187] = OBFUSCATE_ARRAY_KEYED("연금술사\\연금술사", 0x3789496BE3E1D141ULL).Text();
  this->m_shieldJobNames[188] = OBFUSCATE_ARRAY_KEYED("제철공\\제철공", 0x4331A17F33095FEBULL).Text();
  this->m_shieldJobNames[189] = OBFUSCATE_ARRAY_SIZED("몽크\\몽크", 0xD1056FF94D4D2773ULL).Text();
  this->m_shieldJobNames[190] = OBFUSCATE_ARRAY("어세신\\어세신", 0xB127A19D775BF751ULL, char).Text();
  this->m_shieldJobNames[191] = OBFUSCATE_ARRAY_KEYED("도둑\\도둑", 0x0F61499B4973EB5DULL).Text();
  this->m_shieldJobNames[192] = OBFUSCATE_ARRAY("로그\\로그", 0xB7A96F8701BB4B6BULL, char).Text();
  this->m_shieldJobNames[193] = OBFUSCATE_ARRAY_KEYED("로그\\로그", 0xA31F69E7EFED01C9ULL).Text();
  this->m_shieldJobNames[194] = OBFUSCATE_ARRAY_SIZED("로그\\로그", 0xBFF5C517A1A77F59ULL).Text();
  this->m_shieldJobNames[195] = OBFUSCATE_ARRAY_KEYED("어세신\\어세신", 0x659975C121557D3DULL).Text();
  this->m_shieldJobNames[196] = OBFUSCATE_ARRAY_KEYED("어세신\\어세신", 0x85E1F5A7A5755B7FULL).Text();
  this->m_shieldJobNames[197] = OBFUSCATE_ARRAY("무희\\무희", 0xAD6153019F93A527ULL, char).Text();
  this->m_shieldJobNames[198] = OBFUSCATE_ARRAY_SIZED("바드\\바드", 0xADADEB4DF7813B55ULL).Text();
  this->m_shieldJobNames[199] = OBFUSCATE_ARRAY_SIZED("바드\\바드", 0xD9452D81E5CD99C1ULL).Text();
  this->m_shieldJobNames[200] = OBFUSCATE_ARRAY_SIZED("헌터\\헌터", 0xD7A749EB27D5BF6DULL).Text();
  this->m_shieldJobNames[201] = OBFUSCATE_ARRAY_KEYED("무희\\무희", 0xB195637DAFCB0D59ULL).Text();
  this->m_shieldJobNames[202] = OBFUSCATE_ARRAY("무희\\무희", 0xB19D1FA9116F39D3ULL, char).Text();
  this->m_shieldJobNames[203] = OBFUSCATE_ARRAY_SIZED("바드\\바드", 0x9569C9C7E70909AFULL).Text();
  this->m_shieldJobNames[204] = OBFUSCATE_ARRAY_SIZED("헌터\\헌터", 0xF715514F5961B75BULL).Text();
  this->m_shieldJobNames[205] = OBFUSCATE_ARRAY("태권소년\\태권소년", 0x4191BB5531FD3999ULL, char).Text();
  this->m_shieldJobNames[206] = OBFUSCATE_ARRAY_KEYED("프리스트\\프리스트", 0xBD2BA1C11B01E73BULL).Text();
  this->m_shieldJobNames[207] = OBFUSCATE_ARRAY_KEYED("프리스트\\프리스트", 0x4B755DB19953E311ULL).Text();
  this->m_shieldJobNames[208] = OBFUSCATE_ARRAY_KEYED("초보자\\초보자", 0xC9712D676B5B3943ULL).Text();
  this->m_shieldJobNames[209] = OBFUSCATE_ARRAY_KEYED("검사\\검사", 0xED15938D333D2DB9ULL).Text();
  this->m_shieldJobNames[210] = OBFUSCATE_ARRAY_KEYED("마법사\\마법사", 0xD98F5345098D630DULL).Text();
  this->m_shieldJobNames[211] = OBFUSCATE_ARRAY_SIZED("궁수\\궁수", 0x9B0F234DEFDF7593ULL).Text();
  this->m_shieldJobNames[212] = OBFUSCATE_ARRAY_KEYED("성직자\\성직자", 0xFD69A9B3F311818DULL).Text();
  this->m_shieldJobNames[213] = OBFUSCATE_ARRAY_SIZED("상인\\상인", 0x7F2DFFC1ABE91F2BULL).Text();
  this->m_shieldJobNames[214] = OBFUSCATE_ARRAY_KEYED("헌터\\헌터", 0x1F1D51274373C1FDULL).Text();
  this->m_shieldJobNames[215] = OBFUSCATE_ARRAY_KEYED("어세신\\어세신", 0x5DAD2D25D9259B93ULL).Text();
  this->m_shieldJobNames[216] = OBFUSCATE_ARRAY_SIZED("몽크\\몽크", 0x6BF729E30729CF29ULL).Text();
  this->m_shieldJobNames[217] = OBFUSCATE_ARRAY("세이지\\세이지", 0x3D371F5B0F7F9327ULL, char).Text();
  this->m_shieldJobNames[218] = OBFUSCATE_ARRAY_KEYED("로그\\로그", 0x610F7DD1EFC1C91BULL).Text();
  this->m_shieldJobNames[219] = OBFUSCATE_ARRAY_KEYED("연금술사\\연금술사", 0xC5995F4B9FE96B89ULL).Text();
  this->m_shieldJobNames[220] = OBFUSCATE_ARRAY_SIZED("바드\\바드", 0x097389157345A787ULL).Text();
  this->m_shieldJobNames[221] = OBFUSCATE_ARRAY_SIZED("무희\\무희", 0x5F93A1C3A7AD7537ULL).Text();
  this->m_shieldJobNames[222] = OBFUSCATE_ARRAY_SIZED("초보자\\초보자", 0x875FCDF1E7A1795FULL).Text();
  // OFFSET: 0x00DCA170
  // FUNCTION: fn_23035
  this->m_shieldJobNames[223] = OBFUSCATE_ARRAY_SIZED("위저드\\위저드", 0x072D2D872D259D5BULL).Text();
  // OFFSET: 0x00DCA240
  // FUNCTION: fn_23036
  this->m_shieldJobNames[224] = OBFUSCATE_ARRAY_SIZED("프리스트\\프리스트", 0x9BE3EF737387AD79ULL).Text();
  // OFFSET: 0x00DCA310
  // FUNCTION: fn_23037
  this->m_shieldJobNames[225] = OBFUSCATE_ARRAY_SIZED("어세신\\어세신", 0xB96B77B7255F8569ULL).Text();
  // OFFSET: 0x00DCA3E0
  // FUNCTION: fn_23038
  this->m_shieldJobNames[226] = OBFUSCATE_STRING("세이지\\세이지", 0x11CB35636377DD07ULL).Text();
  // OFFSET: 0x00DCA4B0
  // FUNCTION: fn_23039
  this->m_shieldJobNames[227] = OBFUSCATE_STRING("바드\\바드", 0x4755C1355575FD37ULL).Text();
  // OFFSET: 0x00DCA580
  // FUNCTION: fn_23040
  this->m_shieldJobNames[228] = OBFUSCATE_STRING("무희\\무희", 0x9D8F2D37BFFD61B7ULL).Text();
  // OFFSET: 0x00DCA650
  // FUNCTION: fn_23041
  this->m_shieldJobNames[229] = OBFUSCATE_STRING("몽크\\몽크", 0x79DF094DD9616575ULL).Text();
  // OFFSET: 0x00DCA720
  // FUNCTION: fn_23042
  this->m_shieldJobNames[230] = OBFUSCATE_STRING("연금술사\\연금술사", 0x038535BB092533B7ULL).Text();
  // OFFSET: 0x00DCA7F0
  // FUNCTION: fn_23043
  this->m_shieldJobNames[232] = OBFUSCATE_STRING("로그\\로그", 0xFB2BC75769E777D3ULL).Text();
  // OFFSET: 0x00DCA8C0
  // FUNCTION: fn_23044
  this->m_shieldJobNames[233] = OBFUSCATE_STRING("초보자\\초보자", 0xB5D7B5AF4FEDFF57ULL).Text();
  // OFFSET: 0x00DCA990
  // FUNCTION: fn_23045
  this->m_shieldJobNames[234] = OBFUSCATE_STRING("검사\\검사", 0x9B9D51AD3515F779ULL).Text();
  this->m_shieldJobNames[235] = OBFUSCATE_STRING("마법사\\마법사", 0xB5F3F779237315F3ULL).Text();
  // OFFSET: 0x00DCAB30
  // FUNCTION: fn_23047
  this->m_shieldJobNames[236] = OBFUSCATE_STRING("궁수\\궁수", 0x67DD5BAB1919D9D1ULL).Text();
  // OFFSET: 0x00DCAC00
  // FUNCTION: fn_23048
  this->m_shieldJobNames[237] = OBFUSCATE_STRING("성직자\\성직자", 0x91493751EF33B5FDULL).Text();
  // OFFSET: 0x00DCACD0
  // FUNCTION: fn_23049
  this->m_shieldJobNames[238] = OBFUSCATE_STRING("상인\\상인", 0x6BC977B3B5993503ULL).Text();
  // OFFSET: 0x00DCADA0
  // FUNCTION: fn_23050
  this->m_shieldJobNames[239] = OBFUSCATE_STRING("도둑\\도둑", 0xB7A76BF9CD41F99FULL).Text();
  // OFFSET: 0x00DCAE70
  // FUNCTION: fn_23051
  this->m_shieldJobNames[231] = OBFUSCATE_STRING("도둑\\도둑", 0x732B390D63FD47D7ULL).Text();
  // OFFSET: 0x00DCAF40
  // FUNCTION: fn_23052
  this->m_shieldJobNames[51] = OBFUSCATE_STRING("초보자\\초보자", 0x1FDB81175D1557E3ULL).Text();
  // OFFSET: 0x00DCB010
  // FUNCTION: fn_23053
  this->m_shieldJobNames[52] = OBFUSCATE_STRING("검사\\검사", 0xE3FB23537D2785BFULL).Text();
  // OFFSET: 0x00DCB0E0
  // FUNCTION: fn_23054
  this->m_shieldJobNames[53] = OBFUSCATE_STRING("마법사\\마법사", 0x8BBF792B47E72173ULL).Text();
  // OFFSET: 0x00DCB1B0
  // FUNCTION: fn_23055
  this->m_shieldJobNames[54] = OBFUSCATE_STRING("궁수\\궁수", 0xB3CF9BEB7963DB89ULL).Text();
  // OFFSET: 0x00DCB280
  // FUNCTION: fn_23056
  this->m_shieldJobNames[55] = OBFUSCATE_STRING("성직자\\성직자", 0x71A509DB43792991ULL).Text();
  // OFFSET: 0x00DCB350
  // FUNCTION: fn_23057
  this->m_shieldJobNames[56] = OBFUSCATE_STRING("상인\\상인", 0xDD69EDFFA18F537DULL).Text();
  // OFFSET: 0x00DCB420
  // FUNCTION: fn_23058
  this->m_shieldJobNames[57] = OBFUSCATE_STRING("도둑\\도둑", 0xFFBF43D1FFD5FF49ULL).Text();
  // OFFSET: 0x00DCB4F0
  // FUNCTION: fn_23059
  this->m_shieldJobNames[58] = OBFUSCATE_STRING("기사\\기사", 0xEB3D4FAB0FC183DBULL).Text();
  // OFFSET: 0x00DCB5C0
  // FUNCTION: fn_23060
  this->m_shieldJobNames[59] = OBFUSCATE_STRING("프리스트\\프리스트", 0x8F3F2FA959977F9FULL).Text();
  // OFFSET: 0x00DCB690
  // FUNCTION: fn_23061
  this->m_shieldJobNames[60] = OBFUSCATE_STRING("위저드\\위저드", 0xE51B29334D353B81ULL).Text();
  // OFFSET: 0x00DCB760
  // FUNCTION: fn_23062
  this->m_shieldJobNames[61] = OBFUSCATE_STRING("제철공\\제철공", 0x8B3FA35B5BDDDF89ULL).Text();
  // OFFSET: 0x00DCB830
  // FUNCTION: fn_23063
  this->m_shieldJobNames[62] = OBFUSCATE_STRING("헌터\\헌터", 0x7FE563BD3FB7F925ULL).Text();
  // OFFSET: 0x00DCB900
  // FUNCTION: fn_23064
  this->m_shieldJobNames[63] = OBFUSCATE_STRING("어세신\\어세신", 0x5D6B3B1DEB2397B1ULL).Text();
  // OFFSET: 0x00DCB9D0
  // FUNCTION: fn_23065
  this->m_shieldJobNames[64] = OBFUSCATE_STRING("페코페코_기사\\페코페코_기사", 0x7DB1050779034DE7ULL).Text();
  // OFFSET: 0x00DCBAB0
  // FUNCTION: fn_23066
  this->m_shieldJobNames[65] = OBFUSCATE_STRING("크루세이더\\크루세이더", 0x01E7898D9D235DDFULL).Text();
  // OFFSET: 0x00DCBB80
  // FUNCTION: fn_23067
  this->m_shieldJobNames[66] = OBFUSCATE_STRING("몽크\\몽크", 0x0DF5B33D9F21EB79ULL).Text();
  // OFFSET: 0x00DCBC50
  // FUNCTION: fn_23068
  this->m_shieldJobNames[67] = OBFUSCATE_STRING("세이지\\세이지", 0x9DEFC105A1EB2F71ULL).Text();
  // OFFSET: 0x00DCBD20
  // FUNCTION: fn_23069
  this->m_shieldJobNames[68] = OBFUSCATE_STRING("로그\\로그", 0x6961FF056999A303ULL).Text();
  // OFFSET: 0x00DCBDF0
  // FUNCTION: fn_23070
  this->m_shieldJobNames[69] = OBFUSCATE_STRING("연금술사\\연금술사", 0xBD3F430159B551FDULL).Text();
  // OFFSET: 0x00DCBEC0
  // FUNCTION: fn_23071
  this->m_shieldJobNames[70] = OBFUSCATE_STRING("바드\\바드", 0xC7FB6DF18577D34BULL).Text();
  // OFFSET: 0x00DCBF90
  // FUNCTION: fn_23072
  this->m_shieldJobNames[71] = OBFUSCATE_STRING("무희\\무희", 0x5B832361BDA77197ULL).Text();
  // OFFSET: 0x00DCC060
  // FUNCTION: fn_23073
  this->m_shieldJobNames[72] = OBFUSCATE_STRING("신페코크루세이더\\신페코크루세이더", 0x2B477F9B5B39B301ULL).Text();
  // OFFSET: 0x00DCC140
  // FUNCTION: fn_23074
  this->m_shieldJobNames[73] = OBFUSCATE_STRING("초보자\\초보자", 0x2B8725D7E95325F5ULL).Text();
  // OFFSET: 0x00DCC210
  // FUNCTION: fn_23075
  this->m_shieldJobNames[74] = OBFUSCATE_STRING("검사\\검사", 0x899D11BB83695B0DULL).Text();
  // OFFSET: 0x00DCC2E0
  // FUNCTION: fn_23076
  this->m_shieldJobNames[75] = OBFUSCATE_STRING("마법사\\마법사", 0xBDADDD87C5A50B6BULL).Text();
  // OFFSET: 0x00DCC3B0
  // FUNCTION: fn_23077
  this->m_shieldJobNames[76] = OBFUSCATE_STRING("궁수\\궁수", 0x7989830DE73B9DBDULL).Text();
  this->m_shieldJobNames[77] = OBFUSCATE_ARRAY_SIZED("성직자\\성직자", 0x5FFD7FABB5D1EF57ULL).Text();
  // OFFSET: 0x00DCC550
  // FUNCTION: fn_23078
  this->m_shieldJobNames[78] = OBFUSCATE_STRING("상인\\상인", 0xA7471985F93F9BDFULL).Text();
  // OFFSET: 0x00DCC620
  // FUNCTION: fn_23079
  this->m_shieldJobNames[79] = OBFUSCATE_STRING("도둑\\도둑", 0xF535E561137F138DULL).Text();
  // OFFSET: 0x00DCC6F0
  // FUNCTION: fn_23080
  this->m_shieldJobNames[80] = OBFUSCATE_STRING("기사\\기사", 0xD3E5516F89F161D1ULL).Text();
  // OFFSET: 0x00DCC7C0
  // FUNCTION: fn_23081
  this->m_shieldJobNames[81] = OBFUSCATE_STRING("프리스트\\프리스트", 0x45E3F103CBB5F157ULL).Text();
  // OFFSET: 0x00DCC890
  // FUNCTION: fn_23082
  this->m_shieldJobNames[82] = OBFUSCATE_STRING("위저드\\위저드", 0x07112F85A39F4FABULL).Text();
  // OFFSET: 0x00DCC960
  // FUNCTION: fn_23083
  this->m_shieldJobNames[83] = OBFUSCATE_STRING("제철공\\제철공", 0x2D33791F67AD47DFULL).Text();
  // OFFSET: 0x00DCCA30
  // FUNCTION: fn_23084
  this->m_shieldJobNames[84] = OBFUSCATE_STRING("헌터\\헌터", 0x936F3D2FFDFD87F5ULL).Text();
  // OFFSET: 0x00DCCB00
  // FUNCTION: fn_23085
  this->m_shieldJobNames[85] = OBFUSCATE_STRING("어세신\\어세신", 0x2F2701A7E56D3D89ULL).Text();
  // OFFSET: 0x00DCCBD0
  // FUNCTION: fn_23086
  this->m_shieldJobNames[86] = OBFUSCATE_STRING("페코페코_기사\\페코페코_기사", 0x6B3301E1A3079125ULL).Text();
  // OFFSET: 0x00DCCCB0
  // FUNCTION: fn_23087
  this->m_shieldJobNames[87] = OBFUSCATE_STRING("크루세이더\\크루세이더", 0x71B7691737C5A1AFULL).Text();
  // OFFSET: 0x00DCCD80
  // FUNCTION: fn_23088
  this->m_shieldJobNames[88] = OBFUSCATE_STRING("몽크\\몽크", 0xC39FB559A17D3963ULL).Text();
  // OFFSET: 0x00DCCE50
  // FUNCTION: fn_23089
  this->m_shieldJobNames[89] = OBFUSCATE_STRING("세이지\\세이지", 0xFF7D83CB791339D9ULL).Text();
  // OFFSET: 0x00DCCF20
  // FUNCTION: fn_23090
  this->m_shieldJobNames[90] = OBFUSCATE_STRING("로그\\로그", 0xED5143E7C1B39315ULL).Text();
  // OFFSET: 0x00DCCFF0
  // FUNCTION: fn_23091
  this->m_shieldJobNames[91] = OBFUSCATE_STRING("연금술사\\연금술사", 0x393D916561BDC391ULL).Text();
  // OFFSET: 0x00DCD0C0
  // FUNCTION: fn_23092
  this->m_shieldJobNames[92] = OBFUSCATE_STRING("바드\\바드", 0x31956551B311FD95ULL).Text();
  // OFFSET: 0x00DCD190
  // FUNCTION: fn_23093
  this->m_shieldJobNames[93] = OBFUSCATE_STRING("무희\\무희", 0x8741152D8FB34B4FULL).Text();
  // OFFSET: 0x00DCD260
  // FUNCTION: fn_23094
  this->m_shieldJobNames[94] = OBFUSCATE_STRING("구페코크루세이더\\구페코크루세이더", 0x955D4DF94DE9BB07ULL).Text();
  // OFFSET: 0x00DCD340
  // FUNCTION: fn_23095
  this->m_shieldJobNames[95] = OBFUSCATE_STRING("초보자\\초보자", 0xC399B7091589B50BULL).Text();
  // OFFSET: 0x00DCD410
  // FUNCTION: fn_23096
  this->m_shieldJobNames[96] = OBFUSCATE_STRING("태권소년\\태권소년", 0xB739073FE921AD6FULL).Text();
  // OFFSET: 0x00DCD4E0
  // FUNCTION: fn_23097
  this->m_shieldJobNames[97] = OBFUSCATE_STRING("태권소년\\태권소년", 0x17FFC98B398FAF61ULL).Text();
  // OFFSET: 0x00DCD5B0
  // FUNCTION: fn_23098
  this->m_shieldJobNames[98] = OBFUSCATE_STRING("태권소년\\태권소년", 0x9B5B959B954D9333ULL).Text();
  // OFFSET: 0x00DCD680
  // FUNCTION: fn_23099
  this->m_shieldJobNames[99] = OBFUSCATE_STRING("위저드\\위저드", 0xAFA5617F178B6185ULL).Text();
  // OFFSET: 0x00DCD750
  // FUNCTION: fn_23100
  this->m_shieldJobNames[100] = OBFUSCATE_STRING("성직자\\성직자", 0x078143534999254DULL).Text();
  // OFFSET: 0x00DCD820
  // FUNCTION: fn_23101
  this->m_shieldJobNames[101] = OBFUSCATE_STRING("기사\\기사", 0x3F5315DFE32B4FAFULL).Text();
  // OFFSET: 0x00DCD8F0
  // FUNCTION: fn_23102
  this->m_shieldJobNames[102] = OBFUSCATE_STRING("세이지\\세이지", 0xE50B2935073DD3E9ULL).Text();
  // OFFSET: 0x00DCD9C0
  // FUNCTION: fn_23103
  this->m_shieldJobNames[104] = OBFUSCATE_STRING("기사\\기사", 0x7D750DADBDE9C3F1ULL).Text();
  // OFFSET: 0x00DCDA90
  // FUNCTION: fn_23104
  this->m_shieldJobNames[110] = OBFUSCATE_STRING("기사\\기사", 0x33832D4D3FDFBDBFULL).Text();
  // OFFSET: 0x00DCDB60
  // FUNCTION: fn_23105
  this->m_shieldJobNames[130] = OBFUSCATE_STRING("페코페코_기사\\페코페코_기사", 0x1BF915E1F37DFDFDULL).Text();
  // OFFSET: 0x00DCDC40
  // FUNCTION: fn_23106
  this->m_shieldJobNames[131] = OBFUSCATE_STRING("페코페코_기사\\페코페코_기사", 0x01FF9313695DD9DFULL).Text();
  // OFFSET: 0x00DCDD20
  // FUNCTION: fn_23107
  this->m_shieldJobNames[159] = OBFUSCATE_STRING("페코페코_기사\\페코페코_기사", 0x6DED3DD1CF75AD9BULL).Text();
  // OFFSET: 0x00DCDE00
  // FUNCTION: fn_23108
  this->m_shieldJobNames[138] = OBFUSCATE_STRING("페코페코_기사\\페코페코_기사", 0x49C3759B77DBD3C1ULL).Text();
  // OFFSET: 0x00DCDEE0
  // FUNCTION: fn_23109
  this->m_shieldJobNames[139] = OBFUSCATE_STRING("페코페코_기사\\페코페코_기사", 0xD1538513DF975701ULL).Text();
  // OFFSET: 0x00DCDFC0
  // FUNCTION: fn_23110
  this->m_shieldJobNames[140] = OBFUSCATE_STRING("페코페코_기사\\페코페코_기사", 0x91E147EBBD47C39FULL).Text();
  // OFFSET: 0x00DCE0A0
  // FUNCTION: fn_23111
  this->m_shieldJobNames[141] = OBFUSCATE_STRING("페코페코_기사\\페코페코_기사", 0x4F1791FB1503C713ULL).Text();
  // OFFSET: 0x00DCE180
  // FUNCTION: fn_23112
  this->m_shieldJobNames[142] = OBFUSCATE_STRING("페코페코_기사\\페코페코_기사", 0xA1A55B4D1597EDD3ULL).Text();
  // OFFSET: 0x00DCE260
  // FUNCTION: fn_23113
  this->m_shieldJobNames[143] = OBFUSCATE_STRING("페코페코_기사\\페코페코_기사", 0x0753A7E1EFA9E139ULL).Text();
  // OFFSET: 0x00DCE340
  // FUNCTION: fn_23114
  this->m_shieldJobNames[144] = OBFUSCATE_STRING("페코페코_기사\\페코페코_기사", 0x7FC1015DFFCF6D19ULL).Text();
  // OFFSET: 0x00DCE420
  // FUNCTION: fn_23115
  this->m_shieldJobNames[145] = OBFUSCATE_STRING("페코페코_기사\\페코페코_기사", 0xCB3FBD4183DB8323ULL).Text();
  // OFFSET: 0x00DCE500
  // FUNCTION: fn_23116
  this->m_shieldJobNames[107] = OBFUSCATE_STRING("프리스트\\프리스트", 0x7FCD77F9C7CBD14DULL).Text();
  // OFFSET: 0x00DCE5D0
  // FUNCTION: fn_23117
  this->m_shieldJobNames[113] = OBFUSCATE_STRING("프리스트\\프리스트", 0x5B8F49AF09390D1BULL).Text();
  // OFFSET: 0x00DCE6A0
  // FUNCTION: fn_23118
  this->m_shieldJobNames[105] = OBFUSCATE_STRING("위저드\\위저드", 0x3B915119EFD523EFULL).Text();
  // OFFSET: 0x00DCE770
  // FUNCTION: fn_23119
  this->m_shieldJobNames[111] = OBFUSCATE_STRING("위저드\\위저드", 0x474DC581D5E98357ULL).Text();
  // OFFSET: 0x00DCE840
  // FUNCTION: fn_23120
  this->m_shieldJobNames[108] = OBFUSCATE_STRING("제철공\\제철공", 0x3F557BE333F95F6DULL).Text();
  // OFFSET: 0x00DCE910
  // FUNCTION: fn_23121
  this->m_shieldJobNames[114] = OBFUSCATE_STRING("제철공\\제철공", 0x8B3FEB5B8BD5C3C3ULL).Text();
  // OFFSET: 0x00DCE9E0
  // FUNCTION: fn_23122
  this->m_shieldJobNames[136] = OBFUSCATE_STRING("마도기어\\마도기어", 0x0BEB63A5C905B3A7ULL).Text();
  // OFFSET: 0x00DCEAB0
  // FUNCTION: fn_23123
  this->m_shieldJobNames[137] = OBFUSCATE_STRING("마도기어\\마도기어", 0x078333BB9725B7C9ULL).Text();
  // OFFSET: 0x00DCEB80
  // FUNCTION: fn_23124
  this->m_shieldJobNames[162] = OBFUSCATE_STRING("마도기어\\마도기어", 0x8F1B5BFD5F6175B5ULL).Text();
  // OFFSET: 0x00DCEC50
  // FUNCTION: fn_23125
  this->m_shieldJobNames[106] = OBFUSCATE_STRING("헌터\\헌터", 0x69FD1D9733D3CFC1ULL).Text();
  // OFFSET: 0x00DCED20
  // FUNCTION: fn_23126
  this->m_shieldJobNames[112] = OBFUSCATE_STRING("헌터\\헌터", 0xF5657D1F3DE5CDC7ULL).Text();
  // OFFSET: 0x00DCEDF0
  // FUNCTION: fn_23127
  this->m_shieldJobNames[134] = OBFUSCATE_STRING("레인져늑대\\레인져늑대", 0x8B65CD61012B5931ULL).Text();
  // OFFSET: 0x00DCEEC0
  // FUNCTION: fn_23128
  this->m_shieldJobNames[135] = OBFUSCATE_STRING("레인져늑대\\레인져늑대", 0xF7530137154D8FE5ULL).Text();
  // OFFSET: 0x00DCEF90
  // FUNCTION: fn_23129
  this->m_shieldJobNames[161] = OBFUSCATE_STRING("레인져늑대\\레인져늑대", 0x61FF87ED7BF39BE1ULL).Text();
  // OFFSET: 0x00DCF060
  // FUNCTION: fn_23130
  this->m_shieldJobNames[109] = OBFUSCATE_STRING("어세신\\어세신", 0x7D993F650D2785FFULL).Text();
  // OFFSET: 0x00DCF130
  // FUNCTION: fn_23131
  this->m_shieldJobNames[115] = OBFUSCATE_STRING("어세신\\어세신", 0x2D394DBD0F332733ULL).Text();
  // OFFSET: 0x00DCF200
  // FUNCTION: fn_23132
  this->m_shieldJobNames[116] = OBFUSCATE_STRING("크루세이더\\크루세이더", 0x151F77EBEBBB2147ULL).Text();
  // OFFSET: 0x00DCF2D0
  // FUNCTION: fn_23133
  this->m_shieldJobNames[123] = OBFUSCATE_STRING("크루세이더\\크루세이더", 0xC7912587FFF31B71ULL).Text();
  // OFFSET: 0x00DCF3A0
  // FUNCTION: fn_23134
  this->m_shieldJobNames[132] = OBFUSCATE_STRING("신페코크루세이더\\신페코크루세이더", 0x69D345DB950F336DULL).Text();
  // OFFSET: 0x00DCF480
  // FUNCTION: fn_23135
  this->m_shieldJobNames[133] = OBFUSCATE_STRING("신페코크루세이더\\신페코크루세이더", 0x9B17C9EFDBB39F2FULL).Text();
  // OFFSET: 0x00DCF560
  // FUNCTION: fn_23136
  this->m_shieldJobNames[160] = OBFUSCATE_STRING("신페코크루세이더\\신페코크루세이더", 0x2D3B15774149D5DDULL).Text();
  // OFFSET: 0x00DCF640
  // FUNCTION: fn_23137
  this->m_shieldJobNames[120] = OBFUSCATE_STRING("몽크\\몽크", 0xD98F03A52D35636DULL).Text();
  // OFFSET: 0x00DCF710
  // FUNCTION: fn_23138
  this->m_shieldJobNames[127] = OBFUSCATE_STRING("몽크\\몽크", 0x0F0F8B6B8F9D19D1ULL).Text();
  // OFFSET: 0x00DCF7E0
  // FUNCTION: fn_23139
  this->m_shieldJobNames[117] = OBFUSCATE_STRING("세이지\\세이지", 0xD3755DD95F47A909ULL).Text();
  // OFFSET: 0x00DCF8B0
  // FUNCTION: fn_23140
  this->m_shieldJobNames[124] = OBFUSCATE_STRING("세이지\\세이지", 0x31D7C1EDA345E36DULL).Text();
  // OFFSET: 0x00DCF980
  // FUNCTION: fn_23141
  this->m_shieldJobNames[122] = OBFUSCATE_STRING("로그\\로그", 0x3FAF85D995034FD7ULL).Text();
  // OFFSET: 0x00DCFA50
  // FUNCTION: fn_23142
  this->m_shieldJobNames[129] = OBFUSCATE_STRING("로그\\로그", 0x490FFB43A12F0DB9ULL).Text();
  // OFFSET: 0x00DCFB20
  // FUNCTION: fn_23143
  this->m_shieldJobNames[121] = OBFUSCATE_STRING("연금술사\\연금술사", 0x91651D81F559F971ULL).Text();
  // OFFSET: 0x00DCFBF0
  // FUNCTION: fn_23144
  this->m_shieldJobNames[128] = OBFUSCATE_STRING("연금술사\\연금술사", 0x73D1674B61DF7B0BULL).Text();
  // OFFSET: 0x00DCFCC0
  // FUNCTION: fn_23145
  this->m_shieldJobNames[119] = OBFUSCATE_STRING("무희\\무희", 0x2FF3C5036D070127ULL).Text();
  // OFFSET: 0x00DCFD90
  // FUNCTION: fn_23146
  this->m_shieldJobNames[126] = OBFUSCATE_STRING("무희\\무희", 0x17359BF953C367B3ULL).Text();
  // OFFSET: 0x00DCFE60
  // FUNCTION: fn_23147
  this->m_shieldJobNames[118] = OBFUSCATE_STRING("바드\\바드", 0xC52FB5FBB94FF917ULL).Text();
  // OFFSET: 0x00DCFF30
  // FUNCTION: fn_23148
  this->m_shieldJobNames[125] = OBFUSCATE_STRING("바드\\바드", 0x93E7A3A1F587CDC5ULL).Text();
  // OFFSET: 0x00DD0000
  // FUNCTION: fn_23149
  this->m_shieldJobNames[146] = OBFUSCATE_STRING("기사\\기사", 0x59278F63D79F3DA1ULL).Text();
  // OFFSET: 0x00DD00D0
  // FUNCTION: fn_23150
  this->m_shieldJobNames[147] = OBFUSCATE_STRING("위저드\\위저드", 0x812BE72BCD5707B7ULL).Text();
  // OFFSET: 0x00DD01A0
  // FUNCTION: fn_23151
  this->m_shieldJobNames[148] = OBFUSCATE_STRING("헌터\\헌터", 0x3375B1C7DBB5FD55ULL).Text();
  // OFFSET: 0x00DD0270
  // FUNCTION: fn_23152
  this->m_shieldJobNames[149] = OBFUSCATE_STRING("프리스트\\프리스트", 0x1D6D75EDE7CD311FULL).Text();
  // OFFSET: 0x00DD0340
  // FUNCTION: fn_23153
  this->m_shieldJobNames[150] = OBFUSCATE_STRING("제철공\\제철공", 0xCBD1F3239BBBEDF7ULL).Text();
  // OFFSET: 0x00DD0410
  // FUNCTION: fn_23154
  this->m_shieldJobNames[151] = OBFUSCATE_STRING("어세신\\어세신", 0x7DBBD74FA36F3BCBULL).Text();
  // OFFSET: 0x00DD04E0
  // FUNCTION: fn_23155
  this->m_shieldJobNames[152] = OBFUSCATE_STRING("크루세이더\\크루세이더", 0x4917EB6D71B701ABULL).Text();
  // OFFSET: 0x00DD05B0
  // FUNCTION: fn_23156
  this->m_shieldJobNames[153] = OBFUSCATE_STRING("세이지\\세이지", 0xFD4F85BBA7E37D4FULL).Text();
  // OFFSET: 0x00DD0680
  // FUNCTION: fn_23157
  this->m_shieldJobNames[154] = OBFUSCATE_STRING("바드\\바드", 0x51C57BB9F1DD9B0FULL).Text();
  // OFFSET: 0x00DD0750
  // FUNCTION: fn_23158
  this->m_shieldJobNames[155] = OBFUSCATE_STRING("무희\\무희", 0xC733B7A333F9F571ULL).Text();
  // OFFSET: 0x00DD0820
  // FUNCTION: fn_23159
  this->m_shieldJobNames[156] = OBFUSCATE_STRING("몽크\\몽크", 0x7D61612937C1592DULL).Text();
  // OFFSET: 0x00DD08F0
  // FUNCTION: fn_23160
  this->m_shieldJobNames[157] = OBFUSCATE_STRING("연금술사\\연금술사", 0x8F4B518D839D1581ULL).Text();
  // OFFSET: 0x00DD09C0
  // FUNCTION: fn_23161
  this->m_shieldJobNames[158] = OBFUSCATE_STRING("로그\\로그", 0xCBD7DDAFDF87F549ULL).Text();
  // OFFSET: 0x00DD0A90
  // FUNCTION: fn_23162
  this->m_shieldJobNames[240] = OBFUSCATE_STRING("초보자\\초보자", 0x39E7F13755252F8FULL).Text();
  // OFFSET: 0x00DD0B60
  // FUNCTION: fn_23163
  this->m_shieldJobNames[241] = OBFUSCATE_STRING("초보자\\초보자", 0x3D075BD5256F9B6FULL).Text();
  // OFFSET: 0x00DD0C30
  // FUNCTION: fn_23164
  this->m_shieldJobNames[242] = OBFUSCATE_STRING("초보자\\초보자", 0xEB074B7FBDA3BFD5ULL).Text();
  // OFFSET: 0x00DD0D00
  // FUNCTION: fn_23165
  this->m_shieldJobNames[243] = OBFUSCATE_STRING("초보자\\초보자", 0x03014749B127914FULL).Text();
  // OFFSET: 0x00DD0DD0
  // FUNCTION: fn_23166
  this->m_shieldJobNames[244] = OBFUSCATE_STRING("프리스트\\프리스트", 0x251761D7370BA5C3ULL).Text();
  // OFFSET: 0x00DD0EA0
  // FUNCTION: fn_23167
  this->m_shieldJobNames[245] = OBFUSCATE_STRING("위저드\\위저드", 0x2B034DCBB1812785ULL).Text();
  // OFFSET: 0x00DD0F70
  // FUNCTION: fn_23168
  this->m_shieldJobNames[246] = OBFUSCATE_STRING("제철공\\제철공", 0x85FB93CF2F494179ULL).Text();
  // OFFSET: 0x00DD1040
  // FUNCTION: fn_23169
  this->m_shieldJobNames[247] = OBFUSCATE_STRING("제철공\\제철공", 0x894FEDABAFCF45E3ULL).Text();
  // OFFSET: 0x00DD1110
  // FUNCTION: fn_23170
  this->m_shieldJobNames[255] = OBFUSCATE_STRING("제철공\\제철공", 0x8B03E17DA967E943ULL).Text();
  // OFFSET: 0x00DD11E0
  // FUNCTION: fn_23171
  this->m_shieldJobNames[248] = OBFUSCATE_STRING("헌터\\헌터", 0x190B8705C141D1CFULL).Text();
  // OFFSET: 0x00DD12B0
  // FUNCTION: fn_23172
  this->m_shieldJobNames[256] = OBFUSCATE_STRING("헌터\\헌터", 0xC98BB32777F94371ULL).Text();
  // OFFSET: 0x00DD1380
  // FUNCTION: fn_23173
  this->m_shieldJobNames[249] = OBFUSCATE_STRING("기사\\기사", 0xA5F51F3989DBB99FULL).Text();
  // OFFSET: 0x00DD1450
  // FUNCTION: fn_23174
  this->m_shieldJobNames[257] = OBFUSCATE_STRING("기사\\기사", 0xB3D5C99B2B05FFEFULL).Text();
  // OFFSET: 0x00DD1520
  // FUNCTION: fn_23175
  this->m_shieldJobNames[250] = OBFUSCATE_STRING("기사\\기사", 0xC71BB3CDEB499DD1ULL).Text();
  // OFFSET: 0x00DD15F0
  // FUNCTION: fn_23176
  this->m_shieldJobNames[251] = OBFUSCATE_STRING("크루세이더\\크루세이더", 0x3939079FF3395587ULL).Text();
  // OFFSET: 0x00DD16C0
  // FUNCTION: fn_23177
  this->m_shieldJobNames[258] = OBFUSCATE_STRING("크루세이더\\크루세이더", 0xCF391B0F8B9D95DBULL).Text();
  // OFFSET: 0x00DD1790
  // FUNCTION: fn_23178
  this->m_shieldJobNames[252] = OBFUSCATE_STRING("기사\\기사", 0x6967633B9D89092BULL).Text();
  // OFFSET: 0x00DD1860
  // FUNCTION: fn_23179
  this->m_shieldJobNames[259] = OBFUSCATE_STRING("기사\\기사", 0xAFCD4F69FBDFE157ULL).Text();
  // OFFSET: 0x00DD1930
  // FUNCTION: fn_23180
  this->m_shieldJobNames[253] = OBFUSCATE_STRING("크루세이더\\크루세이더", 0x85D9CFCF0FBB71ABULL).Text();
  // OFFSET: 0x00DD1A00
  // FUNCTION: fn_23181
  this->m_shieldJobNames[260] = OBFUSCATE_STRING("크루세이더\\크루세이더", 0x795383DD11AF7DA7ULL).Text();
  // OFFSET: 0x00DD1AD0
  // FUNCTION: fn_23182
  this->m_shieldJobNames[254] = OBFUSCATE_STRING("크루세이더\\크루세이더", 0xD9FF511B2BB921E7ULL).Text();
  // OFFSET: 0x00DD1BA0
  // FUNCTION: fn_23183
  this->m_shieldJobNames[261] = OBFUSCATE_STRING("kagerou\\kagerou", 0x978B51F50DC5FD25ULL).Text();
  // OFFSET: 0x00DD1C60
  // FUNCTION: fn_23184
  this->m_shieldJobNames[262] = OBFUSCATE_STRING("oboro\\oboro", 0xC757D96143298511ULL).Text();
  // OFFSET: 0x00DD1D30
  // FUNCTION: fn_23185
  this->m_shieldJobNames[263] = OBFUSCATE_STRING("kagerou\\kagerou", 0xE1F181F923B759E7ULL).Text();
  // OFFSET: 0x00DD1DF0
  // FUNCTION: fn_23186
  this->m_shieldJobNames[264] = OBFUSCATE_STRING("oboro\\oboro", 0x37D76D8F495113C3ULL).Text();
  // OFFSET: 0x00DD1EC0
  // FUNCTION: fn_23187
  this->m_shieldJobNames[265] = OBFUSCATE_STRING("rebellion\\rebellion", 0x7BAD7791F50F5D8DULL).Text();
  // OFFSET: 0x00DD1F90
  // FUNCTION: fn_23188
  this->m_shieldJobNames[268] = OBFUSCATE_STRING("summoner\\summoner", 0x2F1337956DC3CFD5ULL).Text();
  // OFFSET: 0x00DD2060
  // FUNCTION: fn_23189
  this->m_shieldJobNames[269] = OBFUSCATE_STRING("summoner\\cart_summoner", 0xC91F9D493F75FDA3ULL).Text();
  // OFFSET: 0x00DD2140
  // FUNCTION: fn_23190
  this->m_shieldJobNames[270] = OBFUSCATE_STRING("summoner\\summoner", 0x1F01A13D8D915327ULL).Text();
  // OFFSET: 0x00DD2210
  // FUNCTION: fn_23191
  this->m_shieldJobNames[271] = OBFUSCATE_STRING("summoner\\cart_summoner", 0xF33D3D3B0BD9C53DULL).Text();
  // OFFSET: 0x00DD22F0
  // FUNCTION: fn_23192
  this->m_shieldJobNames[272] = OBFUSCATE_STRING("닌자\\닌자", 0xC74BB3BB110FB10FULL).Text();
  // OFFSET: 0x00DD23C0
  // FUNCTION: fn_23193
  this->m_shieldJobNames[280] = OBFUSCATE_STRING("닌자\\닌자", 0x0B5F6D6B23D5AFA7ULL).Text();
  // OFFSET: 0x00DD2490
  // FUNCTION: fn_23194
  this->m_shieldJobNames[273] = OBFUSCATE_STRING("kagerou\\kagerou", 0x2B7BAB0B6971E3E9ULL).Text();
  // OFFSET: 0x00DD2550
  // FUNCTION: fn_23195
  this->m_shieldJobNames[274] = OBFUSCATE_STRING("oboro\\oboro", 0x8773593DB181D573ULL).Text();
  // OFFSET: 0x00DD2620
  // FUNCTION: fn_23196
  this->m_shieldJobNames[281] = OBFUSCATE_STRING("kagerou\\kagerou", 0xFBDBDB13A77191BFULL).Text();
  // OFFSET: 0x00DD26E0
  // FUNCTION: fn_23197
  this->m_shieldJobNames[282] = OBFUSCATE_STRING("oboro\\oboro", 0x19BBC5910555FB97ULL).Text();
  // OFFSET: 0x00DD27B0
  // FUNCTION: fn_23198
  this->m_shieldJobNames[275] = OBFUSCATE_STRING("태권소년\\태권소년", 0xBBD983C7FD611FE3ULL).Text();
  // OFFSET: 0x00DD2880
  // FUNCTION: fn_23199
  this->m_shieldJobNames[283] = OBFUSCATE_STRING("태권소년\\태권소년", 0xA1ED494BF319772DULL).Text();
  // OFFSET: 0x00DD2950
  // FUNCTION: fn_23200
  this->m_shieldJobNames[276] = OBFUSCATE_STRING("태권소년\\태권소년", 0x798B394FF5FF434DULL).Text();
  // OFFSET: 0x00DD2A20
  // FUNCTION: fn_23201
  this->m_shieldJobNames[288] = OBFUSCATE_STRING("태권소년\\태권소년", 0x410DD52D6731BFFDULL).Text();
  // OFFSET: 0x00DD2AF0
  // FUNCTION: fn_23202
  this->m_shieldJobNames[284] = OBFUSCATE_STRING("태권소년\\태권소년", 0x07B733370F612D0FULL).Text();
  // OFFSET: 0x00DD2BC0
  // FUNCTION: fn_23203
  this->m_shieldJobNames[277] = OBFUSCATE_STRING("위저드\\위저드", 0x113DC179F1C795C9ULL).Text();
  // OFFSET: 0x00DD2C90
  // FUNCTION: fn_23204
  this->m_shieldJobNames[285] = OBFUSCATE_STRING("위저드\\위저드", 0x31F5C32DD5C53779ULL).Text();
  // OFFSET: 0x00DD2D60
  // FUNCTION: fn_23205
  this->m_shieldJobNames[278] = OBFUSCATE_STRING("건너\\건너", 0x2F9B717365C1250FULL).Text();
  // OFFSET: 0x00DD2E30
  // FUNCTION: fn_23206
  this->m_shieldJobNames[286] = OBFUSCATE_STRING("건너\\건너", 0x4FE54379493FB5D5ULL).Text();
  // OFFSET: 0x00DD2F00
  // FUNCTION: fn_23207
  this->m_shieldJobNames[279] = OBFUSCATE_STRING("rebellion\\rebellion", 0x656FAB972B3D21BBULL).Text();
  // OFFSET: 0x00DD2FD0
  // FUNCTION: fn_23208
  this->m_shieldJobNames[287] = OBFUSCATE_STRING("rebellion\\rebellion", 0x33CD2BDD5B3927EDULL).Text();
  // OFFSET: 0x00DD30A0
  // FUNCTION: fn_23209
  this->m_shieldJobNames[289] = OBFUSCATE_STRING("태권소년\\태권소년", 0xD97BB73901ED99BFULL).Text();
  // OFFSET: 0x00DD3170
  // FUNCTION: fn_23210
  this->m_shieldJobNames[290] = OBFUSCATE_STRING("위저드\\위저드", 0x5D6B8FCBE3FB97A1ULL).Text();
  // OFFSET: 0x00DD3240
  // FUNCTION: fn_23211
  this->m_shieldJobNames[291] = OBFUSCATE_STRING("태권소년\\태권소년", 0xE5FDE3151BED831FULL).Text();
  // OFFSET: 0x00DD3310
  // FUNCTION: fn_23212
  this->m_shieldJobNames[292] = OBFUSCATE_STRING("위저드\\위저드", 0x8971CB79C18D8B27ULL).Text();
  // OFFSET: 0x00DD33E0
  // FUNCTION: fn_23213
  this->m_shieldJobNames[293] = OBFUSCATE_STRING("태권소년\\태권소년", 0x8DC5D10DAB1585BDULL).Text();
  // OFFSET: 0x00DD34B0
  // FUNCTION: fn_23214
  this->m_shieldJobNames[294] = OBFUSCATE_STRING("태권소년\\태권소년", 0x21156F4141E35DD9ULL).Text();
  // OFFSET: 0x00DD3580
  // FUNCTION: fn_23215
  this->m_shieldJobNames[295] = OBFUSCATE_STRING("태권소년\\태권소년", 0x51EB99CBCB075F35ULL).Text();
  // OFFSET: 0x00DD3650
  // FUNCTION: fn_23216
  this->m_shieldJobNames[296] = OBFUSCATE_STRING("위저드\\위저드", 0x1B3B756FE399E1D9ULL).Text();
  // OFFSET: 0x00DD3720
  // FUNCTION: fn_23217
  this->m_shieldJobNames[297] = OBFUSCATE_STRING("태권소년\\태권소년", 0x3B6D9BFD27A7C7F7ULL).Text();
  // OFFSET: 0x00DD37F0
  // FUNCTION: fn_23218
  this->m_shieldJobNames[298] = OBFUSCATE_STRING("위저드\\위저드", 0x451FD72783630709ULL).Text();
  // OFFSET: 0x00DD38C0
  // FUNCTION: fn_23219
  this->m_shieldJobNames[305] = OBFUSCATE_STRING("위저드\\위저드", 0x73C32959FDFFA51BULL).Text();
  // OFFSET: 0x00DD3990
  // FUNCTION: fn_23220
  this->m_shieldJobNames[318] = OBFUSCATE_STRING("위저드\\위저드", 0xA15B555BE9CD2B81ULL).Text();
  // OFFSET: 0x00DD3A60
  // FUNCTION: fn_23221
  this->m_shieldJobNames[311] = OBFUSCATE_STRING("세이지\\세이지", 0xD9115915B1919533ULL).Text();
  // OFFSET: 0x00DD3B30
  // FUNCTION: fn_23222
  this->m_shieldJobNames[324] = OBFUSCATE_STRING("세이지\\세이지", 0xB3F1A10745C1F105ULL).Text();
  // OFFSET: 0x00DD3C00
  // FUNCTION: fn_23223
  this->m_shieldJobNames[307] = OBFUSCATE_STRING("WINDHAWK\\WINDHAWK", 0x99157F159BB99BD9ULL).Text();
  // OFFSET: 0x00DD3CD0
  // FUNCTION: fn_23224
  this->m_shieldJobNames[328] = OBFUSCATE_STRING("WINDHAWK\\WOLF_WINDHAWK", 0x7959FFBF652D07BFULL).Text();
  // OFFSET: 0x00DD3DB0
  // FUNCTION: fn_23225
  this->m_shieldJobNames[320] = OBFUSCATE_STRING("WINDHAWK\\WINDHAWK_RIDING", 0x01C9FBA7819FFBD7ULL).Text();
  // OFFSET: 0x00DD3E90
  // FUNCTION: fn_23226
  this->m_shieldJobNames[313] = OBFUSCATE_STRING("TROUBADOUR\\TROUBADOUR", 0xABED6971354375C3ULL).Text();
  // OFFSET: 0x00DD3F60
  // FUNCTION: fn_23227
  this->m_shieldJobNames[326] = OBFUSCATE_STRING("TROUBADOUR\\TROUBADOUR_RIDING", 0x6BA557130BDFE997ULL).Text();
  // OFFSET: 0x00DD4040
  // FUNCTION: fn_23228
  this->m_shieldJobNames[314] = OBFUSCATE_STRING("TROUVERE\\TROUVERE", 0xFBAD074BDB2B77A1ULL).Text();
  // OFFSET: 0x00DD4110
  // FUNCTION: fn_23229
  this->m_shieldJobNames[327] = OBFUSCATE_STRING("TROUVERE\\TROUVERE_RIDING", 0x6D05D5271B5D65C3ULL).Text();
  // OFFSET: 0x00DD41F0
  // FUNCTION: fn_23230
  this->m_shieldJobNames[306] = OBFUSCATE_STRING("CARDINAL\\CARDINAL", 0x050DF16FC75B25B9ULL).Text();
  // OFFSET: 0x00DD42C0
  // FUNCTION: fn_23231
  this->m_shieldJobNames[319] = OBFUSCATE_STRING("CARDINAL\\CARDINAL_RIDING", 0x0789EBC9F5C1C59FULL).Text();
  // OFFSET: 0x00DD4530
  // FUNCTION: fn_23233
  this->m_shieldJobNames[312] = OBFUSCATE_STRING("INQUISITOR\\INQUISITOR", 0x3D8387EF97A37DCFULL).Text();
  // OFFSET: 0x00DD4600
  // FUNCTION: fn_23234
  this->m_shieldJobNames[325] = OBFUSCATE_STRING("INQUISITOR\\INQUISITOR_RIDING", 0x07A7D947CF7323BFULL).Text();
  // OFFSET: 0x00DD46E0
  // FUNCTION: fn_23235
  this->m_shieldJobNames[309] = OBFUSCATE_STRING("BIOLO\\BIOLO", 0xD97DC927AFE911F1ULL).Text();
  // OFFSET: 0x00DD47B0
  // FUNCTION: fn_23236
  this->m_shieldJobNames[322] = OBFUSCATE_STRING("BIOLO_RIDING\\BIOLO_RIDING", 0x8BA52B970DD531ADULL).Text();
  // OFFSET: 0x00DD4890
  // FUNCTION: fn_23237
  this->m_shieldJobNames[303] = OBFUSCATE_STRING("MEISTER\\MEISTER", 0x47B7BF55EB471557ULL).Text();
  // OFFSET: 0x00DD4950
  // FUNCTION: fn_23238
  this->m_shieldJobNames[316] = OBFUSCATE_STRING("MEISTER_RIDING\\MEISTER_RIDING", 0xCFB9671DEF4BD9E7ULL).Text();
  // OFFSET: 0x00DD4A30
  // FUNCTION: fn_23239
  this->m_shieldJobNames[329] = OBFUSCATE_STRING("MEISTER_MADOGEAR\\MEISTER_MADOGEAR1", 0x2F2103792383718BULL).Text();
  // OFFSET: 0x00DD4B10
  // FUNCTION: fn_23240
  this->m_shieldJobNames[302] = OBFUSCATE_STRING("DRAGON_KNIGHT\\DRAGON_KNIGHT", 0x999F5191852D2F6BULL).Text();
  // OFFSET: 0x00DD4BF0
  // FUNCTION: fn_23241
  this->m_shieldJobNames[315] = OBFUSCATE_STRING("DRAGON_KNIGHT_RIDING\\DRAGON_KNIGHT_RIDING", 0x4349ADE96FEB27E5ULL).Text();
  // OFFSET: 0x00DD4CD0
  // FUNCTION: fn_23242
  this->m_shieldJobNames[330] = OBFUSCATE_STRING("DRAGON_KNIGHT_CHICKEN\\DRAGON_KNIGHT_CHICKEN", 0xA55B7BEF3D7377E3ULL).Text();
  // OFFSET: 0x00DD4DB0
  // FUNCTION: fn_23243
  this->m_shieldJobNames[308] = OBFUSCATE_STRING("IMPERIAL_GUARD\\IMPERIAL_GUARD", 0x31E3CF9D358D8705ULL).Text();
  // OFFSET: 0x00DD4E90
  // FUNCTION: fn_23244
  this->m_shieldJobNames[321] = OBFUSCATE_STRING("IMPERIAL_GUARD_RIDING\\IMPERIAL_GUARD_RIDING", 0x79A58B0F2173CF49ULL).Text();
  // OFFSET: 0x00DD4F70
  // FUNCTION: fn_23245
  this->m_shieldJobNames[JT_IMPERIAL_GUARD_CHICKEN_SPRITE] = OBFUSCATE_STRING("IMPERIAL_GUARD_CHICKEN\\IMPERIAL_GUARD_CHICKEN", 0xF5496753BDE7C5BDULL).Text();
  // OFFSET: 0x00DD5060
  // FUNCTION: fn_23246
  this->m_shieldJobNames[304] = OBFUSCATE_STRING("SHADOW_CROSS\\SHADOW_CROSS", 0x795787B7779D19DBULL).Text();
  // OFFSET: 0x00DD5140
  // FUNCTION: fn_23247
  this->m_shieldJobNames[317] = OBFUSCATE_STRING("SHADOW_CROSS\\SHADOW_CROSS_RIDING", 0x6B3917C939150B9BULL).Text();
  // OFFSET: 0x00DD5210
  // FUNCTION: fn_23248
  this->m_shieldJobNames[310] = OBFUSCATE_STRING("ABYSS_CHASER\\ABYSS_CHASER", 0x29AB0B59651BDFD5ULL).Text();
  // OFFSET: 0x00DD52F0
  // FUNCTION: fn_23249
  this->m_shieldJobNames[323] = OBFUSCATE_STRING("ABYSS_CHASER\\ABYSS_CHASER_RIDING", 0xF9B1EF9F7961EFF5ULL).Text();
  // OFFSET: 0x00DD53C0
  // FUNCTION: fn_23250
  this->m_shieldJobNames[352] = OBFUSCATE_STRING("SKY_EMPEROR\\SKY_EMPEROR", 0xA1DFCDAD555BB16DULL).Text();
  // OFFSET: 0x00DD5490
  // FUNCTION: fn_23251
  this->m_shieldJobNames[366] = OBFUSCATE_STRING("SKY_EMPEROR\\SKY_EMPEROR2", 0xAFF9332FD397533FULL).Text();
  // OFFSET: 0x00DD5570
  // FUNCTION: fn_23252
  this->m_shieldJobNames[359] = OBFUSCATE_STRING("SKY_EMPEROR\\SKY_EMPEROR_RIDING", 0x194F8339AF753FADULL).Text();
  // OFFSET: 0x00DD5650
  // FUNCTION: fn_23253
  this->m_shieldJobNames[353] = OBFUSCATE_STRING("SOUL_ASCETIC\\SOUL_ASCETIC", 0x7DC10333F96DE3E7ULL).Text();
  // OFFSET: 0x00DD5730
  // FUNCTION: fn_23254
  this->m_shieldJobNames[360] = OBFUSCATE_STRING("SOUL_ASCETIC\\SOUL_ASCETIC_RIDING", 0xE9FBAB53D5A1BB17ULL).Text();
  // OFFSET: 0x00DD5800
  // FUNCTION: fn_23255
  this->m_shieldJobNames[354] = OBFUSCATE_STRING("SHINKIRO\\SHINKIRO", 0x51372B6F4BA14B23ULL).Text();
  // OFFSET: 0x00DD58D0
  // FUNCTION: fn_23256
  this->m_shieldJobNames[361] = OBFUSCATE_STRING("SHINKIRO\\SHINKIRO_RIDING", 0xB70319D3A78D39CDULL).Text();
  // OFFSET: 0x00DD59B0
  // FUNCTION: fn_23257
  this->m_shieldJobNames[355] = OBFUSCATE_STRING("SHIRANUI\\SHIRANUI", 0x1F79132B518FD389ULL).Text();
  // OFFSET: 0x00DD5A80
  // FUNCTION: fn_23258
  this->m_shieldJobNames[362] = OBFUSCATE_STRING("SHIRANUI\\SHIRANUI_RIDING", 0xC1FD95811D1F4FA1ULL).Text();
  // OFFSET: 0x00DD5B60
  // FUNCTION: fn_23259
  this->m_shieldJobNames[356] = OBFUSCATE_STRING("NIGHT_WATCH\\NIGHT_WATCH", 0x35F59F6F3DD1C965ULL).Text();
  // OFFSET: 0x00DD5C30
  // FUNCTION: fn_23260
  this->m_shieldJobNames[363] = OBFUSCATE_STRING("NIGHT_WATCH\\NIGHT_WATCH_RIDING", 0xD7BBEB2DDB295D11ULL).Text();
  // OFFSET: 0x00DD5D10
  // FUNCTION: fn_23261
  this->m_shieldJobNames[357] = OBFUSCATE_STRING("HYPER_NOVICE\\HYPER_NOVICE", 0xBF0F412941076FADULL).Text();
  // OFFSET: 0x00DD5DF0
  // FUNCTION: fn_23262
  this->m_shieldJobNames[364] = OBFUSCATE_STRING("HYPER_NOVICE\\HYPER_NOVICE_RIDING", 0x8DFF0B4B67D9FDE1ULL).Text();
  // OFFSET: 0x00DD5EC0
  // FUNCTION: fn_23263
  this->m_shieldJobNames[358] = OBFUSCATE_STRING("SPIRIT_HANDLER\\SPIRIT_HANDLER", 0xB59BADC5B365617DULL).Text();
  // OFFSET: 0x00DD5FA0
  // FUNCTION: fn_23264
  this->m_shieldJobNames[365] = OBFUSCATE_STRING("SPIRIT_HANDLER\\SPIRIT_HANDLER_RIDING", 0x77D925073D6F19B9ULL).Text();
  // OFFSET: 0x00DD6080
  // FUNCTION: fn_23265
  this->m_shieldJobNames[401] = OBFUSCATE_STRING("DRUID\\DRUID", 0x91E7A7DFA58F9B6BULL).Text();
  // OFFSET: 0x00DD6150
  // FUNCTION: fn_23266
  this->m_shieldJobNames[402] = OBFUSCATE_STRING("DRUID\\DRUID", 0x2529F16B0375530DULL).Text();
  // OFFSET: 0x00DD6220
  // FUNCTION: fn_23267
  this->m_shieldJobNames[403] = OBFUSCATE_STRING("KARNOS\\KARNOS", 0x91DF1F5D3B014D45ULL).Text();
  // OFFSET: 0x00DD62F0
  // FUNCTION: fn_23268
  this->m_shieldJobNames[404] = OBFUSCATE_STRING("KARNOS\\KARNOS", 0x0D7FA94DD32361A9ULL).Text();
  // OFFSET: 0x00DD63C0
  // FUNCTION: fn_23269
  this->m_shieldJobNames[405] = OBFUSCATE_STRING("ALITEA\\ALITEA", 0x2F371DDDADDD53CFULL).Text();
  this->m_femaleSuffixNames.resize(2, "f");
  this->m_femaleSuffixNames[0] = "f";
  this->m_femaleSuffixNames[1] = "";
  this->m_weaponNames.resize(105, "");
  for (int index = 0; index < 105; ++index) {
    const char* name = nullptr;
    if (this->m_hotkeyScript->Call(std::string("ReqWeaponName"), "d>s", index, &name)) {
      this->m_weaponNames[index] = name;
    }
  }
  this->m_palJobNames.resize(28053, "초보자");
  this->m_palJobNames[401] = OBFUSCATE_STRING("DRUID", 0x2F3D75DFCF678FF3ULL).Text();
  this->m_palJobNames[402] = OBFUSCATE_STRING("DRUID", 0x3BBB5F0F8F216F31ULL).Text();
  this->m_palJobNames[403] = OBFUSCATE_STRING("KARNOS", 0x6F9D21B96D71C1FFULL).Text();
  this->m_palJobNames[404] = OBFUSCATE_STRING("KARNOS", 0xED730315539785C7ULL).Text();
  this->m_palJobNames[405] = OBFUSCATE_STRING("ALITEA", 0x8F61434F0F79DDD7ULL).Text();
  this->m_palJobNames[406] = OBFUSCATE_STRING("WEREWOLF", 0xA5C5D1A3B9457B53ULL).Text();
  this->m_palJobNames[407] = OBFUSCATE_STRING("WERERAPTOR", 0x61F59D5D41E76519ULL).Text();
  this->m_palJobNames[408] = OBFUSCATE_STRING("DRUID_RIDING", 0x4B670715D543C1C3ULL).Text();
  this->m_palJobNames[409] = OBFUSCATE_STRING("KARNOS_RIDING", 0x7155E5EF0DFB0D03ULL).Text();
  this->m_palJobNames[410] = OBFUSCATE_STRING("ALITEA_RIDING", 0x4B1D078937DB892BULL).Text();
  this->m_palJobNames[268] = "묘족";
  this->m_palJobNames[269] = "고양이카트";
  this->m_palJobNames[270] = "묘족";
  this->m_palJobNames[271] = "고양이카트";
  this->m_palJobNames[272] = "닌자";
  this->m_palJobNames[280] = "닌자";
  this->m_palJobNames[273] = "KAGEROU";
  this->m_palJobNames[274] = "OBORO";
  this->m_palJobNames[281] = "KAGEROU";
  this->m_palJobNames[282] = "OBORO";
  this->m_palJobNames[275] = "태권소년";
  this->m_palJobNames[283] = "태권소년";
  this->m_palJobNames[276] = "권성";
  this->m_palJobNames[288] = "권성";
  this->m_palJobNames[284] = "권성";
  this->m_palJobNames[277] = "소울링커";
  this->m_palJobNames[285] = "태권소년";
  this->m_palJobNames[278] = "건너";
  this->m_palJobNames[286] = "건너";
  this->m_palJobNames[279] = "리벨리온";
  this->m_palJobNames[287] = "리벨리온";
  if (g_serviceType == ServiceKorea) {
    this->m_palJobNames[14] = "크루";
    this->m_palJobNames[15] = "몽크";
    this->m_palJobNames[16] = "세이지";
    this->m_palJobNames[17] = "로그";
    this->m_palJobNames[18] = "연금술사";
    this->m_palJobNames[19] = "바드";
    this->m_palJobNames[20] = "댄서";
    this->m_palJobNames[21] = "페코페코_크루";
    this->m_palJobNames[87] = "크루";
    this->m_palJobNames[88] = "몽크";
    this->m_palJobNames[89] = "세이지";
    this->m_palJobNames[90] = "로그";
    this->m_palJobNames[91] = "연금술사";
    this->m_palJobNames[92] = "바드";
    this->m_palJobNames[93] = "댄서";
    this->m_palJobNames[94] = "페코페코_크루";
    this->m_palJobNames[24] = "건너";
    this->m_palJobNames[97] = "권성";
    this->m_palJobNames[98] = "권성";
    this->m_palJobNames[25] = "닌자";
    this->m_palJobNames[99] = "소울링커";
    this->m_palJobNames[58] = "로드나이트";
    this->m_palJobNames[64] = "페코로나";
    this->m_palJobNames[72] = "페코팔라";
    this->m_palJobNames[62] = "스나이퍼";
    this->m_palJobNames[68] = "스토커";
    this->m_palJobNames[63] = "어세신크로스";
    this->m_palJobNames[71] = "집시";
    this->m_palJobNames[66] = "챔피온";
    this->m_palJobNames[70] = "크라운";
    this->m_palJobNames[69] = "크리에이터";
    this->m_palJobNames[65] = "팔라딘";
    this->m_palJobNames[67] = "프로페서";
    this->m_palJobNames[60] = "하이위저드";
    this->m_palJobNames[59] = "하이프리스트";
    this->m_palJobNames[61] = "화이트스미스";
  } else {
    this->m_palJobNames[14] = "기사";
    this->m_palJobNames[15] = "프리스트";
    this->m_palJobNames[16] = "위저드";
    this->m_palJobNames[17] = "어세신";
    this->m_palJobNames[18] = "제철공";
    this->m_palJobNames[19] = "헌터";
    this->m_palJobNames[20] = "헌터";
    this->m_palJobNames[21] = "페코페코_기사";
    this->m_palJobNames[87] = "기사";
    this->m_palJobNames[88] = "프리스트";
    this->m_palJobNames[89] = "위저드";
    this->m_palJobNames[90] = "어세신";
    this->m_palJobNames[91] = "제철공";
    this->m_palJobNames[92] = "헌터";
    this->m_palJobNames[93] = "헌터";
    this->m_palJobNames[94] = "페코페코_기사";
    this->m_palJobNames[24] = "초보자";
    this->m_palJobNames[97] = "태권소년";
    this->m_palJobNames[98] = "태권소년";
    this->m_palJobNames[25] = "초보자";
    this->m_palJobNames[99] = "태권소년";
    this->m_palJobNames[58] = "기사";
    this->m_palJobNames[64] = "페코페코_기사";
    this->m_palJobNames[72] = "페코페코_기사";
    this->m_palJobNames[62] = "헌터";
    this->m_palJobNames[68] = "기사";
    this->m_palJobNames[63] = "어세신";
    this->m_palJobNames[71] = "헌터";
    this->m_palJobNames[66] = "프리스트";
    this->m_palJobNames[70] = "헌터";
    this->m_palJobNames[69] = "제철공";
    this->m_palJobNames[65] = "기사";
    this->m_palJobNames[67] = "위저드";
    this->m_palJobNames[60] = "위저드";
    this->m_palJobNames[59] = "프리스트";
    this->m_palJobNames[61] = "제철공";
  }
  this->m_palJobNames[0] = "초보자";
  this->m_palJobNames[51] = "초보자";
  this->m_palJobNames[73] = "초보자";
  this->m_palJobNames[23] = "슈퍼노비스";
  this->m_palJobNames[95] = "슈퍼노비스";
  this->m_palJobNames[240] = "슈퍼노비스";
  this->m_palJobNames[241] = "슈퍼노비스";
  this->m_palJobNames[96] = "태권소년";
  this->m_palJobNames[100] = "성직자";
  this->m_palJobNames[101] = "기사";
  this->m_palJobNames[102] = "위저드";
  this->m_palJobNames[265] = "리벨리온";
  this->m_palJobNames[1] = "검사";
  this->m_palJobNames[52] = "검사";
  this->m_palJobNames[74] = "검사";
  this->m_palJobNames[7] = "기사";
  this->m_palJobNames[80] = "기사";
  this->m_palJobNames[13] = "페코페코_기사";
  this->m_palJobNames[86] = "페코페코_기사";
  this->m_palJobNames[104] = "룬나이트";
  this->m_palJobNames[146] = "룬나이트";
  this->m_palJobNames[110] = "룬나이트";
  this->m_palJobNames[130] = "룬드래곤";
  this->m_palJobNames[159] = "룬드래곤";
  this->m_palJobNames[131] = "룬드래곤";
  this->m_palJobNames[138] = "룬드래곤";
  this->m_palJobNames[139] = "룬드래곤";
  this->m_palJobNames[140] = "룬드래곤";
  this->m_palJobNames[141] = "룬드래곤";
  this->m_palJobNames[142] = "룬드래곤";
  this->m_palJobNames[143] = "룬드래곤";
  this->m_palJobNames[144] = "룬드래곤";
  this->m_palJobNames[145] = "룬드래곤";
  this->m_palJobNames[116] = "로얄가드";
  this->m_palJobNames[152] = "로얄가드";
  this->m_palJobNames[123] = "로얄가드";
  this->m_palJobNames[132] = "그리폰로얄";
  this->m_palJobNames[160] = "그리폰로얄";
  this->m_palJobNames[133] = "그리폰로얄";
  this->m_palJobNames[2] = "마법사";
  this->m_palJobNames[53] = "마법사";
  this->m_palJobNames[117] = "소서러";
  this->m_palJobNames[124] = "소서러";
  this->m_palJobNames[153] = "소서러";
  this->m_palJobNames[105] = "워록";
  this->m_palJobNames[111] = "워록";
  this->m_palJobNames[147] = "워록";
  this->m_palJobNames[3] = "궁수";
  this->m_palJobNames[54] = "궁수";
  this->m_palJobNames[76] = "궁수";
  this->m_palJobNames[11] = "헌터";
  this->m_palJobNames[84] = "헌터";
  this->m_palJobNames[106] = "레인저";
  this->m_palJobNames[148] = "레인저";
  this->m_palJobNames[112] = "레인저";
  this->m_palJobNames[134] = "울프레인저";
  this->m_palJobNames[161] = "울프레인저";
  this->m_palJobNames[135] = "울프레인저";
  this->m_palJobNames[118] = "민스트럴";
  this->m_palJobNames[154] = "민스트럴";
  this->m_palJobNames[125] = "민스트럴";
  this->m_palJobNames[119] = "원더러";
  this->m_palJobNames[126] = "원더러";
  this->m_palJobNames[155] = "원더러";
  this->m_palJobNames[4] = "성직자";
  this->m_palJobNames[55] = "성직자";
  this->m_palJobNames[77] = "성직자";
  this->m_palJobNames[8] = "프리스트";
  this->m_palJobNames[81] = "프리스트";
  this->m_palJobNames[107] = "아크비숍";
  this->m_palJobNames[149] = "아크비숍";
  this->m_palJobNames[113] = "아크비숍";
  this->m_palJobNames[120] = "슈라";
  this->m_palJobNames[156] = "슈라";
  this->m_palJobNames[127] = "슈라";
  this->m_palJobNames[5] = "상인";
  this->m_palJobNames[56] = "상인";
  this->m_palJobNames[78] = "상인";
  this->m_palJobNames[10] = "제철공";
  this->m_palJobNames[83] = "제철공";
  this->m_palJobNames[121] = "제네릭";
  this->m_palJobNames[128] = "제네릭";
  this->m_palJobNames[157] = "제네릭";
  this->m_palJobNames[108] = "미케닉";
  this->m_palJobNames[114] = "미케닉";
  this->m_palJobNames[150] = "미케닉";
  this->m_palJobNames[136] = "미케닉_마도기어";
  this->m_palJobNames[137] = "미케닉_마도기어";
  this->m_palJobNames[162] = "미케닉_마도기어";
  this->m_palJobNames[6] = "도둑";
  this->m_palJobNames[57] = "도둑";
  this->m_palJobNames[79] = "도둑";
  this->m_palJobNames[12] = "어세신";
  this->m_palJobNames[85] = "어세신";
  this->m_palJobNames[122] = "쉐도우체이서";
  this->m_palJobNames[129] = "쉐도우체이서";
  this->m_palJobNames[158] = "쉐도우체이서";
  this->m_palJobNames[109] = "길로틴크로스";
  this->m_palJobNames[115] = "길로틴크로스";
  this->m_palJobNames[151] = "길로틴크로스";
  this->m_palJobNames[75] = "마법사";
  this->m_palJobNames[9] = "위저드";
  this->m_palJobNames[82] = "위저드";
  this->m_palJobNames[22] = "결혼";
  this->m_palJobNames[26] = "프리스트";
  this->m_palJobNames[27] = "프리스트";
  this->m_palJobNames[28] = "프리스트";
  this->m_palJobNames[29] = "프리스트";
  this->m_palJobNames[30] = "프리스트";
  this->m_palJobNames[174] = "초보자";
  this->m_palJobNames[208] = "초보자";
  this->m_palJobNames[233] = "초보자";
  this->m_palJobNames[178] = "슈퍼노비스";
  this->m_palJobNames[222] = "슈퍼노비스";
  this->m_palJobNames[242] = "슈퍼노비스";
  this->m_palJobNames[243] = "슈퍼노비스";
  this->m_palJobNames[173] = "권성";
  this->m_palJobNames[205] = "태권소년";
  this->m_palJobNames[167] = "태권소년";
  this->m_palJobNames[164] = "닌자";
  this->m_palJobNames[261] = "KAGEROU";
  this->m_palJobNames[262] = "OBORO";
  this->m_palJobNames[263] = "KAGEROU";
  this->m_palJobNames[264] = "OBORO";
  this->m_palJobNames[165] = "건너";
  this->m_palJobNames[266] = "리벨리온";
  this->m_palJobNames[289] = "성제";
  this->m_palJobNames[290] = "소울리퍼";
  this->m_palJobNames[291] = "성제";
  this->m_palJobNames[292] = "소울리퍼";
  this->m_palJobNames[293] = "성제";
  this->m_palJobNames[294] = "성제";
  this->m_palJobNames[166] = "검사";
  this->m_palJobNames[209] = "검사";
  this->m_palJobNames[234] = "검사";
  this->m_palJobNames[249] = "기사";
  this->m_palJobNames[257] = "기사";
  this->m_palJobNames[250] = "기사";
  this->m_palJobNames[253] = "크루";
  this->m_palJobNames[260] = "크루";
  this->m_palJobNames[254] = "팔라딘";
  this->m_palJobNames[176] = "성직자";
  this->m_palJobNames[212] = "성직자";
  this->m_palJobNames[237] = "성직자";
  this->m_palJobNames[206] = "프리스트";
  this->m_palJobNames[244] = "프리스트";
  this->m_palJobNames[207] = "하이프리스트";
  this->m_palJobNames[175] = "몽크";
  this->m_palJobNames[216] = "몽크";
  this->m_palJobNames[189] = "챔피온";
  this->m_palJobNames[180] = "마법사";
  this->m_palJobNames[210] = "마법사";
  this->m_palJobNames[235] = "마법사";
  this->m_palJobNames[184] = "위저드";
  this->m_palJobNames[245] = "위저드";
  this->m_palJobNames[186] = "하이위저드";
  this->m_palJobNames[181] = "세이지";
  this->m_palJobNames[217] = "세이지";
  this->m_palJobNames[185] = "프로페서";
  this->m_palJobNames[169] = "상인";
  this->m_palJobNames[213] = "상인";
  this->m_palJobNames[238] = "상인";
  this->m_palJobNames[188] = "제철공";
  this->m_palJobNames[246] = "제철공";
  this->m_palJobNames[168] = "화이트스미스";
  this->m_palJobNames[187] = "연금술사";
  this->m_palJobNames[219] = "연금술사";
  this->m_palJobNames[171] = "크리에이터";
  this->m_palJobNames[191] = "도둑";
  this->m_palJobNames[231] = "도둑";
  this->m_palJobNames[239] = "도둑";
  this->m_palJobNames[192] = "로그";
  this->m_palJobNames[218] = "로그";
  this->m_palJobNames[194] = "스토커";
  this->m_palJobNames[195] = "어세신";
  this->m_palJobNames[215] = "어세신";
  this->m_palJobNames[196] = "어세신크로스";
  this->m_palJobNames[172] = "궁수";
  this->m_palJobNames[211] = "궁수";
  this->m_palJobNames[236] = "궁수";
  this->m_palJobNames[204] = "헌터";
  this->m_palJobNames[214] = "헌터";
  this->m_palJobNames[200] = "스나이퍼";
  this->m_palJobNames[197] = "댄서";
  this->m_palJobNames[221] = "댄서";
  this->m_palJobNames[202] = "집시";
  this->m_palJobNames[199] = "바드";
  this->m_palJobNames[220] = "바드";
  this->m_palJobNames[203] = "크라운";
  this->m_palJobNames[26] = "SANTA";
  this->m_palJobNames[27] = "SUMMER";
  this->m_palJobNames[28] = "HANBOK";
  this->m_palJobNames[29] = "OKTOBERFEST";
  this->m_palJobNames[30] = "SUMMER2";
  this->m_palJobNames[174] = "노비스포링";
  this->m_palJobNames[178] = "슈퍼노비스포링";
  this->m_palJobNames[165] = "페코건너";
  this->m_palJobNames[266] = "peco_rebellion";
  this->m_palJobNames[164] = "두꺼비닌자";
  this->m_palJobNames[263] = "frog_kagerou";
  this->m_palJobNames[264] = "frog_oboro";
  this->m_palJobNames[205] = "태권소년포링";
  this->m_palJobNames[173] = "권성포링";
  this->m_palJobNames[295] = "해태성제";
  this->m_palJobNames[167] = "두꺼비소울링커";
  this->m_palJobNames[296] = "해태소울리퍼";
  this->m_palJobNames[13] = "페코페코_기사";
  this->m_palJobNames[64] = "로드페코";
  this->m_palJobNames[21] = "신페코크루세이더";
  this->m_palJobNames[72] = "페코팔라딘";
  this->m_palJobNames[132] = "그리폰가드";
  this->m_palJobNames[166] = "페코검사";
  this->m_palJobNames[249] = "사자기사";
  this->m_palJobNames[250] = "사자로드나이트";
  this->m_palJobNames[253] = "사자크루세이더";
  this->m_palJobNames[254] = "사자팔라딘";
  this->m_palJobNames[180] = "여우마법사";
  this->m_palJobNames[184] = "여우위저드";
  this->m_palJobNames[186] = "여우하이위저드";
  this->m_palJobNames[181] = "여우세이지";
  this->m_palJobNames[185] = "여우프로페서";
  this->m_palJobNames[176] = "복사알파카";
  this->m_palJobNames[206] = "프리스트알파카";
  this->m_palJobNames[207] = "하이프리스트알파카";
  this->m_palJobNames[175] = "몽크알파카";
  this->m_palJobNames[189] = "챔피온알파카";
  this->m_palJobNames[169] = "상인멧돼지";
  this->m_palJobNames[188] = "제철공멧돼지";
  this->m_palJobNames[168] = "화이트스미스멧돼지";
  this->m_palJobNames[187] = "연금술사멧돼지";
  this->m_palJobNames[171] = "크리에이터멧돼지";
  this->m_palJobNames[191] = "켈베로스도둑";
  this->m_palJobNames[195] = "켈베로스어쎄신";
  this->m_palJobNames[196] = "켈베로스어쎄신크로스";
  this->m_palJobNames[192] = "켈베로스로그";
  this->m_palJobNames[194] = "켈베로스스토커";
  this->m_palJobNames[172] = "타조궁수";
  this->m_palJobNames[204] = "타조헌터";
  this->m_palJobNames[200] = "타조스나이퍼";
  this->m_palJobNames[199] = "타조바드";
  this->m_palJobNames[203] = "타조크라운";
  this->m_palJobNames[197] = "타조무희";
  this->m_palJobNames[202] = "타조짚시";
  this->m_palJobNames[133] = this->m_palJobNames[132];
  this->m_palJobNames[233] = this->m_palJobNames[174];
  this->m_palJobNames[242] = this->m_palJobNames[178];
  this->m_palJobNames[234] = this->m_palJobNames[166];
  this->m_palJobNames[235] = this->m_palJobNames[180];
  this->m_palJobNames[237] = this->m_palJobNames[176];
  this->m_palJobNames[238] = this->m_palJobNames[169];
  this->m_palJobNames[239] = this->m_palJobNames[191];
  this->m_palJobNames[236] = this->m_palJobNames[172];
  this->m_palJobNames[86] = this->m_palJobNames[13];
  this->m_palJobNames[208] = this->m_palJobNames[174];
  this->m_palJobNames[209] = this->m_palJobNames[166];
  this->m_palJobNames[210] = this->m_palJobNames[180];
  this->m_palJobNames[211] = this->m_palJobNames[172];
  this->m_palJobNames[212] = this->m_palJobNames[176];
  this->m_palJobNames[213] = this->m_palJobNames[169];
  this->m_palJobNames[214] = this->m_palJobNames[204];
  this->m_palJobNames[215] = this->m_palJobNames[195];
  this->m_palJobNames[216] = this->m_palJobNames[175];
  this->m_palJobNames[217] = this->m_palJobNames[181];
  this->m_palJobNames[218] = this->m_palJobNames[192];
  this->m_palJobNames[219] = this->m_palJobNames[187];
  this->m_palJobNames[220] = this->m_palJobNames[199];
  this->m_palJobNames[221] = this->m_palJobNames[197];
  this->m_palJobNames[222] = this->m_palJobNames[178];
  this->m_palJobNames[231] = this->m_palJobNames[191];
  this->m_palJobNames[243] = this->m_palJobNames[242];
  this->m_palJobNames[244] = this->m_palJobNames[206];
  this->m_palJobNames[245] = this->m_palJobNames[184];
  this->m_palJobNames[246] = this->m_palJobNames[188];
  this->m_palJobNames[257] = this->m_palJobNames[249];
  this->m_palJobNames[280] = this->m_palJobNames[164];
  this->m_palJobNames[281] = this->m_palJobNames[263];
  this->m_palJobNames[282] = this->m_palJobNames[264];
  this->m_palJobNames[283] = this->m_palJobNames[205];
  this->m_palJobNames[284] = this->m_palJobNames[173];
  this->m_palJobNames[285] = this->m_palJobNames[167];
  this->m_palJobNames[286] = this->m_palJobNames[165];
  this->m_palJobNames[287] = this->m_palJobNames[266];
  this->m_palJobNames[160] = this->m_palJobNames[132];
  this->m_palJobNames[193] = "켈베로스쉐도우체이서";
  this->m_palJobNames[232] = this->m_palJobNames[193];
  this->m_palJobNames[190] = "켈베로스길로틴크로스";
  this->m_palJobNames[225] = this->m_palJobNames[190];
  this->m_palJobNames[170] = "제네릭멧돼지";
  this->m_palJobNames[230] = this->m_palJobNames[170];
  this->m_palJobNames[247] = "미케닉멧돼지";
  this->m_palJobNames[255] = this->m_palJobNames[247];
  this->m_palJobNames[251] = "사자로얄가드";
  this->m_palJobNames[258] = this->m_palJobNames[251];
  this->m_palJobNames[252] = "사자룬나이트";
  this->m_palJobNames[259] = this->m_palJobNames[252];
  this->m_palJobNames[248] = "타조레인져";
  this->m_palJobNames[256] = this->m_palJobNames[248];
  this->m_palJobNames[198] = "타조민스트럴";
  this->m_palJobNames[227] = this->m_palJobNames[198];
  this->m_palJobNames[201] = "타조원더러";
  this->m_palJobNames[228] = this->m_palJobNames[201];
  this->m_palJobNames[179] = "아크비숍알파카";
  this->m_palJobNames[224] = this->m_palJobNames[179];
  this->m_palJobNames[177] = "슈라알파카";
  this->m_palJobNames[229] = this->m_palJobNames[177];
  this->m_palJobNames[183] = "여우워록";
  this->m_palJobNames[223] = this->m_palJobNames[183];
  this->m_palJobNames[182] = "여우소서러";
  this->m_palJobNames[226] = this->m_palJobNames[182];
  this->m_palJobNames[295] = "해태성제";
  this->m_palJobNames[297] = "해태성제";
  this->m_palJobNames[296] = "해태소울리퍼";
  this->m_palJobNames[298] = "해태소울리퍼";
  this->m_palJobNames[302] = "DRAGON_KNIGHT";
  this->m_palJobNames[315] = "DRAGON_KNIGHT_RIDING";
  this->m_palJobNames[330] = "DRAGON_KNIGHT_CHICKEN";
  this->m_palJobNames[308] = "IMPERIAL_GUARD";
  this->m_palJobNames[321] = "IMPERIAL_GUARD_RIDING";
  this->m_palJobNames[JT_IMPERIAL_GUARD_CHICKEN_SPRITE] = "IMPERIAL_GUARD_CHICKEN";
  this->m_palJobNames[307] = "WINDHAWK";
  this->m_palJobNames[328] = "WOLF_WINDHAWK";
  this->m_palJobNames[320] = "WINDHAWK_RIDING";
  this->m_palJobNames[313] = "TROUBADOUR";
  this->m_palJobNames[326] = "TROUBADOUR_RIDING";
  this->m_palJobNames[314] = "TROUVERE";
  this->m_palJobNames[327] = "TROUVERE_RIDING";
  this->m_palJobNames[305] = "ARCH_MAGE";
  this->m_palJobNames[318] = "ARCH_MAGE_RIDING";
  this->m_palJobNames[311] = "ELEMETAL_MASTER";
  this->m_palJobNames[324] = "ELEMETAL_MASTER_RIDING";
  this->m_palJobNames[306] = "CARDINAL";
  this->m_palJobNames[319] = "CARDINAL_RIDING";
  this->m_palJobNames[312] = "INQUISITOR";
  this->m_palJobNames[325] = "INQUISITOR_RIDING";
  this->m_palJobNames[309] = "BIOLO";
  this->m_palJobNames[322] = "BIOLO_RIDING";
  this->m_palJobNames[303] = "MEISTER";
  this->m_palJobNames[316] = "MEISTER_RIDING";
  this->m_palJobNames[329] = "MEISTER_MADOGEAR1";
  this->m_palJobNames[304] = "SHADOW_CROSS";
  this->m_palJobNames[317] = "SHADOW_CROSS_RIDING";
  this->m_palJobNames[310] = "ABYSS_CHASER";
  this->m_palJobNames[323] = "ABYSS_CHASER_RIDING";
  this->m_palJobNames[352] = "SKY_EMPEROR";
  this->m_palJobNames[366] = "SKY_EMPEROR2";
  this->m_palJobNames[359] = "SKY_EMPEROR_RIDING";
  this->m_palJobNames[353] = "SOUL_ASCETIC";
  this->m_palJobNames[360] = "SOUL_ASCETIC_RIDING";
  this->m_palJobNames[354] = "SHINKIRO";
  this->m_palJobNames[361] = "SHINKIRO_RIDING";
  this->m_palJobNames[355] = "SHIRANUI";
  this->m_palJobNames[362] = "SHIRANUI_RIDING";
  this->m_palJobNames[356] = "NIGHT_WATCH";
  this->m_palJobNames[363] = "NIGHT_WATCH_RIDING";
  this->m_palJobNames[357] = "HYPER_NOVICE";
  this->m_palJobNames[364] = "HYPER_NOVICE_RIDING";
  this->m_palJobNames[358] = "SPIRIT_HANDLER";
  this->m_palJobNames[365] = "SPIRIT_HANDLER_RIDING";
  this->m_palJobNames[26] = "SANTA";
  this->m_palJobNames[27] = "SUMMER";
  this->m_palJobNames[28] = "HANBOK";
  this->m_palJobNames[29] = "OKTOBERFEST";
  this->m_palJobNames[30] = "SUMMER2";
  this->m_robeNames.resize(5, "");
  this->m_robeNames[0] = "";
  this->m_robeNames[1] = "_가드";
  this->m_robeNames[3] = "_쉴드";
  this->m_robeNames[4] = "_미러쉴드";
  this->m_robeNames[2] = "_버클러";
  this->m_palJobNames[93] = "무희바지";
  this->m_palJobNames[260] = "사자크루세이더";
  this->m_palJobNames[221] = "dancer_b_riding";
  this->m_bodyJobNames[221] = "dancer_b_riding";
  this->InitJobKeyNames();
}

// OFFSET: 0x00DE7260
// FUNCTION: fn_23496
void CSession::ReloadLanguageTables() {
  ImportMessageTable();
  g_forbiddenWords.Load("manner.txt");
  this->LoadXmlTables();
  this->LoadMapNameTable();
  LoadItemNameTables();
  Sub7739F0();
}

struct BgmFileNameLess {
  // INLINED
  bool operator()(const std::pair<const char*, const char*>& left, const std::pair<const char*, const char*>& right) const {
    return std::strcmp(left.first, right.first) < 0;
  }
};

struct RswNameLess {
  // INLINED
  bool operator()(const char* left, const char* right) const { return std::strcmp(left, right) < 0; }
};

// OFFSET: 0x00DC0E70
// FUNCTION: fn_22739
template <>
constexpr void std::_Sort_unchecked<std::pair<char const *,char const *> *, BgmFileNameLess>(std::pair<char const *,char const *> * _First, std::pair<char const *,char const *> * _Last, std::_Iter_diff_t<std::pair<char const *,char const *> *> _Ideal, BgmFileNameLess _Pred) {
  for (;;) {
    if (_Last - _First <= _ISORT_MAX) {
      _Insertion_sort_unchecked(_First, _Last, _Pred);
      return;
    }

    if (_Ideal <= 0) {
      _Make_heap_unchecked(_First, _Last, _Pred);
      _Sort_heap_unchecked(_First, _Last, _Pred);
      return;
    }

    auto _Mid = _Partition_by_median_guess_unchecked(_First, _Last, _Pred);
    _Ideal = (_Ideal >> 1) + (_Ideal >> 2);
    if (_Mid.first - _First < _Last - _Mid.second) {
      _Sort_unchecked(_First, _Mid.first, _Ideal, _Pred);
      _First = _Mid.second;
    } else {
      _Sort_unchecked(_Mid.second, _Last, _Ideal, _Pred);
      _Last = _Mid.first;
    }
  }
}

// OFFSET: 0x00DC0B60
// FUNCTION: fn_22738
template <>
constexpr void std::_Sort_unchecked<char * *, RswNameLess>(char * * _First, char * * _Last, std::_Iter_diff_t<char * *> _Ideal, RswNameLess _Pred) {
  for (;;) {
    if (_Last - _First <= _ISORT_MAX) {
      _Insertion_sort_unchecked(_First, _Last, _Pred);
      return;
    }

    if (_Ideal <= 0) {
      _Make_heap_unchecked(_First, _Last, _Pred);
      _Sort_heap_unchecked(_First, _Last, _Pred);
      return;
    }

    auto _Mid = _Partition_by_median_guess_unchecked(_First, _Last, _Pred);
    _Ideal = (_Ideal >> 1) + (_Ideal >> 2);
    if (_Mid.first - _First < _Last - _Mid.second) {
      _Sort_unchecked(_First, _Mid.first, _Ideal, _Pred);
      _First = _Mid.second;
    } else {
      _Sort_unchecked(_Mid.second, _Last, _Ideal, _Pred);
      _Last = _Mid.first;
    }
  }
}

// OFFSET: 0x00DE9750
// FUNCTION: fn_48986
BOOL CSession::LoadBgmFileNameTable() {
  std::vector<char*> tokens;
  this->m_bgmFileNames.clear();
  this->m_bgmFileNames.reserve(512);
  const bool result = this->m_tableLoader.LoadTokens(tokens, "mp3NameTable.txt", COMMON_OBJECT_TOKENS_HASH);
  for (auto token = tokens.begin(); token != tokens.end(); token += 2) {
    this->m_bgmFileNames.push_back(std::make_pair(token[0], token[1]));
  }
  std::sort(this->m_bgmFileNames.begin(), this->m_bgmFileNames.end(), BgmFileNameLess());
  return result;
}

// OFFSET: 0x00DE5B80
// FUNCTION: fn_48985
BOOL CSession::LoadIndoorRswTable() {
  this->m_tableLoader.LoadTokens(this->m_indoorRswNames, "indoorRswTable.txt", COMMON_OBJECT_TOKENS_HASH);
  std::sort(this->m_indoorRswNames.begin(), this->m_indoorRswNames.end(), RswNameLess());
  return TRUE;
}

// OFFSET: 0x00DE4C40
// FUNCTION: fn_48984
BOOL CSession::LoadBuyingStoreItemList() {
  std::vector<char*> tokens;
  this->inventoryFilterIds.clear();
  this->inventoryFilterIds.reserve(512);
  const bool result = this->m_tableLoader.LoadTokens(tokens, "BuyingStoreItemList.txt", COMMON_OBJECT_TOKENS_HASH);
  for (auto it = tokens.begin(); it != tokens.end(); ++it) {
    this->inventoryFilterIds.push_back(std::atoi(*it));
  }
  return result;
}

// OFFSET: 0x00DF33B0
// FUNCTION: fn_23506
void CSession::LoadSessionTables() {
  CSession* session = this;
  ++g_sessionTableLoadCount;
  session->InitJobHitWaveName();
  session->LoadBgmFileNameTable();
  session->LoadIndoorRswTable();
  session->LoadMapViewParameters();
  session->InitSkillEffectIds();
  ImportMessageTable();
  g_forbiddenWords.Load("manner.txt");
  session->LoadXmlTables();
  session->LoadMapNameTable();
  LoadItemNameTables();
  Sub7739F0();
  g_simpleStringMgr->Init();
  constexpr std::array<char, 15> source = OBFUSCATE_SOURCE("Ragnarok Setup", 0x9171997D6963C9F7ULL);
  thread_local EncryptedName<sizeof(source), 0x9171997D6963C9F7ULL> setupName(source);
  if (HWND window = FindWindowA(nullptr, setupName.Text())) {
    ShowErrorDialog(LookupMessage(MSI_CLOSE_SETUP), 0);
    SendMessageA(window, WM_CLOSE, 0, 0);
  }

  session->InitFogParameterTable();
  session->LoadLuaDataFiles();
  session->InitWeaponHitWaveNames();
  session->InitResourceNameTables();
  session->InitJobSpriteNames();
  session->InitJobNameTable();
  session->InitNpcLocationRadius();
  session->InitCommandTables();
  session->InitVariables();
  session->ClearItemContainers();
  session->m_inventoryItems.erase(session->m_inventoryItems.begin(), session->m_inventoryItems.end());
  session->m_pingSamples.erase(session->m_pingSamples.begin(), session->m_pingSamples.end());
  for (int index = 0; index < 10; ++index) {
    session->equippedItems[index].Reset();
  }

  session->LoadBuyingStoreItemList();

  session->mapPositionsScaled = 0;
  session->m_mapPosListCount = -1;
  session->LoadMapPosTable();
  session->LoadExceptionMinimapNameTable();
  session->InitPetActionTable();
}
