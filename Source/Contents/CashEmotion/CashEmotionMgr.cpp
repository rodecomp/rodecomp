#include "UI/Window/WindowId.h"
#include "Contents/Skin/SkinMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "Render/DeviceContext/DCSurface.h"
#include "UI/Window/UIEnums.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Renderer.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/Texture.h"
#include "Resource/Bitmap/PaletteResource.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "UI/Buttons/UISpriteButton.h"
#include "UI/Buttons/UITextButton.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "Network/Connection/Connection.h"
#include "Contents/Tables/SimpleStringMgr.h"
#include "Network/TextEncoding.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceMgr.h"
#include "Resource/Bitmap/SkinPalette.h"
#include "Resource/Bitmap/TextureNames.h"
#include "Script/LuaScript.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UIBmpRadioBtn.h"
#include "UI/CashEmotion/UICashEmotionSprBtn.h"
#include "UI/CashEmotion/UICashEmotionPack.h"
#include "UI/CashEmotion/UICashEmotionPiece.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Buttons/UIButton.h"
#include "UI/Lists/UIScrollBar.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Items/UILapineScrollBar.h"
#include "UI/Window/InputFocus.h"
#include "UI/Window/UIFrameWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Dialogs/UINormalMB.h"
#include "UI/Window/WindowBorder.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Schedule/CheckGDISchedule.h"
#include "Contents/Schedule/EmotionSchedule.h"
#include "Contents/Schedule/TimeScheduler.h"
#include "UI/Emotion/UIEmotionWnd.h"
#include "Client/Mode/CMode.h"

#include "Network/Packets/PacketId.h"
#include "Resource/MSGSTRINGID.h"
#include "Contents/CashEmotion/CashEmotionActions.h"
#include "UI/CashEmotion/UICashEmotionListWnd.h"
#include "UI/CashEmotion/UICashEmotionMiniWnd.h"
extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

#include <algorithm>
#include <array>
#include <cctype>
#include <climits>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fmt/core.h>
#include <format>
#include <functional>
#include <iterator>
#include <map>
#include <new>
#include <utility>
#include <windows.h>

template <>
// OFFSET: 0x00596B70
// FUNCTION: fn_49464
inline std::_Func_class<int>::~_Func_class() noexcept {
  this->_Tidy();
}

template <>
// OFFSET: 0x00596B20
// FUNCTION: fn_49440
constexpr std::_Alloc_construct_ptr<std::allocator<std::_List_node<std::pair<int, Timestamp>, void*>>>::~_Alloc_construct_ptr() {
  if (_Ptr) {
    _Al.deallocate(_Ptr, 1);
  }
}

template <>
// OFFSET: 0x00597AA0
// FUNCTION: fn_49441
inline std::_List_node_emplace_op2<std::allocator<std::_List_node<std::pair<int, Timestamp>, void*>>>::~_List_node_emplace_op2() {
  if (this->_Ptr != pointer{}) {
    _Alnode_traits::destroy(this->_Al, std::addressof(this->_Ptr->_Myval));
  }
}

// STATIC: 0x013896C4
// GLOBAL: gl_24350
CCashEmotionMgr* g_cashEmotionMgr = nullptr;

// OFFSET: 0x00591F30
// FUNCTION: fn_02846
bool CCashEmotionAction_Register::Execute(int packId, int emotionId) {
  if (packId < 0 || emotionId < 0) {
    return false;
  }

  const char* name = g_cashEmotionMgr->GetEmotionName(packId, emotionId);
  if (!name) {
    return false;
  }

  if (auto* emotionWnd = g_windowMgr.emotionWnd) {
    emotionWnd->SetMacroText(name, -1);
  } else {
    UINewChatWnd* suggestions = ChatWindow();
    if (suggestions && suggestions->m_chatEdit) {
      suggestions->m_chatEdit->SetText(name);
      suggestions->m_chatEdit->Invalidate();
    }
  }

  return true;
}

// INLINED
inline bool CashEmotionPackOrder::operator()(const int& left, const int& right) const {
  const int rightId = right;
  const int leftId = left;
  const char* leftTitle = this->mgr->GetPackTitle(leftId);
  if (!leftTitle) {
    return false;
  }

  const char* rightTitle = this->mgr->GetPackTitle(rightId);
  if (!rightTitle) {
    return true;
  }

  int result = _stricmp(leftTitle, rightTitle);
  if (this->ascending) {
    return result < 0;
  }

  return result > 0;
}

// OFFSET: 0x0059D050
// FUNCTION: fn_51498
inline void CCashEmotionMgr::SortPackIds(std::vector<int>& ids, bool ascending) {
  std::sort(ids.begin(), ids.end(), CashEmotionPackOrder{this, ascending});
}

// OFFSET: 0x00592820
// FUNCTION: fn_02860
template <> template <> constexpr decltype(auto) std::_Ref_fn<CashEmotionPackOrder>::operator()<int&, int&>(int& left, int& right) {
  return this->_Fn(left, right);
}

// OFFSET: 0x00596430
// FUNCTION: fn_02915
CCashEmotionMgr::CCashEmotionMgr()
    : m_enabled(true), m_action(nullptr), basePackId(0), packs{}, m_emotionsByPack{}, emotionOrder{}, m_packNames{}, actIds{},
      m_commands{}, packOrder{} {
}

// OFFSET: 0x00598520
// FUNCTION: fn_02928
CCashEmotionMgr::~CCashEmotionMgr() {
  if (this->m_action) {
    delete this->m_action;
    this->m_action = nullptr;
  }

  g_timeScheduler->RemoveSchedulesByKey(5);
  g_timeScheduler->RemoveSchedulesByKey(6);
  g_timeScheduler->RemoveSchedulesByKey(7);
}

// OFFSET: 0x00598C70
// FUNCTION: fn_02934
void CCashEmotionMgr::Reset() {
  this->packs.clear();
  this->m_emotionsByPack.clear();
  this->emotionOrder.clear();
  this->m_searchIndex.clear();
  this->m_packNames.clear();
  this->actIds.clear();
  this->m_lastActId = 0;
  this->m_sprNames.clear();
  this->m_sprIds.clear();
  this->m_lastSprId = 0;

  for (auto& shortcut : this->m_shortcuts) {
    delete shortcut.second;
  }
  this->m_shortcuts.clear();

  this->ClearCommands();
  this->packOrder.clear();
  this->m_ownedPacks.clear();
  this->m_unownedPacks.clear();
}

// OFFSET: 0x00598F00
// FUNCTION: fn_02935
void CCashEmotionMgr::ClearOwnedPacks() {
  this->m_unownedPacks.clear();
  this->m_ownedPacks.clear();
  this->m_expiry.clear();
}

// OFFSET: 0x00598F40
// FUNCTION: fn_02936
void CCashEmotionMgr::ClearCommands() {
  for (auto& entry : this->m_commands) {
    delete entry.second;
  }

  this->m_commands.clear();
}

// OFFSET: 0x005994B0
// FUNCTION: fn_02939
int CCashEmotionMgr::FindEmotionId(const char* name) {
  if (!name || std::strlen(name) == 0) {
    return -1;
  }

  std::string key(name);
  return this->FindEmotionIdByKey(key);
}

// OFFSET: 0x00599470
// FUNCTION: fn_45926
int CCashEmotionMgr::FindEmotionIdByKey(const std::string& name) {
  auto it = this->m_emotionIds.find(name);
  return it != this->m_emotionIds.end() ? it->second : -1;
}

// OFFSET: 0x00599650
// FUNCTION: fn_02940
bool CCashEmotionMgr::Initialize() {
  if (g_cashEmotionMgr) {
    return false;
  }

  g_cashEmotionMgr = new (std::nothrow) CCashEmotionMgr;
  if (!g_cashEmotionMgr) {
    return false;
  }

  if (!g_cashEmotionMgr->m_enabled) {
    delete g_cashEmotionMgr;
    g_cashEmotionMgr = nullptr;
    return false;
  }

  return true;
}

// OFFSET: 0x00599700
// FUNCTION: fn_02941
void CCashEmotionMgr::Shutdown() {
  if (g_cashEmotionMgr) {
    g_cashEmotionMgr->Reset();
    delete g_cashEmotionMgr;
    g_cashEmotionMgr = nullptr;
  }
}

// OFFSET: 0x00599040
// FUNCTION: fn_02938
void CCashEmotionMgr::RefreshCommands() {
  this->ClearCommands();

  const unsigned int now = this->GetServerTime();
  for (auto& shortcut : this->m_shortcuts) {
    for (const CashEmotionEntry entry : shortcut.second->entries) {
      const int packId = entry.packId;
      const int emotionId = entry.emotionId;
      if (this->BasePackId() != packId && !this->IsOwnedPack(packId) && !this->IsPackAvailable(now, packId)) {
        continue;
      }

      auto it = std::as_const(this->m_commands).find(shortcut.first);
      if (this->m_commands.end() == it) {
        CashEmotionCommand* command = new CashEmotionCommand(shortcut.first, packId, emotionId);
        this->m_commands.emplace(shortcut.first, command);
      } else {
        it->second->Add(packId, emotionId);
      }
    }
  }
}

// OFFSET: 0x00599730
// FUNCTION: fn_02942
void CCashEmotionMgr::ProcessChatCommand(const char* command) {
  UINewChatWnd* chatWnd = ChatWindow();
  if (!chatWnd) {
    return;
  }

  UIWindow* suggestions = chatWnd->m_suggestions;
  if (!suggestions) {
    return;
  }

  if (!command || std::strlen(command) < 1 || command[0] != '/') {
    chatWnd->ShowSuggestions(0);
    return;
  }

  CashEmotionCommand* actionId;
  {
    ++command;
    std::string key(command);
    actionId = this->FindCommand(key);
  }

  if (actionId == 0) {
    this->HideSuggestions();
  } else {
    chatWnd->ShowSuggestions(1);
    static_cast<UICashEmotionMiniWnd*>(suggestions)->Select(actionId);
  }
}

// OFFSET: 0x00599840
// FUNCTION: fn_45457
int CCashEmotionMgr::GetActFilePath(const char* name, bool add) {
  return this->RegisterFileName(this->actIds, this->m_packNames, [this]() { return ++this->m_lastActId; }, name, add);
}

// OFFSET: 0x0059A560
// FUNCTION: fn_51493
const char* CCashEmotionMgr::FindFileName(CashEmotionFileNames& names, int id) {
  auto it = names.find(id);
  if (names.end() == it) {
    return nullptr;
  }

  return it->second.c_str();
}

// OFFSET: 0x005998C0
// FUNCTION: fn_02943
const char* CCashEmotionMgr::GetPackName(int packId) {
  return this->FindFileName(this->m_packNames, packId);
}

// OFFSET: 0x00599930
// FUNCTION: fn_02944
std::vector<int> CCashEmotionMgr::FindBaseEmotions(const char* filter) {
  std::vector<int> result;

  auto it = this->emotionOrder.find(this->BasePackId());
  if (this->emotionOrder.end() == it) {
    return result;
  }

  result.reserve(it->second.size());
  if (filter) {
    std::vector<int> others;
    others.reserve(it->second.size());

    for (int emotionId : it->second) {
      const char* name = this->GetBaseEmotionName(emotionId);
      if (!name) {
        continue;
      }

      if (std::strstr(name, filter)) {
        result.push_back(emotionId);
      } else {
        others.push_back(emotionId);
      }
    }

    this->SortPackIds(result, true);
    for (const int& emotionId : others) {
      result.push_back(emotionId);
    }
  } else {
    std::copy(it->second.cbegin(), it->second.cend(), std::back_inserter(result));
  }

  return result;
}

// OFFSET: 0x00599C60
// FUNCTION: fn_02945
CashEmotionTable* CCashEmotionMgr::GetBasePackEmotions() {
  return this->GetPackEmotionTable(this->BasePackId());
}

// OFFSET: 0x00599CA0
// FUNCTION: fn_02946
int CCashEmotionMgr::GetSpecialEmotion(CashEmotionSpecial type) {
  auto it = this->m_specials.find(type);
  if (this->m_specials.end() != it) {
    return it->second;
  }

  return this->LookupSpecialEmotion(type);
}

// OFFSET: 0x00599D00
// FUNCTION: fn_02947
CashEmotionData* CCashEmotionMgr::GetEmotionData(int packId, int emotionId) {
  if (packId < 0 || emotionId < 0) {
    return nullptr;
  }

  auto packIt = this->m_emotionsByPack.find(packId);
  if (this->m_emotionsByPack.end() == packIt) {
    return nullptr;
  }

  auto emoIt = packIt->second.find(emotionId);
  if (packIt->second.end() == emoIt) {
    return nullptr;
  }

  return &emoIt->second;
}

// OFFSET: 0x00599D70
// FUNCTION: fn_02948
const char* CCashEmotionMgr::GetEmotionName(int packId, int emotionId) {
  auto packIt = this->m_emotionsByPack.find(packId);
  if (this->m_emotionsByPack.end() == packIt) {
    return nullptr;
  }

  auto emoIt = packIt->second.find(emotionId);
  if (packIt->second.end() == emoIt) {
    return nullptr;
  }

  return emoIt->second.name.c_str();
}

// OFFSET: 0x00599910
// FUNCTION: fn_45928
const char* CCashEmotionMgr::GetBaseEmotionName(int emotionId) {
  return this->GetEmotionName(this->BasePackId(), emotionId);
}

// OFFSET: 0x00599DE0
// FUNCTION: fn_02949
std::vector<int> CCashEmotionMgr::GetPackEmotions(int packId) {
  std::vector<int> result;

  auto it = this->emotionOrder.find(packId);
  if (this->emotionOrder.end() == it) {
    return result;
  }

  result.reserve(it->second.size());
  for (int emotionId : it->second) {
    result.push_back(emotionId);
  }

  return result;
}

// OFFSET: 0x00599F40
// FUNCTION: fn_52209
int CCashEmotionMgr::GetLocalTime() const {
  return _time32(nullptr);
}

// OFFSET: 0x00599F50
// FUNCTION: fn_51488
CashEmotionCommand* CCashEmotionMgr::FindShortcut(const std::string& name) {
  auto it = this->m_shortcuts.find(name);
  return this->m_shortcuts.end() != it ? it->second : nullptr;
}

// OFFSET: 0x00599F90
// FUNCTION: fn_51491
std::pair<int, int>* CCashEmotionMgr::FindSearchEntry(const std::string& name) {
  auto it = this->m_searchIndex.find(name);
  if (it != this->m_searchIndex.end()) {
    return &it->second;
  }

  return nullptr;
}

// OFFSET: 0x0059A010
// FUNCTION: fn_02950
int CCashEmotionMgr::GetEarliestExpiry() {
  int earliest = INT_MAX;
  for (const auto& expiry : this->m_expiry) {
    earliest = std::min<int>(earliest, expiry.second.seconds);
  }

  return earliest;
}

// OFFSET: 0x0059A040
// FUNCTION: fn_02951
CashEmotionTable* CCashEmotionMgr::GetPackEmotionTable(int packId) {
  auto it = this->m_emotionsByPack.find(packId);
  if (this->m_emotionsByPack.end() != it) {
    return &it->second;
  }

  return nullptr;
}

// OFFSET: 0x0059A080
// FUNCTION: fn_02952
CashEmotionPack* CCashEmotionMgr::GetPack(int packId) {
  auto it = this->packs.find(packId);
  if (this->packs.end() == it) {
    return nullptr;
  }

  return &it->second;
}

// OFFSET: 0x0059A0C0
// FUNCTION: fn_02953
const char* CCashEmotionMgr::GetPackTitle(int packId) {
  auto it = this->packs.find(packId);
  if (this->packs.end() == it) {
    return nullptr;
  }

  return it->second.name.c_str();
}

// OFFSET: 0x0059A110
// FUNCTION: fn_02954
int CCashEmotionMgr::GetPackPrice(int packId) {
  auto it = this->packs.find(packId);
  if (this->packs.end() == it) {
    return -1;
  }

  return it->second.price;
}

// OFFSET: 0x0059A150
// FUNCTION: fn_02955
Timestamp* CCashEmotionMgr::FindExpiry(int packId) {
  auto it = std::find_if(this->m_expiry.begin(), this->m_expiry.end(), [packId](const auto& entry) { return entry.first == packId; });

  if (this->m_expiry.end() != it) {
    return &it->second;
  }

  return nullptr;
}

// OFFSET: 0x0059A180
// FUNCTION: fn_51492
CashEmotionCommand* CCashEmotionMgr::FindCommand(const std::string& name) {
  auto it = this->m_commands.find(name);
  return this->m_commands.end() != it ? it->second : nullptr;
}

// OFFSET: 0x0059A1C0
// FUNCTION: fn_02956
std::vector<int> CCashEmotionMgr::SortOwnedPacks(const char* filter) {
  return this->SortPacks(this->m_ownedPacks, filter);
}

// OFFSET: 0x0059C380
// FUNCTION: fn_49233
void CCashEmotionMgr::AddName(CashEmotionFileNames& names, int id, const char* key) {
  names.emplace(id, static_cast<const char*>(key));
}

// OFFSET: 0x0059C280
// FUNCTION: fn_49232
int CCashEmotionMgr::AddFileName(
  std::string& lowered, std::unordered_map<std::string, int>& ids, CashEmotionFileNames& names, std::function<int()> generator
) {
  int id = generator();
  auto existing = names.find(id);
  if (names.end() != existing) {
    return -1;
  }

  auto inserted = ids.emplace(lowered, id);
  if (inserted.second == true) {
    this->AddName(names, id, inserted.first->first.c_str());
    return id;
  }

  return -1;
}

// OFFSET: 0x0059A220
// FUNCTION: fn_02957
int CCashEmotionMgr::RegisterFileName(
  std::unordered_map<std::string, int>& ids, CashEmotionFileNames& names, std::function<int()> nextId, const char* name, bool add
) {
  std::string lowered(name);
  auto dest = lowered.begin();
  std::ranges::transform(lowered.begin(), lowered.end(), dest, [](unsigned char c) { return static_cast<char>(tolower(c)); });

  int result;
  auto found = ids.find(name);
  if (ids.end() != found) {
    result = found->second;
  } else if (add == true) {
    result = this->AddFileName(lowered, ids, names, nextId);
  } else {
    result = -1;
  }

  return result;
}

// OFFSET: 0x0059A5B0
// FUNCTION: fn_02958
unsigned int CCashEmotionMgr::GetPackEndTime(int packId) {
  auto it = this->packs.find(packId);
  if (this->packs.end() == it) {
    return 0;
  }

  return it->second.endTime;
}

// OFFSET: 0x0059A5F0
// FUNCTION: fn_02959
unsigned int CCashEmotionMgr::GetPackStartTime(int packId) {
  auto it = this->packs.find(packId);
  if (this->packs.end() == it) {
    return 0;
  }

  return it->second.startTime;
}

// OFFSET: 0x0059A630
// FUNCTION: fn_02960
void CCashEmotionMgr::Search(
  const char* text, std::vector<std::pair<int, int>>& basePack, std::vector<std::pair<int, int>>& ownedPacks, std::vector<std::pair<int, int>>& otherPacks
) {
  if (!text || std::strlen(text) < 1) {
    return;
  }

  for (auto& entry : this->m_searchIndex) {
    if (entry.first.find(text) == std::string::npos) {
      continue;
    }

    if (this->BasePackId() == entry.second.first) {
      this->AddSearchResult(basePack, entry.second);
    } else if (this->IsOwnedPack(entry.second.first)) {
      this->AddSearchResult(ownedPacks, entry.second);
    } else {
      this->AddSearchResult(otherPacks, entry.second);
    }
  }
}

// OFFSET: 0x0059A7C0
// FUNCTION: fn_02961
void CCashEmotionMgr::AddSearchResult(std::vector<std::pair<int, int>>& results, const std::pair<int, int>& entry) {
  auto found = results.begin();
  for (; found != results.end(); ++found) {
    if (*found == entry) {
      break;
    }
  }
  if (results.end() == found) {
    results.push_back(entry);
  }
}

// OFFSET: 0x0059A820
// FUNCTION: fn_02962
std::vector<int> CCashEmotionMgr::SortPacks(const std::vector<int>& packs, const char* filter) {
  if (filter && std::strlen(filter) != 0) {
    const std::size_t count = packs.size();
    std::vector<int> matched;
    matched.reserve(count);
    std::vector<int> others;
    others.reserve(count);

    for (int packId : packs) {
      const char* title = this->GetPackTitle(packId);
      if (title) {
        if (std::strstr(title, filter)) {
          matched.push_back(packId);
        } else {
          others.push_back(packId);
        }
      } else {
        others.push_back(packId);
      }
    }

    this->SortPackIds(matched, true);
    this->SortPackIds(others, true);
    for (const int& packId : others) {
      matched.push_back(packId);
    }

    return matched;
  } else {
    std::vector<int> result(packs);
    this->SortPackIds(result, true);
    return result;
  }
}

// OFFSET: 0x0059ABC0
// FUNCTION: fn_45458
int CCashEmotionMgr::GetSprFilePath(const char* name, bool add) {
  return this->RegisterFileName(this->m_sprIds, this->m_sprNames, [this]() { return ++this->m_lastSprId; }, name, add);
}

// OFFSET: 0x0059AC40
// FUNCTION: fn_02963
const char* CCashEmotionMgr::GetSprFileName(int sprId) {
  return this->FindFileName(this->m_sprNames, sprId);
}

// OFFSET: 0x0059AC90
// FUNCTION: fn_51494
short CCashEmotionMgr::GetLocalBias() {
  TIME_ZONE_INFORMATION info;
  if (GetTimeZoneInformation(&info) == TIME_ZONE_ID_INVALID) {
    return 0;
  }

  return static_cast<short>(-info.Bias);
}

// OFFSET: 0x0059ACE0
// FUNCTION: fn_02964
std::vector<int> CCashEmotionMgr::SortUnownedPacks(const char* filter) {
  return this->SortPacks(this->m_unownedPacks, filter);
}

// OFFSET: 0x0059AD40
// FUNCTION: fn_02965
int CCashEmotionMgr::GetPackPeriod(int packId) {
  auto it = this->packs.find(packId);
  if (this->packs.end() == it) {
    return 0;
  }

  return it->second.period;
}

// OFFSET: 0x0059AD80
// FUNCTION: fn_02966
void CCashEmotionMgr::LoadScripts() {
  g_session.m_hotkeyScript->Register("c_InsertPackInfo", InsertPackInfo);
  g_session.m_hotkeyScript->Register("c_InsertEmotionEnum", InsertEmotionEnum);
  g_session.m_hotkeyScript->Register("c_InsertEmotionListTable", InsertEmotionListTable);
  g_session.m_hotkeyScript->Register("c_InsertEmotionMsgListTable", InsertEmotionMsgListTable);
  g_session.m_hotkeyScript->Register("c_InsertEmotionMsgListTableForCustom", InsertEmotionMsgListTableForCustom);
  g_session.m_hotkeyScript->Register("c_InsertEmotionVarientListTable", InsertEmotionVarientListTable);
  g_session.m_hotkeyScript->Register("c_InsertEmotionGroup", InsertEmotionGroup);
  g_session.m_hotkeyScript->Register("c_InsertOrderList", InsertOrderList);

  g_session.m_hotkeyScript->Load("Lua Files\\CashEmotion\\CashEmotionClientSetting", true, false);
  g_session.m_hotkeyScript->Call("getEmotionClientSetting", "s>d", "IntendedDelay", &this->intendedDelay);

  g_session.m_hotkeyScript->Load("Lua Files\\CashEmotion\\CashEmotionListDefine_F", true, false);
  g_session.m_hotkeyScript->Load("Lua Files\\CashEmotion\\CashEmotionListDefine", true, false);
  g_session.m_hotkeyScript->Load("Lua Files\\CashEmotion\\CashEmotionList_F", true, false);
  g_session.m_hotkeyScript->Load("Lua Files\\CashEmotion\\CashEmotionList", true, false);
  g_session.m_hotkeyScript->Call("main_emotion", "");

  this->m_action = new (std::nothrow) CCashEmotionAction_Play;
}

// INLINED
template <int Site>
static inline int FindEmotionIdByName(CCashEmotionMgr* mgr, const char* name) {
  std::string key(name);
  return mgr->FindEmotionIdByKey(key);
}

// INLINED
static int
RegisterSpecialEmotion(std::unordered_map<CashEmotionSpecial, int, CashEmotionSpecialHash>& specials, CashEmotionSpecial& type, int& emotionId) {
  auto [key, value] = std::tie(type, emotionId);
  specials.emplace(key, value);
  return emotionId;
}

// INLINED
template <int Site>
static inline int RegisterSpecialEmotion(
  CCashEmotionMgr* mgr, std::unordered_map<CashEmotionSpecial, int, CashEmotionSpecialHash>& specials, CashEmotionSpecial type, const char* name
) {
  int emotionId = FindEmotionIdByName<Site>(mgr, name);
  return RegisterSpecialEmotion(specials, type, emotionId);
}

// OFFSET: 0x0059B320
// FUNCTION: fn_02967
int CCashEmotionMgr::LookupSpecialEmotion(CashEmotionSpecial type) {
  switch (type) {
  case CashEmotionSpecial::ChatProhibit:
    return RegisterSpecialEmotion<0>(this, this->m_specials, type, "ET_CHAT_PROHIBIT");
  case CashEmotionSpecial::Yut:
    return RegisterSpecialEmotion<1>(this, this->m_specials, type, "ET_YUT1");
  case CashEmotionSpecial::Dice:
    return RegisterSpecialEmotion<2>(this, this->m_specials, type, "ET_DICE1");
  case CashEmotionSpecial::Sweat:
    return this->LookupSpecialEmotion(type, "ET_SWEAT");
  case CashEmotionSpecial::Chup:
    return this->LookupSpecialEmotion(type, "ET_CHUP");
  default:
    return -1;
  }
}

// INLINED
static inline int FindEmotionIdByName(CCashEmotionMgr* mgr, const char* name, std::size_t length) {
  std::string key(name, length);
  return mgr->FindEmotionIdByKey(key);
}

// OFFSET: 0x0059B660
// FUNCTION: fn_02968
int CCashEmotionMgr::LookupSpecialEmotion(CashEmotionSpecial type, const char* name) {
  if (!name) {
    return -1;
  }

  const std::size_t length = std::strlen(name);
  if (length == 0) {
    return -1;
  }

  int emotionId = FindEmotionIdByName(this, name, length);
  return RegisterSpecialEmotion(this->m_specials, type, emotionId);
}

// INLINED
static void InsertShortcut(std::unordered_map<std::string, CashEmotionCommand*>& shortcuts, const std::string& name, CashEmotionCommand* shortcut) {
  if (shortcut) {
    shortcuts.try_emplace(name, shortcut);
  }
}

// OFFSET: 0x0059B7F0
// FUNCTION: fn_51495
void CCashEmotionMgr::AddEmotionId(std::string& name, int id) {
  this->m_emotionIds.emplace(name, id);
}

// OFFSET: 0x0059B820
// FUNCTION: fn_02969
void CCashEmotionMgr::AddShortcut(const std::string& name, int packId, int emotionId) {
  auto it = this->m_shortcuts.find(name);
  if (this->m_shortcuts.end() != it) {
    it->second->Add(packId, emotionId);
    return;
  }

  InsertShortcut(this->m_shortcuts, name, new (std::nothrow) CashEmotionCommand(name, packId, emotionId));
}

// OFFSET: 0x0059B8F0
// FUNCTION: fn_02970
bool CCashEmotionMgr::AddEmotion(int packId, int emotionId, const char* name, int actionIndex, int frameIndex, const char* actFile, const char* sprFile) {
  const int actId = this->GetActFilePath(actFile, true);
  const int sprId = this->GetSprFilePath(sprFile, true);

  bool inserted = false;
  auto it = this->m_emotionsByPack.find(packId);
  if (this->m_emotionsByPack.end() != it) {
    auto result = it->second.try_emplace(emotionId, packId, emotionId, name, actionIndex, frameIndex, actId, sprId);
    return result.second;
  }

  CashEmotionTable table;
  auto result = table.try_emplace(emotionId, packId, emotionId, name, actionIndex, frameIndex, actId, sprId);
  if (result.second == true) {
    auto added = this->m_emotionsByPack.emplace(packId, table);
    inserted = added.second;
  }

  return inserted;
}

// OFFSET: 0x0059BB20
// FUNCTION: fn_48924
void CCashEmotionMgr::AddSearchKey(int packId, int emotionId, const char* key) {
  if (!key || std::strlen(key) == 0) {
    return;
  }

  this->m_searchIndex.try_emplace(key, packId, emotionId);
}

// OFFSET: 0x0059BC30
// FUNCTION: fn_02971
void CCashEmotionMgr::InsertEmotion(const int packId, const int emotionId, int actionIndex, int frameIndex, const char* actFile, const char* sprFile) {
  const char* packName = this->GetPackTitle(packId);
  if (!packName) {
    return;
  }

  const char* baseName = this->GetBaseEmotionName(emotionId);
  if (!baseName) {
    return;
  }

  std::string name = FormatOwnedString("%s_%s", baseName, packName);
  this->AddEmotion(packId, emotionId, name.c_str(), actionIndex, frameIndex, actFile, sprFile);

  auto addSearchKey = [this](int packId, int emotionId, const char* key) {
    if (!key || std::strlen(key) == 0) {
      return;
    }
    this->m_searchIndex.try_emplace(key, packId, emotionId);
  };
  addSearchKey(packId, emotionId, name.c_str());

  if (std::strlen(baseName) > 1) {
    this->AddShortcut(baseName + 1, packId, emotionId);
  }
}

// OFFSET: 0x0059C4F0
// FUNCTION: fn_02976
bool CCashEmotionMgr::PlaySearchedEmotion(const std::string& name) {
  if (!this->m_action) {
    return false;
  }

  const auto* emotion = this->FindSearchEntry(name);
  if (!emotion) {
    return false;
  }

  return this->m_action->Execute(emotion->first, emotion->second);
}

// OFFSET: 0x0059BED0
// FUNCTION: fn_46475
void CCashEmotionMgr::AddEmotionOrder(int packId, int emotionId) {
  auto it = this->emotionOrder.find(packId);
  if (this->emotionOrder.end() != it) {
    const auto found = std::find(it->second.begin(), it->second.end(), emotionId);
    if (it->second.end() == found) {
      it->second.push_back(emotionId);
    }
  } else {
    std::vector<int> order;
    order.insert(order.end(), emotionId);
    this->emotionOrder.emplace(packId, std::move(order));
  }
}

// OFFSET: 0x0059C020
// FUNCTION: fn_46474
void CCashEmotionMgr::AddPack(int packId, const char* name, int price, unsigned int startTime, unsigned int endTime, int period, int saleBadge) {
  if (this->packs.try_emplace(packId, name, price, startTime, endTime, period, static_cast<char>(saleBadge)).second == true) {
    this->packOrder.push_back(packId);
  }
}

// OFFSET: 0x0059C0A0
// FUNCTION: fn_02972
void CCashEmotionMgr::SetOwnedPack(int packId, unsigned int expiry) {
  if (packId <= 0) {
    return;
  }

  std::vector<int>& owned = this->m_ownedPacks;
  auto found = std::find(owned.begin(), owned.end(), packId);
  if (owned.end() == found) {
    owned.push_back(packId);

    auto unowned = std::find(this->m_unownedPacks.begin(), this->m_unownedPacks.end(), packId);

    if (this->m_unownedPacks.end() != unowned) {
      this->m_unownedPacks.erase(unowned);
    }
  }

  this->SetPackExpiry(packId, expiry);
}

// OFFSET: 0x0059D440
// FUNCTION: fn_49236
void CCashEmotionMgr::SetPackExpiry(int packId, unsigned int expiry) {
  auto it = this->m_expiry.begin();
  for (const auto last = this->m_expiry.end(); it != last; ++it) {
    if (it->first == packId) {
      break;
    }
  }

  if (this->m_expiry.end() != it) {
    if (expiry) {
      it->second.Set(expiry);
    } else {
      this->m_expiry.erase(it);
    }
    return;
  }

  if (expiry > 0) {
    this->m_expiry.emplace_back(packId, expiry);
  }
}

// OFFSET: 0x0059C3A0
// FUNCTION: fn_02973
bool CCashEmotionMgr::IsChatProhibitEmotion(int emotionId) {
  if (emotionId < 0) {
    return false;
  }

  return this->GetSpecialEmotion(CashEmotionSpecial::ChatProhibit) == emotionId;
}

// OFFSET: 0x0059C410
// FUNCTION: fn_02974
bool CCashEmotionMgr::IsPackAvailable(unsigned int now, int packId) {
  CashEmotionPack* pack = this->GetPack(packId);
  if (!pack) {
    return false;
  }

  return pack->IsAvailable(now);
}

// OFFSET: 0x0059C490
// FUNCTION: fn_02975
bool CCashEmotionMgr::IsOwnedPack(int packId) {
  return this->m_ownedPacks.end() != std::find(this->m_ownedPacks.begin(), this->m_ownedPacks.end(), packId);
}

// OFFSET: 0x0059C4C0
// FUNCTION: fn_48552
bool CCashEmotionMgr::IsUnownedPack(int packId) {
  return this->m_unownedPacks.end() != std::find(this->m_unownedPacks.begin(), this->m_unownedPacks.end(), packId);
}

// OFFSET: 0x0059C580
// FUNCTION: fn_51496
bool CCashEmotionMgr::PlayEmotion(int packId, int emotionId) {
  if (!this->m_action) {
    return false;
  }

  return this->m_action->Execute(packId, emotionId);
}

// OFFSET: 0x0059C5A0
// FUNCTION: fn_02977
bool CCashEmotionMgr::RemoveExpiredPacks() {
  bool expired = false;
  auto* listWnd = g_windowMgr.cashEmotionListWnd;
  const __time32_t now = this->GetServerTime();

  auto isExpired = [&](const auto& entry) { return entry.second.IsBefore(now + 1); };

  for (auto it = this->m_expiry.begin(); it != this->m_expiry.end();) {
    if (isExpired(*it)) {
      this->RemoveOwnedPack(it->first, false, false);
      it = this->m_expiry.erase(it);
      expired = true;
    } else {
      if (listWnd) {
        listWnd->UpdateExpiry(it->first, &it->second);
      }
      ++it;
    }
  }

  return expired;
}

// INLINED
static void RemovePack(std::vector<int>& packs, int packId) {
  auto found = std::find(packs.begin(), packs.end(), packId);

  if (packs.end() != found) {
    packs.erase(found);
  }
}

// OFFSET: 0x0059C730
// FUNCTION: fn_02978
void CCashEmotionMgr::RemoveOwnedPack(int packId, bool refresh, bool clearExpiry) {
  RemovePack(this->m_ownedPacks, packId);

  auto unowned = std::find(this->m_unownedPacks.begin(), this->m_unownedPacks.end(), packId);

  if (this->m_unownedPacks.end() == unowned) {
    this->m_unownedPacks.push_back(packId);
  }

  if (refresh) {
    if (auto* listWnd = g_windowMgr.cashEmotionListWnd) {
      listWnd->RefreshPackLists();
    }
  }

  if (clearExpiry) {
    auto it = std::find_if(this->m_expiry.begin(), this->m_expiry.end(), [packId](const auto& entry) { return packId == entry.first; });

    if (this->m_expiry.end() != it) {
      this->m_expiry.erase(it);
    }
  }
}

// OFFSET: 0x0059C860
// FUNCTION: fn_02979
std::pair<bool, int> CCashEmotionMgr::RefreshUnownedPacks() {
  bool changed = false;
  const unsigned int now = this->GetServerTime();

  std::unordered_map<int, char> owned;
  for (int packId : this->m_ownedPacks) {
    owned.emplace(packId, 1);
  }

  std::unordered_map<int, char> unowned;
  for (int packId : this->m_unownedPacks) {
    unowned.emplace(packId, 1);
  }

  std::vector<int> packs;
  const int total = static_cast<int>(this->packOrder.size());
  const int ownedCount = static_cast<int>(this->m_ownedPacks.size());
  packs.reserve(total > ownedCount ? total - ownedCount : 0);

  int nextTime = INT_MAX;
  for (int packId : this->packOrder) {
    CashEmotionPack* pack = this->GetPack(packId);
    if (!pack) {
      continue;
    }

    const unsigned int startTime = pack->startTime;
    const unsigned int endTime = pack->endTime;
    if ((startTime == 0 && endTime == 0) || (endTime == 0 && startTime <= now) || (startTime <= 0 && now < endTime) ||
        (now >= startTime && now < endTime)) {
      if (!owned.contains(packId)) {
        packs.push_back(packId);
      }
      if ((startTime <= 0 && endTime == 0) || (endTime == 0 && startTime <= now)) {
        continue;
      }
    }

    if (startTime > now && static_cast<int>(startTime) < nextTime) {
      nextTime = startTime;
    }
    if (endTime > now && static_cast<int>(endTime) < nextTime) {
      nextTime = endTime;
    }
  }

  for (int packId : packs) {
    if (!unowned.contains(packId)) {
      changed = true;
    }
  }

  if (packs != this->m_unownedPacks) {
    changed = true;
  }
  if (changed) {
    this->m_unownedPacks.clear();
    this->m_unownedPacks.reserve(packs.size());
    this->m_unownedPacks = packs;
  }

  return {changed, nextTime};
}

// OFFSET: 0x0059CD60
// FUNCTION: fn_02980
void LuaScript::Register(std::string name, int (*function)(lua_State*)) {
  lua_register(this->m_state, name.c_str(), function);
}

// OFFSET: 0x0059CDE0
// FUNCTION: fn_02981
void CCashEmotionMgr::SetServerTime(int param) {
  this->serverTimeOffset = _time32(nullptr) - param;
}

// OFFSET: 0x0059CE00
// FUNCTION: fn_02982
void CCashEmotionMgr::SetServerTimeZone(short serverBias) {
  const int offset = (serverBias - this->GetLocalBias()) * 60;
  this->serverTimezoneOffset = offset;
  for (auto& entry : this->packs) {
    CashEmotionPack& pack = entry.second;
    if (pack.originalStartTime) {
      pack.startTime = pack.originalStartTime - offset;
    }
    if (pack.originalEndTime) {
      pack.endTime = pack.originalEndTime - offset;
    }
  }
}

// OFFSET: 0x0059CE90
// FUNCTION: fn_51497
void CCashEmotionMgr::ShowMessageBox(const std::string& caption, const std::string& text) {
  MessageBoxA(nullptr, text.c_str(), caption.c_str(), MB_OK);
}

// OFFSET: 0x0059CEC0
// FUNCTION: fn_02983
void CCashEmotionMgr::ShowErrorMessage(const char* key, int value) {
  const char* format = g_simpleStringMgr->GetString(key);
  if (!format) {
    return;
  }

  const std::string text = fmt::format(format, value);
  this->ShowMessageBox("", text);
}

// OFFSET: 0x0059D040
// FUNCTION: fn_02984
void CCashEmotionMgr::EmptyHandler59D040(int, int) {
}

// OFFSET: 0x0059D090
// FUNCTION: fn_02985
void CCashEmotionMgr::AcquirePack(int packId, unsigned int expiry) {
  if (packId <= 0) {
    return;
  }

  this->SetOwnedPack(packId, expiry);
  this->selectedPackId = -1;

  UICashEmotionListWnd* listWnd = g_windowMgr.cashEmotionListWnd;
  if (listWnd) {
    listWnd->ResetLists();
    listWnd->RefreshSelection();
    listWnd->RestartExpirySchedule();
  }
}

// OFFSET: 0x0059D0E0
// FUNCTION: fn_51499
std::string CCashEmotionMgr::LocalTimeText(const __time32_t* time) {
  std::tm date;
  if (_localtime32_s(&date, time) != 0) {
    return g_emptyString;
  }

  char text[64];
  if (asctime_s(text, sizeof(text), &date) != 0) {
    return g_emptyString;
  }

  return text;
}

// OFFSET: 0x0059D1D0
// FUNCTION: fn_51500
std::string CCashEmotionMgr::UtcTimeText(const __time32_t* time) {
  std::tm date;
  if (_gmtime32_s(&date, time) != 0) {
    return g_emptyString;
  }

  char text[64];
  if (asctime_s(text, sizeof(text), &date) != 0) {
    return g_emptyString;
  }

  return text;
}

// OFFSET: 0x0059D2C0
// FUNCTION: fn_02986
bool CCashEmotionMgr::UpdatePurchasedPackExpiry() {
  auto* listWnd = g_windowMgr.cashEmotionListWnd;
  if (!listWnd) {
    return false;
  }

  for (auto it = this->m_expiry.begin(); it != this->m_expiry.end();) {
    if (it->second.IsBeforeNow()) {
      this->RemoveOwnedPack(it->first, false, false);
      it = this->m_expiry.erase(it);
    } else {
      listWnd->UpdateExpiry(it->first, &it->second);
      ++it;
    }
  }

  listWnd->RefreshPackLists();
  if (this->m_expiry.size() != 0) {
    return true;
  }

  return false;
}

// OFFSET: 0x0059D5A0
// FUNCTION: fn_52153
void CCashEmotionMgr::UpdatePackTimes(int offset) {
  for (auto& entry : this->packs) {
    CashEmotionPack& pack = entry.second;
    if (pack.originalStartTime != 0) {
      pack.startTime = pack.originalStartTime - offset;
    }
    if (pack.originalEndTime != 0) {
      pack.endTime = pack.originalEndTime - offset;
    }
  }
}

// OFFSET: 0x0059FC50
// FUNCTION: fn_03031
int CCashEmotionMgr::GetServerTime() {
  return this->ToServerTime(_time32(nullptr));
}

// OFFSET: 0x00599630
// FUNCTION: fn_45927
int CCashEmotionMgr::ToServerTime(int localTime) const {
  return localTime - this->serverTimeOffset - this->intendedDelay;
}

// OFFSET: 0x0059FC70
// FUNCTION: fn_03032
int CCashEmotionMgr::InsertEmotionEnum(lua_State* state) {
  std::string name = FromUtf8(luaL_checkstring(state, 1), g_textCodePage);
  int id = luaL_checkinteger(state, 2);
  g_cashEmotionMgr->AddEmotionId(name, id);
  return 1;
}

// OFFSET: 0x0059FDC0
// FUNCTION: fn_03033
int CCashEmotionMgr::InsertEmotionGroup(lua_State* state) {
  const int packId = luaL_checkinteger(state, 1);
  const int emotionId = luaL_checkinteger(state, 2);

  CCashEmotionMgr* mgr = g_cashEmotionMgr;
  const char* title = mgr->GetPackTitle(packId);
  if (title) {
    mgr->AddShortcut(title, packId, emotionId);
  }

  return 1;
}

// OFFSET: 0x0059FF10
// FUNCTION: fn_03034
int CCashEmotionMgr::InsertEmotionListTable(lua_State* state) {
  const int packId = luaL_checkinteger(state, 1);
  const int emotionId = luaL_checkinteger(state, 2);
  const std::string key = FromUtf8(luaL_checkstring(state, 3), g_textCodePage);
  const int actionIndex = luaL_checkinteger(state, 4);
  const int frameIndex = luaL_checkinteger(state, 5);
  const std::string actFile = FromUtf8(luaL_checkstring(state, 6), g_textCodePage);
  const std::string sprFile = FromUtf8(luaL_checkstring(state, 7), g_textCodePage);

  if (key.empty()) {
    CCashEmotionMgr* mgr = g_cashEmotionMgr;
    mgr->AddEmotion(packId, emotionId, "", actionIndex, frameIndex, actFile.c_str(), sprFile.c_str());
    lua_pushstring(state, nullptr);
  } else {
    const char* name = g_simpleStringMgr->GetString(key.c_str());
    if (!name) {
      name = LookupMessage(FindMessageId(key.c_str()));
    }

    CCashEmotionMgr* mgr = g_cashEmotionMgr;
    lua_pushstring(state, mgr->AddEmotion(packId, emotionId, name, actionIndex, frameIndex, actFile.c_str(), sprFile.c_str()) ? name : nullptr);
  }

  return 1;
}

// OFFSET: 0x005A0290
// FUNCTION: fn_03035
int CCashEmotionMgr::InsertEmotionMsgListTable(lua_State* state) {
  const int packId = luaL_checkinteger(state, 1);
  const int emotionId = luaL_checkinteger(state, 2);
  const bool raw = luaL_checkinteger(state, 3) != 0;
  const int count = luaL_checkinteger(state, 4);

  for (int index = 5; index < count + 5; ++index) {
    std::string name =
      raw ? static_cast<const std::string&>(std::string(luaL_checkstring(state, index))) : FromUtf8(luaL_checkstring(state, index), g_textCodePage);

    g_cashEmotionMgr->AddSearchKey(packId, emotionId, name.c_str());

    if (name.find('/') == 0) {
      name.erase(name.begin());
    }

    g_cashEmotionMgr->AddShortcut(name, packId, emotionId);
  }

  return 1;
}

// OFFSET: 0x005A07F0
// FUNCTION: fn_03036
int CCashEmotionMgr::InsertEmotionMsgListTableForCustom(lua_State* state) {
  const int packId = luaL_checkinteger(state, 1);
  const int emotionId = luaL_checkinteger(state, 2);
  const int baseEmotionId = luaL_checkinteger(state, 3);

  const char* name = g_cashEmotionMgr->GetBaseEmotionName(baseEmotionId);
  if (name && std::strlen(name) > 1) {
    g_cashEmotionMgr->AddShortcut(name + 1, packId, emotionId);
  }

  return 1;
}

// OFFSET: 0x005A0940
// FUNCTION: fn_03037
int CCashEmotionMgr::InsertEmotionVarientListTable(lua_State* state) {
  const int packId = luaL_checkinteger(state, 1);
  const int emotionId = luaL_checkinteger(state, 2);
  const int actionIndex = luaL_checkinteger(state, 3);
  const int frameIndex = luaL_checkinteger(state, 4);
  const std::string actFile = FromUtf8(luaL_checkstring(state, 5), g_textCodePage);
  const std::string sprFile = FromUtf8(luaL_checkstring(state, 6), g_textCodePage);

  CCashEmotionMgr* manager = g_cashEmotionMgr;
  manager->InsertEmotion(packId, emotionId, actionIndex, frameIndex, actFile.c_str(), sprFile.c_str());
  return 1;
}

// OFFSET: 0x005A0B80
// FUNCTION: fn_03038
int CCashEmotionMgr::InsertOrderList(lua_State* state) {
  const int packId = luaL_checkinteger(state, 1);
  const int emotionId = luaL_checkinteger(state, 2);

  CCashEmotionMgr* const& manager = g_cashEmotionMgr;
  manager->AddEmotionOrder(packId, emotionId);
  return 1;
}

// OFFSET: 0x005A0CE0
// FUNCTION: fn_03039
int CCashEmotionMgr::InsertPackInfo(lua_State* state) {
  const int packId = luaL_checkinteger(state, 1);
  const std::string title = FromUtf8(luaL_checkstring(state, 2), g_textCodePage);
  const char* name = g_simpleStringMgr->GetString(title.c_str());

  const int saleType = luaL_checkinteger(state, 3);
  const int price = luaL_checkinteger(state, 4);
  bool valid = true;
  if (saleType == 0) {
    if (price != 0) {
      valid = false;
    }
  } else if (saleType == 1) {
    if (price == 0) {
      valid = false;
    }
  } else {
    valid = false;
  }

  if (!valid) {
    g_cashEmotionMgr->ShowErrorMessage("EMSG_ERR_SALE_TYPE", packId);
    return 1;
  }

  const int dateType = luaL_checkinteger(state, 5);
  unsigned int startTime = static_cast<unsigned int>(luaL_checknumber(state, 6));
  unsigned int endTime = static_cast<unsigned int>(luaL_checknumber(state, 7));
  if (dateType == 0) {
    if (endTime != 0) {
      valid = false;
    }
  } else if (dateType == 1) {
    if (endTime == 0) {
      valid = false;
    }
  } else {
    valid = false;
  }

  if (!valid) {
    g_cashEmotionMgr->ShowErrorMessage("EMSG_ERR_DATE_TYPE", packId);
    return 1;
  }

  if (startTime != 0) {
    const int year = startTime / 10000;
    const int month = startTime % 10000 / 100;
    const int day = startTime % 100;
    std::tm date = {};
    date.tm_year = year - 1900;
    date.tm_mon = month - 1;
    date.tm_mday = day;
    startTime = _mktime32(&date);
  }

  if (endTime != 0) {
    const int year = endTime / 10000;
    const int month = endTime % 10000 / 100;
    const int day = endTime % 100;
    std::tm date = {};
    date.tm_year = year - 1900;
    date.tm_mon = month - 1;
    date.tm_mday = day;
    endTime = _mktime32(&date);
  }

  const int useType = luaL_checkinteger(state, 8);
  const int period = luaL_checkinteger(state, 9);
  if (!(useType == 0 && period == 0) && !(useType == 1 && period != 0)) {
    g_cashEmotionMgr->ShowErrorMessage("EMSG_ERR_USE_TIME", packId);
    return 1;
  }

  const int saleBadge = luaL_checkinteger(state, 10);
  CCashEmotionMgr* manager = g_cashEmotionMgr;
  manager->AddPack(packId, name, price, startTime, endTime, period, saleBadge);
  return 1;
}


// OFFSET: 0x007CA8F0
// FUNCTION: fn_09454
void UICashEmotionPack::SetTitle(const char* title) {
  if (title) {
    this->m_title = title;
  } else {
    this->m_title.clear();
  }

  if (this->m_titleText) {
    this->m_titleText->Show(!this->m_title.empty());
  }
}

// OFFSET: 0x007CC870
// FUNCTION: fn_09499
UICashEmotionSprBtn::UICashEmotionSprBtn(UIWindow* target)
    : UISpriteButton2(target), m_selected(false) {
}

// OFFSET: 0x007CCE10
// FUNCTION: fn_09503
void UICashEmotionSprBtn::SetSelected(bool selected) {
  if (selected != this->m_selected) {
    this->m_selected = selected;
    this->Invalidate();
  }
}

// OFFSET: 0x00865380
// FUNCTION: fn_10924
void UISpriteButton::SetActName(const char* name) {
  this->actionName = name;
}

#pragma pack(push, 1)
struct ActorNameCacheHeader {
  /* 0000 */ std::size_t count;
};

struct ActorNameCardRecord {
  /* 0000 */ std::uint32_t id;
  /* 0004 */ int nameLength;
};

struct ActorNameStringRecord {
  /* 0000 */ int length;
};
#pragma pack(pop)

static_assert(sizeof(ActorNameCacheHeader) == 4);
static_assert(sizeof(ActorNameCardRecord) == 8);
static_assert(sizeof(ActorNameStringRecord) == 4);

// OFFSET: 0x005BFA60
// FUNCTION: fn_03499
std::size_t CActorNameCardHolder::Save(std::vector<char>& output) {
  if (this->cards.size() == 0) {
    return 0;
  }

  std::vector<char> buffer(0x400, 0);
  std::size_t offset = 4;
  reinterpret_cast<ActorNameCacheHeader*>(buffer.data())->count = this->cards.size();

  for (auto it = this->cards.begin(); it != this->cards.end(); ++it) {
    const CActorNameCard& card = it->second;
    const std::size_t needed = card.name.size() + card.partyName.size() + card.guildName.size() + card.clanName.size() + 0x14 + offset;
    if (buffer.size() < needed) {
      const std::size_t size = needed + 1;
      buffer.resize(size, 0);
    }

    reinterpret_cast<ActorNameCardRecord*>(&buffer[offset])->id = it->first;

    int length = static_cast<int>(card.name.size());
    reinterpret_cast<ActorNameCardRecord*>(&buffer[offset])->nameLength = length;
    offset += 8;
    if (length > 0) {
      std::memcpy(&buffer[offset], card.name.c_str(), length);
      offset += length;
    }

    length = static_cast<int>(card.partyName.size());
    reinterpret_cast<ActorNameStringRecord*>(&buffer[offset])->length = length;
    offset += 4;
    if (length > 0) {
      std::memcpy(&buffer[offset], card.partyName.c_str(), length);
      offset += length;
    }

    length = static_cast<int>(card.guildName.size());
    reinterpret_cast<ActorNameStringRecord*>(&buffer[offset])->length = length;
    offset += 4;
    if (length > 0) {
      std::memcpy(&buffer[offset], card.guildName.c_str(), length);
      offset += length;
    }

    length = static_cast<int>(card.clanName.size());
    reinterpret_cast<ActorNameStringRecord*>(&buffer[offset])->length = length;
    offset += 4;
    if (length > 0) {
      std::memcpy(&buffer[offset], card.clanName.c_str(), length);
      offset += length;
    }
  }

  output.assign(buffer.begin(), buffer.begin() + offset);
  return this->cards.size();
}



// OFFSET: 0x005BF870
// FUNCTION: fn_03497
std::size_t CActorNameCardHolder::Erase(std::uint32_t id) {
  return this->cards.erase(id);
}

// OFFSET: 0x005BF890
// FUNCTION: fn_03498
std::uint32_t CActorNameCardHolder::FindId(std::string name) {
  auto it = std::find_if(this->cards.begin(), this->cards.end(), [name](const std::pair<const std::uint32_t, CActorNameCard>& item) {
    const std::pair<const std::uint32_t, CActorNameCard> entry = item;
    return entry.second.name == name;
  });

  return it != this->cards.end() ? it->first : 0;
}


// OFFSET: 0x00B8C0B0
// FUNCTION: fn_19420
CNavi_Object* FindNaviObjectByName(const char* name, const std::vector<CNavi_Object*>& objects) {
  for (std::vector<CNavi_Object*>::const_iterator it = objects.begin(); it != objects.end(); ++it) {
    const CNavi_Object* object = *it;
    if (name) {
      if (object->name == std::string(name)) {
        return *it;
      }
    }
  }
  return nullptr;
}
// OFFSET: 0x00B8E4A0
// FUNCTION: fn_48962
CNavi_Object* CNaviInfo::FindMobByTitle(std::string title) {
  for (std::vector<CNavi_Object*>::iterator it = this->mobs.begin(); it != this->mobs.end(); ++it) {
    if (title == std::string((*it)->GetTitle())) {
      return *it;
    }
  }
  return nullptr;
}
// OFFSET: 0x00B8D0D0
// FUNCTION: fn_19433
bool CNavi_Object::IsNamed(const char* name) const {
  if (name == nullptr) {
    return false;
  }
  return this->name == std::string(name);
}
// OFFSET: 0x00B8D1F0
// FUNCTION: fn_51746
bool CNaviInfo::HasName(const std::string& name) const {
  return this->name == name;
}
// OFFSET: 0x00B8D230
// FUNCTION: fn_51747
bool CNaviInfo::IsSameMap(const CNaviInfo& other) const {
  return this->name == other.name;
}
// OFFSET: 0x00B8D390
// FUNCTION: fn_48943
bool CNavi_Object::IsNamed2(const char* name) const {
  if (name == nullptr) {
    return false;
  }
  return this->name == std::string(name);
}
