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

// STATIC: 0x013896C4
// GLOBAL: gl_24350
CCashEmotionMgr* g_cashEmotionMgr = nullptr;

// OFFSET: 0x00591CA0
// FUNCTION: fn_02839
CCashEmotionAction_Play::CCashEmotionAction_Play() : m_diceEmotion(0), m_yutEmotion(0) {
  this->RefreshSpecialEmotions();
}

// OFFSET: 0x00591E30
// FUNCTION: fn_45921
void CCashEmotionAction_Play::RefreshSpecialEmotions() {
  this->m_diceEmotion = g_cashEmotionMgr->GetSpecialEmotion(CashEmotionSpecial::Dice);
  this->m_yutEmotion = g_cashEmotionMgr->GetSpecialEmotion(CashEmotionSpecial::Yut);
}

// OFFSET: 0x00591D30
// FUNCTION: fn_02840
CCashEmotionAction_Play::~CCashEmotionAction_Play() {
}

// OFFSET: 0x00591D80
// FUNCTION: fn_02841
ICashEmotionAction::~ICashEmotionAction() {
}

// OFFSET: 0x00591E60
// FUNCTION: fn_02844
bool ICashEmotionAction::ExecuteNamed(const char* name) {
  if (!name || std::strlen(name) == 0) {
    return false;
  }

  const int emotionId = g_cashEmotionMgr->FindEmotionId(name);
  return this->Execute(g_cashEmotionMgr->BasePackId(), emotionId);
}

// OFFSET: 0x00591EB0
// FUNCTION: fn_02845
bool CCashEmotionAction_Play::Execute(int packId, int emotionId) {
  if (packId < 0 || emotionId < 0) {
    return false;
  }

  CMode* mode = g_modeMgr.currentMode;
  if (!mode) {
    return false;
  }

  if (this->m_diceEmotion == emotionId) {
    emotionId = std::ranges::max(rand() % 6, 0) + this->m_diceEmotion;
  } else if (this->m_yutEmotion == emotionId) {
    emotionId = std::ranges::max(rand() % 7, 0) + this->m_yutEmotion;
  }

  mode->SendMsg(MM_REQ_EMOTION, emotionId, packId, 0, 0);
  return true;
}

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
static CCashEmotionMgr* ReloadCashEmotionMgr() {
  return *reinterpret_cast<CCashEmotionMgr* volatile*>(&g_cashEmotionMgr);
}

// OFFSET: 0x00591FB0
// FUNCTION: fn_02847
bool CCashEmotionAction_SelectedUnPurchasedPack::Execute(int packId, int) {
  if (g_windowMgr.inputSuggestionsEnabled == 1 && ChatWindow()) {
    UINewChatWnd* suggestions = ChatWindow();
    suggestions->ShowSuggestions(0);
    if (suggestions->m_chatEdit) {
      suggestions->m_chatEdit->SetText("");
    }
    suggestions->ToggleInput();
  }

  UICashEmotionListWnd* listWnd = g_windowMgr.cashEmotionListWnd;
  if (!listWnd) {
    listWnd = static_cast<UICashEmotionListWnd*>(g_windowMgr.EnsureWindow(WID_CASHEMOTIONLISTWND));
  }

  const unsigned int now = ReloadCashEmotionMgr()->GetServerTime();
  if (ReloadCashEmotionMgr()->IsPackAvailable(now, packId)) {
    if (listWnd) {
      listWnd->ShowPack(packId);
    }
    return true;
  }

  const unsigned int endTime = ReloadCashEmotionMgr()->GetPackEndTime(packId);
  if (endTime) {
    const char* message;
    if (now < endTime) {
      message = g_simpleStringMgr->GetString("EMSG_NOT_YET_SALE_START_TIME");
    } else {
      message = g_simpleStringMgr->GetString("EMSG_EMOTION_EXPANTION_FAIL_DATE");
    }
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 255, 0, 0, 0);
  } else if (ReloadCashEmotionMgr()->GetPackStartTime(packId) > now) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(g_simpleStringMgr->GetString("EMSG_NOT_YET_SALE_START_TIME")), 255, 0, 0, 0);
  }

  return true;
}

// OFFSET: 0x00592290
// FUNCTION: fn_02849
CashEmotionCommand::CashEmotionCommand(const std::string& name, int packId, int emotionId) : name(name) {
  this->Append(packId, emotionId);
}

// OFFSET: 0x005923D0
// FUNCTION: fn_02850
void CashEmotionCommand::Add(int packId, int emotionId) {
  if (packId < 0 || emotionId < 0) {
    return;
  }

  this->entries.emplace_back(packId, emotionId);
}

// OFFSET: 0x00592420
// FUNCTION: fn_02851
__declspec(noinline) CashEmotionEntry CashEmotionCommand::Get(int index) const {
  if (index < 0 || static_cast<std::size_t>(index) >= this->entries.size()) {
    return CashEmotionEntry(-1, -1);
  }

  return this->entries[index];
}

// OFFSET: 0x00592520
// FUNCTION: fn_02856
CashEmotionData::CashEmotionData(int id, int subId, const char* name, int actionIndex, int frameIndex, int actId, int sprId)
    : id(id), subId(subId), name(name), actionIndex(actionIndex), frameIndex(frameIndex), actId(actId), sprId(sprId) {
}

// INLINED
inline bool CashEmotionPackOrder::operator()(const int& left, const int& right) const {
  const int rightId = right;
  const int leftId = left;
  const char* leftTitle = this->mgr->GetPackTitleInline(leftId);
  if (!leftTitle) {
    return false;
  }

  const char* rightTitle = this->mgr->GetPackTitleInline(rightId);
  if (!rightTitle) {
    return true;
  }

  int result = _stricmp(leftTitle, rightTitle);
  if (this->ascending) {
    return result < 0;
  }

  return result > 0;
}

// INLINED
static inline void SortPackIds(CCashEmotionMgr* mgr, std::vector<int>& ids, bool ascending) {
  std::sort(ids.begin(), ids.end(), CashEmotionPackOrder{mgr, ascending});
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

// OFFSET: 0x00599020
// FUNCTION: fn_02937
void CCashEmotionMgr::HideSuggestions() {
  if (ChatWindow()) {
    ChatWindow()->ShowSuggestions(0);
  }
}

// OFFSET: 0x00599040
// FUNCTION: fn_02938
void CCashEmotionMgr::RefreshCommands() {
  this->ClearCommands();

  const unsigned int now = this->ToServerTime(_time32(nullptr));
  for (auto& shortcut : this->m_shortcuts) {
    for (const CashEmotionEntry entry : shortcut.second->entries) {
      const int packId = entry.packId;
      const int emotionId = entry.emotionId;
      if (this->basePackId != packId && !this->IsOwnedPack(packId)) {
        const CashEmotionPack* pack = this->GetPack(packId);
        if (!pack || !pack->IsAvailable(now)) {
          continue;
        }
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
    auto it = this->m_commands.find(key);
    actionId = this->m_commands.end() != it ? it->second : nullptr;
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

// INLINED
static const char* FindFileName(CashEmotionFileNames& names, int id) {
  auto it = names.find(id);
  if (names.end() == it) {
    return nullptr;
  }

  return it->second.c_str();
}

// OFFSET: 0x005998C0
// FUNCTION: fn_02943
const char* CCashEmotionMgr::GetPackName(int packId) {
  return FindFileName(this->m_packNames, packId);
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
      if (name) {
        if (std::strstr(name, filter)) {
          result.push_back(emotionId);
        } else {
          others.push_back(emotionId);
        }
      }
    }

    SortPackIds(this, result, true);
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
  const int packId = this->basePackId;
  auto it = this->m_emotionsByPack.find(packId);
  return this->m_emotionsByPack.end() != it ? &it->second : nullptr;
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
  return this->GetEmotionName(this->basePackId, emotionId);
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
__declspec(noinline) CashEmotionTable* CCashEmotionMgr::GetPackEmotionTable(int packId) {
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
__declspec(noinline) int CCashEmotionMgr::GetPackPrice(int packId) {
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

// OFFSET: 0x0059A1C0
// FUNCTION: fn_02956
std::vector<int> CCashEmotionMgr::SortOwnedPacks(const char* filter) {
  return this->SortPacks(this->m_ownedPacks, filter);
}

// OFFSET: 0x0059A220
// FUNCTION: fn_02957
int CCashEmotionMgr::RegisterFileName(
  std::unordered_map<std::string, int>& ids, CashEmotionFileNames& names, std::function<int()> nextId, const char* name, bool add
) {
  std::string lowered(name);
  std::transform(lowered.begin(), lowered.end(), lowered.begin(), [](unsigned char c) { return static_cast<char>(tolower(c)); });

  auto found = ids.find(name);
  if (ids.end() != found) {
    return found->second;
  }

  if (add == true) {
    std::function<int()> generator = nextId;
    int id = generator();
    if (names.end() == names.find(id)) {
      auto inserted = ids.emplace(lowered, id);
      if (inserted.second == true) {
        names.emplace(id, inserted.first->first.c_str());
        return id;
      }
    }
  }

  return -1;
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

    if (this->basePackId == entry.second.first) {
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
      const char* title = this->GetPackTitleInline(packId);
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

    SortPackIds(this, matched, true);
    SortPackIds(this, others, true);
    for (const int& packId : others) {
      matched.push_back(packId);
    }

    return matched;
  } else {
    std::vector<int> result(packs);
    SortPackIds(this, result, true);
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
  return FindFileName(this->m_sprNames, sprId);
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
static int RegisterSpecialEmotion(std::unordered_map<CashEmotionSpecial, int, CashEmotionSpecialHash>& specials, CashEmotionSpecial& type, int emotionId) {
  specials.emplace(type, emotionId);
  return emotionId;
}

// OFFSET: 0x0059B320
// FUNCTION: fn_02967
int CCashEmotionMgr::LookupSpecialEmotion(CashEmotionSpecial type) {
  switch (type) {
  case CashEmotionSpecial::ChatProhibit: {
    CashEmotionSpecial specialType = type;
    int emotionId;
    {
      std::string key("ET_CHAT_PROHIBIT");
      emotionId = this->FindEmotionIdByKey(key);
    }
    return RegisterSpecialEmotion(this->m_specials, specialType, emotionId);
  }
  case CashEmotionSpecial::Yut: {
    CashEmotionSpecial specialType = type;
    int emotionId;
    {
      std::string key("ET_YUT1");
      emotionId = this->FindEmotionIdByKey(key);
    }
    return RegisterSpecialEmotion(this->m_specials, specialType, emotionId);
  }
  case CashEmotionSpecial::Dice: {
    CashEmotionSpecial specialType = type;
    int emotionId;
    {
      std::string key("ET_DICE1");
      auto it = this->m_emotionIds.find(key);
      emotionId = it != this->m_emotionIds.end() ? it->second : -1;
    }
    return RegisterSpecialEmotion(this->m_specials, specialType, emotionId);
  }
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
  this->m_specials.emplace(type, emotionId);
  return emotionId;
}

// INLINED
static void InsertShortcut(std::unordered_map<std::string, CashEmotionCommand*>& shortcuts, const std::string& name, CashEmotionCommand* shortcut) {
  if (shortcut) {
    shortcuts.try_emplace(name, shortcut);
  }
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

// INLINED
static __forceinline void AddSearchKey(std::unordered_map<std::string, std::pair<int, int>>& index, const char* key, int packId, int emotionId) {
  if (!key || std::strlen(key) == 0) {
    return;
  }

  index.try_emplace(key, packId, emotionId);
}

// OFFSET: 0x0059BC30
// FUNCTION: fn_02971
void CCashEmotionMgr::InsertEmotion(const int packId, const int emotionId, int actionIndex, int frameIndex, const char* actFile, const char* sprFile) {
  const char* packName = this->GetPackTitleInline(packId);
  if (!packName) {
    return;
  }

  const char* baseName = this->GetBaseEmotionName(emotionId);
  if (!baseName) {
    return;
  }

  std::string name = FormatOwnedString("%s_%s", baseName, packName);
  this->AddEmotion(packId, emotionId, name.c_str(), actionIndex, frameIndex, actFile, sprFile);

  AddSearchKey(this->m_searchIndex, name.c_str(), packId, emotionId);

  if (std::strlen(baseName) > 1) {
    this->AddShortcut(baseName + 1, packId, emotionId);
  }
}

// OFFSET: 0x0059C4F0
// FUNCTION: fn_02976
bool CCashEmotionMgr::PlaySearchedEmotion(const std::string& name) {
  if (this->m_action) {
    auto found = this->m_searchIndex.find(name);
    const std::pair<int, int>* emotion = found != this->m_searchIndex.end() ? &found->second : nullptr;
    if (emotion) {
      return this->m_action->Execute(emotion->first, emotion->second);
    }
  }

  return false;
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
void CCashEmotionMgr::AddPack(int packId, const char* name, int price, unsigned int startTime, unsigned int endTime, int period, int limited) {
  if (this->packs.try_emplace(packId, name, price, startTime, endTime, period, static_cast<char>(limited)).second == true) {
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

  return this->GetSpecialEmotionInline(CashEmotionSpecial::ChatProhibit) == emotionId;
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

// OFFSET: 0x0059C5A0
// FUNCTION: fn_02977
bool CCashEmotionMgr::RemoveExpiredPacks() {
  bool expired = false;
  auto* listWnd = g_windowMgr.cashEmotionListWnd;
  const __time32_t now = this->ToServerTime(_time32(nullptr));

  for (auto it = this->m_expiry.begin(); it != this->m_expiry.end();) {
    if (it->second.IsBefore(now + 1)) {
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
CashEmotionPackRefresh CCashEmotionMgr::RefreshUnownedPacks() {
  bool changed = false;
  const unsigned int now = this->ToServerTime(_time32(nullptr));

  std::unordered_map<int, int> owned;
  for (int packId : this->m_ownedPacks) {
    owned.emplace(packId, 1);
  }

  std::unordered_map<int, int> unowned;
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
    const bool available = (startTime == 0 && endTime == 0) || (endTime == 0 && startTime <= now) || (startTime == 0 && now < endTime) ||
                           (now >= startTime && now < endTime);
    if (available && !owned.contains(packId)) {
      packs.push_back(packId);
    }

    if (startTime == 0 && endTime == 0) {
      continue;
    }
    if (endTime == 0 && startTime <= now) {
      continue;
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
  TIME_ZONE_INFORMATION info;
  short localBias;
  if (GetTimeZoneInformation(&info) == TIME_ZONE_ID_INVALID) {
    localBias = 0;
  } else {
    localBias = static_cast<short>(-info.Bias);
  }
  const int offset = (serverBias - localBias) * 60;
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

// OFFSET: 0x0059CEC0
// FUNCTION: fn_02983
void CCashEmotionMgr::ShowErrorMessage(const char* key, int value) {
  const char* format = g_simpleStringMgr->GetString(key);
  if (!format) {
    return;
  }

  const std::string text = fmt::format(format, value);
  MessageBoxA(nullptr, text.c_str(), std::string("").c_str(), MB_OK);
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

// OFFSET: 0x0059D2C0
// FUNCTION: fn_02986
bool CCashEmotionMgr::UpdatePurchasedPackExpiry() {
  auto* listWnd = g_windowMgr.cashEmotionListWnd;
  if (listWnd) {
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

  return false;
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
  g_cashEmotionMgr->m_emotionIds.emplace(name, id);
  return 1;
}

// OFFSET: 0x0059FDC0
// FUNCTION: fn_03033
int CCashEmotionMgr::InsertEmotionGroup(lua_State* state) {
  const int packId = luaL_checkinteger(state, 1);
  const int emotionId = luaL_checkinteger(state, 2);

  CCashEmotionMgr* mgr = g_cashEmotionMgr;
  const char* title = mgr->GetPackTitleInline(packId);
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
    std::string name = raw ? static_cast<const std::string&>(std::string(luaL_checkstring(state, index))) : FromUtf8(luaL_checkstring(state, index), g_textCodePage);

    AddSearchKey(g_cashEmotionMgr->m_searchIndex, name.c_str(), packId, emotionId);

    if (name.find('/') == 0) {
      name.erase(0, 1);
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

  g_cashEmotionMgr->AddEmotionOrder(packId, emotionId);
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

  const int limited = luaL_checkinteger(state, 10);
  g_cashEmotionMgr->AddPack(packId, name, price, startTime, endTime, period, limited);
  return 1;
}
