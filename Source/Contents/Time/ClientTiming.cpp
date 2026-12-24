#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Client/Application/ApplicationWindow.h"
#include "Client/Session/Session.h"
#include "Contents/Achievement/AchievementMgr.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Map/MapInfoMgr.h"
#include "Contents/Navigation/NavigationManager.h"
#include "File/CommonObject.h"
#include "File/File.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Script/LuaScript.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Skin/SkinMgr.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Render/DX7/RenderSystemDX7.h"
#include "Resource/MSGSTRINGID.h"
#include "UI/Events/UIRoulletteWnd.h"
#include "UI/GameSettings/GameSettingsUI.h"
#include "UI/GameSettings/TalkType.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <timeapi.h>
#include <windows.h>

// GLOBAL: gl_24705
int g_serviceMode;

// OFFSET: 0x00DDE770
// FUNCTION: fn_23399
const char* CSession::GetMapDisplayName(const char* mapName) {
  CMapInfoMgr* mapInfoMgr = g_mapInfoMgr;
  return mapInfoMgr->GetDisplayName(mapName);
}

// OFFSET: 0x00DDE800
// FUNCTION: fn_23400
std::uint32_t CSession::GetPartyMemberAid(const char* name) {
  for (const MessengerMember& member : this->m_partyMembers) {
    if (member.name == name) {
      return member.accountId;
    }
  }

  return 0;
}

// OFFSET: 0x00DE0A50
// FUNCTION: fn_23466
std::uint32_t CSession::GetServerTime() {
  return timeGetTime() - this->m_serverTimeOffset - 72;
}

// OFFSET: 0x00DFEF40
// FUNCTION: fn_23605
std::uint32_t CSession::AddPingSample(std::uint32_t sample) {
  this->m_pingSamples.push_back(sample);

  while (this->m_pingSamples.size() > 3) {
    this->m_pingSamples.erase(this->m_pingSamples.begin());
  }

  std::uint32_t sum = 0;
  for (std::uint32_t value : this->m_pingSamples) {
    sum += value;
  }

  this->m_averagePing = sum / this->m_pingSamples.size();
  return this->m_averagePing;
}

// OFFSET: 0x00E00130
// FUNCTION: fn_23637
std::uint32_t CSession::SetServerTime(std::uint32_t serverTime) {
  const std::uint32_t offset = timeGetTime() - serverTime;
  this->m_serverTimeOffset = offset;
  this->m_serverTimeAdjustCount = 0;
  return offset;
}

// OFFSET: 0x00E00160
// FUNCTION: fn_23638
void CSession::SetHotkeyDescription(const char* description, int index) {
  for (int slot = 9 * this->m_hotkeyPage; slot < 9 * (this->m_hotkeyPage + 1); ++slot) {
    if (this->m_hotkeyDescriptions[slot] == description) {
      this->m_hotkeyDescriptions[slot] = "nothing";
    }
  }

  if (std::strlen(description) == 0) {
    this->m_hotkeyDescriptions[index] = "nothing";
  } else {
    this->m_hotkeyDescriptions[index] = description;
  }
}

// OFFSET: 0x00E26430
// FUNCTION: fn_23914
void CSession::SetHotkeyDescription(const char* description, std::uint32_t skillLevel, int index) {
  for (int slot = 9 * this->m_hotkeyPage; slot < 9 * (this->m_hotkeyPage + 1); ++slot) {
    if (this->m_hotkeyDescriptions[slot] == description && this->hotkeySkillLevels[slot] == skillLevel) {
      this->m_hotkeyDescriptions[slot] = "nothing";
      this->hotkeySkillLevels[slot] = 0;
    }
  }

  if (std::strlen(description) == 0) {
    this->m_hotkeyDescriptions[index] = "nothing";
    this->hotkeySkillLevels[index] = 0;
  } else {
    this->m_hotkeyDescriptions[index] = description;
    this->hotkeySkillLevels[index] = skillLevel;
  }
}

// OFFSET: 0x00E26540
// FUNCTION: fn_23915
void CSession::SetHotkeySkillLevel(std::uint32_t skillLevel, int index) {
  this->hotkeySkillLevels[index] = skillLevel;
}

// OFFSET: 0x00E26560
// FUNCTION: fn_51826
void CSession::UppercaseAndPrint(std::string& text) {
  for (char* cursor = text.data(); *cursor; ++cursor) {
    if (islower(*cursor)) {
      *cursor -= 'a' - 'A';
    }
  }
  puts(text.c_str());
}

// OFFSET: 0x00E08750
// FUNCTION: fn_23766
SessionRecord6144 CSession::FindAchievementRecord(int key) const {
  auto found = this->achievements.find(key);
  if (found != this->achievements.end()) {
    return found->second;
  }

  return {};
}

// OFFSET: 0x00E265C0
// FUNCTION: fn_23916
void CSession::RefreshTrackedAchievement(int id) {
  auto found = std::find_if(this->trackedAchievements.begin(), this->trackedAchievements.end(), [&](SessionRecord6178 record) { return id == record.id; });
  if (found != this->trackedAchievements.end()) {
    const SessionRecord6144 progress = g_session.FindAchievementRecord(id);
    AchievementInfo info;
    g_achievementMgr->GetAchievement(info, id);
    found->completed = progress.completed;

    for (unsigned int i = 0; i < info.rewards.size(); ++i) {
      if (info.progressMode == 0) {
        if (info.rewards[i].text.size() > 40) {
          found->objectives[i].text = static_cast<const std::string&>(FormatOwnedString("- %s...", info.rewards[i].text.substr(0, 40).c_str()));
        } else {
          found->objectives[i].text = static_cast<const std::string&>(FormatOwnedString("- %s", info.rewards[i].text.c_str()));
        }

        found->objectives[i].completed = progress.objectives[i] > 0;
      } else if (info.progressMode == 1) {
        int value = progress.objectives[i];
        std::string count = FormatOwnedString("(%d/%d)", value, info.rewards[i].targetCount);
        if (info.rewards[i].text.size() + count.size() > 40) {
          found->objectives[i].text = static_cast<const std::string&>(FormatOwnedString("- %s...%s", info.rewards[i].text.substr(0, 40 - count.size()).c_str(), count.c_str()));
        } else {
          found->objectives[i].text = static_cast<const std::string&>(FormatOwnedString("- %s %s", info.rewards[i].text.c_str(), count.c_str()));
        }

        found->objectives[i].completed = value == info.rewards[i].targetCount;
      }
    }
  }
}

// OFFSET: 0x00E00230
// FUNCTION: fn_51823
void CSession::SetExchangeItem(ITEM_INFO item) {
  bool found = false;
  for (int index = 0; index < 10; ++index) {
    if (this->m_exchangeItems[index].quantity != 0 && this->m_exchangeItems[index].itemIndex == item.itemIndex) {
      this->m_exchangeItems[index].quantity = item.quantity;
      found = true;
      break;
    }
  }

  if (!found) {
    for (int index = 0; index < 10; ++index) {
      if (this->m_exchangeItems[index].quantity == 0) {
        this->m_exchangeItems[index] = item;
        break;
      }
    }
  }

  if (UIWindow* window = g_windowMgr.LookupWindow(WID_EXCHANGEUI)) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00E00320
// FUNCTION: fn_23639
void CSession::AddItemSlot(ITEM_INFO item) {
  for (int slot = 0; slot < 10; ++slot) {
    if (this->m_itemSlots[slot].quantity == 0) {
      this->m_itemSlots[slot] = item;
      break;
    }
  }

  if (UIWindow* window = g_windowMgr.LookupWindow(WID_EXCHANGEUI)) {
    window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00E003D0
// FUNCTION: fn_23640
SessionShop* CSession::GetShop(int shopId) {
  const auto found = this->m_shops.find(shopId);
  if (found != this->m_shops.end()) {
    return &found->second;
  }

  this->m_shops[shopId] = SessionShop();
  return &this->m_shops[shopId];
}

// OFFSET: 0x00E004D0
// FUNCTION: fn_23641
void CSession::SetShopFlag(int shopId, char flag) {
  if (SessionShop* shop = this->GetShop(shopId)) {
    shop->flag = static_cast<unsigned char>(flag);
  }
}

// OFFSET: 0x00E004F0
// FUNCTION: fn_23642
void CSession::SetShopItem(int shopId, unsigned int index, int itemId, int first, int second) {
  SessionShop* shop = this->GetShop(shopId);
  if (shop == nullptr) {
    return;
  }

  if (shop->items.size() <= index) {
    shop->items.resize(index + 1);
  }

  if (shop->items[index].find(itemId) == shop->items[index].end()) {
    shop->items[index][itemId] = index == 0 ? std::make_pair(1, second) : std::make_pair(first, second);
  }
}

// OFFSET: 0x00DE3B10
// FUNCTION: fn_23485
int CSession::FindShopId(std::string name) {
  std::string mapName = name;
  if (mapName.empty()) {
    mapName = this->m_navigationPlayerMap;
  }

  const auto found = this->m_nameToId.find(mapName);
  if (found == this->m_nameToId.end()) {
    return -1;
  }
  return found->second;
}

// OFFSET: 0x00E006E0
// FUNCTION: fn_23643
bool CSession::AddShopName(std::string name, int shopId) {
  if (this->FindShopId(name) != -1) {
    return true;
  }

  this->m_nameToId[name] = shopId;
  return false;
}

// OFFSET: 0x00E00910
// FUNCTION: fn_23644
void CSession::LoadNavigationScripts() {
  if (g_serviceMode == ServerPrimary) {
    if (!this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_f_krpri", true, false)) {
      return;
    }
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_Map_krpri", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_Npc_krpri", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_Mob_krpri", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_Link_krpri", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_LinkDistance_krpri", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_NpcDistance_krpri", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_Scroll_krpri", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\navi_picknpc_krpri", true, false);
  } else if (g_serviceMode == ServerSakray) {
    if (!this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_f_krSak", true, false)) {
      return;
    }
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_Map_krSak", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_Npc_krSak", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_Mob_krSak", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_Link_krSak", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_LinkDistance_krSak", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_NpcDistance_krSak", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_Scroll_krSak", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\navi_picknpc_krSak", true, false);
  } else {
    if (!this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_f_krLoc", true, false)) {
      return;
    }
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_Map_krLoc", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_Npc_krLoc", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_Mob_krLoc", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_Link_krLoc", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_LinkDistance_krLoc", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_npcDistance_krLoc", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\Navi_Scroll_krLoc", true, false);
    this->m_hotkeyScript->Load("Lua Files\\Navigation\\navi_picknpc_krLoc", true, false);
  }

  g_navigationManager.LoadScript(this->m_hotkeyScript);
}

// OFFSET: 0x00E00B30
// FUNCTION: fn_23645
void CSession::LoadRobeAlpha() {
  for (int index = 1; index < 1000; ++index) {
    int robeId = 0;
    RobeAlpha alpha;
    alpha.period = 0;
    alpha.from = 0;
    alpha.to = 0;
    LuaScript* script = this->m_hotkeyScript;

    if (!script->Call(OBFUSCATE_SOURCE_TEXT("querytransparentiteminfo", 0xD51953E763B94747ULL), OBFUSCATE_TEXT("d>dddd", 0x6373E5456BAD7B71ULL), index, &robeId, &alpha.from, &alpha.to, &alpha.period)) {
      char message[260];
      std::memset(message, 0, sizeof(message));
      std::sprintf(message, OBFUSCATE_SOURCE_TEXT("querytransparentiteminfo // %d 읽기 실패", 0x6BE143F5D31307DBULL), index);
      MessageBoxA(hWnd, message, OBFUSCATE_TEXT("Error", 0xAB5791D7AFF97F8DULL), 0);
      return;
    }

    if (!robeId) {
      return;
    }
    this->m_robeAlpha.insert({robeId, alpha});
  }
}

// OFFSET: 0x00E010B0
// FUNCTION: fn_23646
int CSession::SetPlayerSkillMode(int value) {
  this->shapeShift = value;
  return value;
}

// OFFSET: 0x00DDBB50
// FUNCTION: fn_23359
int CSession::GetPlayerSkillMode() const {
  return this->shapeShift;
}

// OFFSET: 0x00E01670
// FUNCTION: fn_23647
void CSession::UnflagInventoryItem(int id) {
  for (ITEM_INFO& entry : this->m_inventoryItems) {
    if (entry.itemIndex == static_cast<std::uint32_t>(id)) {
      entry.flagged = 0;
      break;
    }
  }
}

// OFFSET: 0x00E016A0
// FUNCTION: fn_23648
void CSession::UnflagMerchantShopItem(int id) {
  for (ITEM_INFO& entry : this->m_merchantShopItems) {
    if (entry.itemIndex == static_cast<std::uint32_t>(id)) {
      entry.flagged = 0;
      break;
    }
  }
}

// OFFSET: 0x00E016D0
// FUNCTION: fn_23649
void CSession::UnflagCartItem(int id) {
  for (ITEM_INFO& entry : this->m_cartItems) {
    if (entry.itemIndex == static_cast<std::uint32_t>(id)) {
      entry.flagged = 0;
      break;
    }
  }
}

// OFFSET: 0x00E01700
// FUNCTION: fn_23650
std::uint32_t CSession::SyncServerTime(std::uint32_t serverTime) {
  const std::uint32_t current = timeGetTime() - this->m_serverTimeOffset - 72;
  if (current + 72 < serverTime) {
    this->m_serverTimeOffset = timeGetTime() - serverTime;
    this->m_serverTimeAdjustCount = 0;
    return this->m_serverTimeOffset;
  }

  if (current + 72 > serverTime + 144) {
    if (++this->m_serverTimeAdjustCount < 4) {
      return serverTime + 144;
    }

    this->m_serverTimeOffset = timeGetTime() + 72 - current;
    this->m_serverTimeAdjustCount = 0;
    return this->m_serverTimeOffset;
  }

  this->m_serverTimeAdjustCount = 0;
  return serverTime + 144;
}

// OFFSET: 0x00E01770
// FUNCTION: fn_23651
void CSession::SaveOptionInfo() {
  std::string path = "SaveData\\OptionInfo.lua";
  this->m_hotkeyScript->Call("SaveToFileCmdOnOffValueEx", "d", 0);

  CFile input;
  if (!input.Open(path.c_str(), 0, false, true)) {
    return;
  }

  const std::uint32_t size = input.GetSize();
  char* buffer = new char[size + 1];
  input.Read(buffer, size);
  buffer[size] = '\0';
  input.Close();

  CFile output;
  if (!output.Open(path.c_str(), 0x1001, true, true)) {
    return;
  }

  output.Write(buffer, size);
  delete[] buffer;

  this->WriteOptionInteger(output, "Trilinear", g_textureFiltering);
  this->WriteOptionInteger(output, "Bgm_Volume", g_soundMgr->targetVolume);
  this->WriteOptionInteger(output, "Effect_Volume", g_soundMgr->sampleVolume);
  this->WriteOptionInteger(output, "AutoOpen1to1Window", this->m_autoOpenWhisperWindow);
  this->WriteOptionInteger(output, "AutoOpen1to1Window_Friend", this->m_autoOpenFriendWhisperWindow);
  this->WriteOptionInteger(output, "PlaySound_Open1to1Window", this->m_whisperOpenSound);
  this->WriteOptionFloat(output, "Outdoor_ViewLatitude", g_outdoorCameraPitch);
  this->WriteOptionFloat(output, "Outdoor_ViewDistance", g_outdoorCameraDistance);
  this->WriteOptionFloat(output, "Indoor_ViewLatitude", g_indoorCameraPitch);
  this->WriteOptionFloat(output, "Indoor_ViewDistance", g_indoorCameraDistance);
  this->WriteOptionString(output, "SkinName", g_skinInfo.Name());
  this->WriteOptionInteger(output, "ChannelCopID", this->m_channelCopId);

  RECT rect;
  GetWindowRect(hWnd, &rect);
  this->WriteOptionInteger(output, "Window_XPos", rect.left);
  this->WriteOptionInteger(output, "Window_YPos", rect.top);
  this->WriteOptionInteger(output, "Simplicity_SkillList", this->m_simplifiedSkillList);
  this->WriteOptionInteger(output, "Show_SkillDescript", this->m_showSkillDescription);
  this->WriteOptionInteger(output, "ChangeChatMode", g_windowMgr.chatModeChanged);
  this->WriteOptionInteger(output, "LockMouse", this->m_lockMouse);
  this->WriteOptionInteger(output, "ShowBattleFieldIcon", g_session.m_showBattleFieldIcon);
  this->WriteOptionInteger(output, "MouseExclusive", g_serviceOptions.Get(ConfineCursor));
  this->WriteOptionInteger(output, "RenderSystemReset", g_renderSystemReset);
  this->WriteOptionInteger(output, "RENDERSYSTEM", g_configuredRenderBackend);
  this->WriteOptionGuid(output, "DX9DEVICEID", g_configuredDeviceGuid);
  this->WriteOptionString(output, "DX9DEVICENAME", g_configuredDeviceName);
  this->WriteOptionInteger(output, "ISFULLSCREENMODE", g_configuredFullscreen);
  this->WriteOptionInteger(output, "WIDTH", g_configuredScreenWidth);
  this->WriteOptionInteger(output, "HEIGHT", g_configuredScreenHeight);
  this->WriteOptionInteger(output, "OLD_WIDTH", g_configuredScreenWidth);
  this->WriteOptionInteger(output, "OLD_HEIGHT", g_configuredScreenHeight);
  this->WriteOptionInteger(output, "BITPERPIXEL", g_configuredBitsPerPixel);
  this->WriteOptionInteger(output, "DEVICECNT", g_configuredDeviceCount);
  this->WriteOptionInteger(output, "MODECNT", g_configuredModeCount);
  this->WriteOptionInteger(output, "SPRITEMODE", g_effectDetailLevel);
  this->WriteOptionInteger(output, "TEXTUREMODE", g_textureDetailLevel);
  this->WriteOptionInteger(output, "bLockItemDropFromItemWnd", this->m_lockItemDrop);
  this->WriteOptionInteger(output, "bWarningPriceCheck", !this->m_skipPriceWarning);
  this->WriteOptionInteger(output, "bSoundEffectInItemSellWnd", !this->m_muteSellSound);
  this->WriteOptionInteger(output, "bGuildMemberListSort", this->m_guildMemberListSort != 0);
  this->WriteOptionInteger(output, "bBlockPrivateTab", this->m_blockPrivateTab != 0);
  this->WriteOptionInteger(output, "bShowMenuIcon", this->m_showMenuIcon != 0);
  this->WriteOptionInteger(output, "bItemDefaultSort", this->m_itemDefaultSort != 0);
  this->WriteOptionInteger(output, "bItemAscendingOrder", this->m_itemAscendingOrder != 0);
  this->WriteOptionInteger(output, "bItemDescendingOrder", this->m_itemDescendingOrder != 0);
  this->WriteOptionInteger(output, LookupMessage(MSI_EMBLEM_FRAME), g_serviceOptions.Get(TT_EMBLEM_FRAME_ON_OFF));
  this->WriteOptionInteger(output, "bExtendDamage", g_serviceOptions.Get(TT_EXTEND_DAMAGE_ON_OFF));
  this->WriteOptionInteger(output, "bShowMapName", g_serviceOptions.Get(TT_SHOW_MAP_NAME_ON_OFF));
  this->WriteOptionInteger(output, "bShowOnlyMineFootprint", g_serviceOptions.Get(TT_HIDE_FOOTPRINT_ON_OFF));
  this->WriteOptionInteger(output, LookupMessage(MSI_EXPAND_SIGHT), g_serviceOptions.Get(TT_EXPAND_SIGHT_ON_OFF));
  this->WriteOptionInteger(output, "DamageSkin", this->m_damageSkinIndex);
  this->WriteOptionInteger(output, "DamageDir", this->m_damageSkinMode);
  this->WriteOptionInteger(output, "PriorityClass", this->m_priorityClass);
  this->WriteOptionInteger(output, "bSummonTranslucent", g_serviceOptions.Get(TT_HIDE_SUMMON_ON_OFF));
  this->WriteOptionInteger(output, "bHidePlayer", g_serviceOptions.Get(TT_HIDE_PLAYER_ON_OFF));
  this->WriteOptionInteger(output, "bQuickSlot", g_serviceOptions.Get(TT_QUICK_SLOT_ON_OFF));
  output.Close();
}

// OFFSET: 0x00DE4D80
// FUNCTION: fn_23490
void CSession::LoadDamageSkinSettings() {
  g_session.m_hotkeyScript->Call("GetDamageSkinSize", ">d", &this->damageSkinCount);
  if (this->m_damageSkinIndex < 0 || this->m_damageSkinIndex >= this->damageSkinCount) {
    this->m_damageSkinIndex = 0;
  }
  if (this->m_damageSkinMode < 0 || this->m_damageSkinMode >= 4) {
    this->m_damageSkinMode = 0;
  }

  const char* resourceName = nullptr;
  const char* damageSpriteName = nullptr;
  const char* damageSkinAuxiliaryName = nullptr;
  g_session.m_hotkeyScript->Call("GetDamageResourceName", "d>sss", this->m_damageSkinIndex, &resourceName, &damageSpriteName, &damageSkinAuxiliaryName);
  if (resourceName) {
    this->m_damageResourceName = resourceName;
  }
  if (damageSpriteName) {
    this->damageSpriteName = damageSpriteName;
  }
  if (damageSkinAuxiliaryName) {
    this->damageSkinAuxiliaryName = damageSkinAuxiliaryName;
  }
  g_session.m_hotkeyScript->Call("GetDamageMillionUnit", "d>d", this->m_damageSkinIndex, &this->m_damageMillionUnit);
}

struct MapObjectLightLess {
  // INLINED
  bool operator()(const std::pair<const char*, bool>& left, const std::pair<const char*, bool>& right) const {
    return std::strcmp(left.first, right.first) < 0;
  }
};

// OFFSET: 0x00DE5230
// FUNCTION: fn_52057
BOOL CSession::LoadMapObjectLightTable() {
  std::vector<char*> tokens;
  this->m_mapObjectLights.clear();
  this->m_mapObjectLights.reserve(512);
  const bool result = this->m_tableLoader.LoadTokens(tokens, "mapObjLightTable.txt", COMMON_OBJECT_TOKENS_HASH);
  for (auto token = tokens.begin(); token != tokens.end(); token += 2) {
    const bool enabled = std::strcmp("off", token[1]) != 0;
    this->m_mapObjectLights.push_back({token[0], enabled});
  }
  std::sort(this->m_mapObjectLights.begin(), this->m_mapObjectLights.end(), MapObjectLightLess());
  return result;
}

// OFFSET: 0x00DE53C0
// FUNCTION: fn_23491
BOOL CSession::LoadExceptionMinimapNameTable() {
  std::vector<char*> tokens;
  this->m_navigationForbiddenMaps.clear();
  this->m_navigationForbiddenMaps.reserve(512);

  CCommonObject& storage = this->m_tableLoader;
  const bool loaded = storage.LoadTokens(tokens, "ExceptionMinimapNameTable.txt", COMMON_OBJECT_TOKENS_HASH);

  for (auto token = tokens.begin(); token != tokens.end(); ++token) {
    this->m_navigationForbiddenMaps.push_back(std::string(*token));
  }

  std::sort(this->m_navigationForbiddenMaps.begin(), this->m_navigationForbiddenMaps.end());
  return loaded;
}

// OFFSET: 0x00DE5620
// FUNCTION: fn_23492
BOOL CSession::InitFogParameterTable() {
  this->m_fogParameters.clear();

  CFile file;
  if (!file.Open("fogParameterTable.txt", 0, true, false)) {
    return FALSE;
  }

  const char* cursor = static_cast<const char*>(file.GetData());
  const char* end = cursor + file.GetSize();
  const char* start = cursor;
  std::string name;
  std::vector<std::string> values;

  for (; cursor < end; ++cursor) {
    switch (*cursor) {
    case '#':
      if (name.empty()) {
        name.assign(start, cursor);
      } else if (values.size() < 3) {
        values.push_back(std::string(start, cursor));
      } else {
        values.push_back(std::string(start, cursor));
        this->m_fogParameters.push_back(std::pair<std::string, std::vector<std::string>>(name, values));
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

  std::sort(this->m_fogParameters.begin(), this->m_fogParameters.end(), SessionParameterNameLess());
  file.Close();
  return TRUE;
}

struct ParameterValuesNameLess {
  // INLINED
  bool operator()(const std::pair<std::string, std::vector<int>>& left, const std::pair<std::string, std::vector<int>>& right) const {
    return std::strcmp(left.first.c_str(), right.first.c_str()) < 0;
  }
};

// OFFSET: 0x00E010C0
// FUNCTION: fn_52266
bool LoadParameterValues(std::vector<std::pair<std::string, std::vector<int>>>& parameters, const char* path) {
  parameters.clear();
  CFile file;
  if (!file.Open(path, 0, true, false)) {
    return false;
  }

  const char* cursor = static_cast<const char*>(file.GetData());
  const char* end = cursor + file.GetSize();
  const char* start = cursor;
  std::string name;
  std::vector<int> values;

  for (; cursor < end; ++cursor) {
    switch (*cursor) {
    case '@':
      parameters.push_back(std::pair<std::string, std::vector<int>>(name, values));
      name.erase();
      values.clear();
      break;
    case '#':
      if (name.empty()) {
        name.assign(start, cursor);
      } else {
        values.push_back(std::atoi(start));
      }
      start = cursor + 1;
      break;
    case '\n':
    case '\r':
      start = cursor + 1;
      break;
    }
  }

  std::sort(parameters.begin(), parameters.end(), ParameterValuesNameLess());
  file.Close();
  return true;
}

// OFFSET: 0x00DE5B40
// FUNCTION: fn_23493
void CSession::ClearHomunStatus() {
  this->moveHomunEnemy = 0;
  this->selectHomunEnemy = 0;
  this->attackHomunEnemy = 0;
  this->homunEnemyGid = 0;
  this->homunEnemyX = 0;
  this->homunEnemyY = 0;
}
