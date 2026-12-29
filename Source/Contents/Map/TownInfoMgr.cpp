#include "Contents/Map/TownInfoMgr.h"
#include "Contents/Map/MapPropertyMgr.h"
#include "Script/NLuaState.h"

extern "C" {
#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
}

#include <windows.h>

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <new>
#include <utility>

// GLOBAL: gl_24817
CTownInfoMgr* g_townInfoMgr;

// OFFSET: 0x00AE1A60
// FUNCTION: fn_18003
TownInfo::TownInfo(int type, std::string name, int x, int y, std::string image)
    : type(type), name(name), x(x), y(y), image(image) {
}

// OFFSET: 0x00AE1B00
// FUNCTION: fn_18004
TownInfo::TownInfo() : type(-1), name(""), x(-1), y(-1), image("") {
}

// OFFSET: 0x00AE1F70
// FUNCTION: fn_18007
void CTownInfoMgr::AddTownInfo(std::string mapName, std::string name, int x, int y, int type) {
  // GLOBAL: gl_24866
  static std::string icons[10] = {
    "유저인터페이스\\Information\\Store.bmp",
    "유저인터페이스\\Information\\Weaponshop.bmp",
    "유저인터페이스\\Information\\ArmorShops.bmp",
    "유저인터페이스\\Information\\Smithy.bmp",
    "유저인터페이스\\Information\\Guide.bmp",
    "유저인터페이스\\Information\\Inn.bmp",
    "유저인터페이스\\Information\\kafra.bmp",
    "유저인터페이스\\Information\\style.bmp",
    "유저인터페이스\\Information\\warp.bmp",
    "유저인터페이스\\minimap\\Quest.bmp",
  };

  const auto it = this->m_towns.find(mapName);
  if (it == this->m_towns.end()) {
    TownInfo info(type, name, x, y, icons[type]);
    std::vector<TownInfo> list;
    list.push_back(info);
    this->m_towns.insert(std::pair<std::string, std::vector<TownInfo>>(mapName, list));
  } else {
    TownInfo info(type, name, x, y, icons[type]);
    it->second.push_back(info);
  }
}

// OFFSET: 0x00AE2740
// FUNCTION: fn_18008
bool CTownInfoMgr::Create() {
  if (g_townInfoMgr == nullptr) {
    g_townInfoMgr = new (std::nothrow) CTownInfoMgr();
    if (g_townInfoMgr != nullptr) {
      if (!g_townInfoMgr->m_isValid) {
        Destroy();
        return false;
      }
      return true;
    }
  }
  return false;
}

// OFFSET: 0x00AE2840
// FUNCTION: fn_18009
void CTownInfoMgr::Destroy() {
  if (g_townInfoMgr != nullptr) {
    delete g_townInfoMgr;
    g_townInfoMgr = nullptr;
  }
}

// OFFSET: 0x00AE2860
// FUNCTION: fn_18010
bool CTownInfoMgr::LoadScript() {
  NLuaState lua;
  if (!lua.IsValid()) {
    return false;
  }

  luaL_openlibs(lua.GetState());
  lua_register(lua.GetState(), "AddTownInfo", CTownInfoMgr::L_AddTownInfo);
  if (luaL_loadfile(lua.GetState(), "System\\Towninfo.lub") != 0) {
    MessageBoxA(nullptr, lua_tostring(lua.GetState(), -1), "CTownInfoMgr", MB_OK);
    return false;
  }
  if (lua_pcall(lua.GetState(), 0, 0, 0) != 0) {
    MessageBoxA(nullptr, lua_tostring(lua.GetState(), -1), "CTownInfoMgr", MB_OK);
    return false;
  }

  lua_getglobal(lua.GetState(), "main");
  if (lua_pcall(lua.GetState(), 0, 2, 0) != 0) {
    MessageBoxA(nullptr, lua_tostring(lua.GetState(), -1), "CTownInfoMgr", MB_OK);
    return false;
  }
  if (!lua_isstring(lua.GetState(), -1)) {
    MessageBoxA(nullptr, "second return value is not string...", "CTownInfoMgr", MB_OK);
    return false;
  }
  if (!lua_toboolean(lua.GetState(), -2)) {
    const std::string message = std::string("error found :") + lua_tostring(lua.GetState(), -1);
    MessageBoxA(nullptr, message.c_str(), "CTownInfoMgr", MB_OK);
    return false;
  }

  return true;
}

// OFFSET: 0x00AE2A90
// FUNCTION: fn_18011
std::string FormatTownInfoString(const char* format, ...) {
  char buffer[2049];
  std::memset(buffer, 0, sizeof(buffer));

  va_list arguments;
  va_start(arguments, format);
  _vsnprintf(buffer, 2048, format, arguments);
  return std::string(buffer);
}

// OFFSET: 0x00AE2F40
// FUNCTION: fn_18018
TownInfo CTownInfoMgr::GetTownInfo(std::string mapName, unsigned int index) {
  std::string key = mapName;
  const std::string::size_type dot = key.find_first_of(".");
  if (dot != std::string::npos) {
    key = key.substr(0, dot);
  }

  std::map<std::string, std::vector<TownInfo>>::iterator it = this->m_towns.find(key);
  if (it == this->m_towns.end()) {
    return TownInfo();
  }

  if (index >= it->second.size()) {
    return TownInfo();
  }

  return it->second[index];
}

// OFFSET: 0x00AE33A0
// FUNCTION: fn_18020
int CTownInfoMgr::L_AddTownInfo(lua_State* state) {
  if (!lua_isnumber(state, -1)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatTownInfoString("5th argment is must number").c_str());
    return 2;
  }

  if (!lua_isnumber(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatTownInfoString("4th argment is must number").c_str());
    return 2;
  }

  if (!lua_isnumber(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatTownInfoString("3th argment is must number").c_str());
    return 2;
  }

  if (!lua_isstring(state, -4)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatTownInfoString("2nd argment is must string").c_str());
    return 2;
  }

  if (!lua_isstring(state, -5)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, FormatTownInfoString("1st argment is must string").c_str());
    return 2;
  }

  std::string mapName = lua_tostring(state, -5);
  std::string name = lua_tostring(state, -4);
  const int x = static_cast<int>(lua_tonumber(state, -3));
  const int y = static_cast<int>(lua_tonumber(state, -2));
  const int type = static_cast<int>(lua_tonumber(state, -1));
  CTownInfoMgr* const manager = g_townInfoMgr;
  manager->AddTownInfo(mapName, name, x, y, type);
  lua_pushboolean(state, 1);
  lua_pushstring(state, FormatTownInfoString("good").c_str());
  return 2;
}

// OFFSET: 0x00CA7640
// FUNCTION: fn_20970
CMapProperty::CMapProperty() {
}

// OFFSET: 0x00CA7790
// FUNCTION: fn_20973
void CMapProperty::SetValue(int key, int value) {
  this->m_values[key] = value;
}

// OFFSET: 0x00CA7880
// FUNCTION: fn_20974
int CMapProperty::GetValue(int key) {
  std::map<int, int>::iterator found = this->m_values.find(key);
  if (found == this->m_values.end()) {
    return 0;
  }
  return found->second;
}

// OFFSET: 0x00CA76C0
// FUNCTION: fn_20971
CMapProperty::~CMapProperty() {
}

// OFFSET: 0x00611160
// FUNCTION: fn_04327
void CWhisperBlockMgr::Add(std::string name) {
  if (this->m_tracking) {
    ++this->m_changes;
  }

  this->m_names.insert(std::string(name.c_str()));
}

// OFFSET: 0x00611370
// FUNCTION: fn_04328
bool CWhisperBlockMgr::Contains(std::string name) const {
  return this->m_names.end() != this->m_names.find(std::string(name.c_str()));
}

// OFFSET: 0x006114D0
// FUNCTION: fn_04329
void CWhisperBlockMgr::Remove(std::string name) {
  if (this->m_tracking) {
    ++this->m_changes;
  }

  this->m_names.erase(std::string(name.c_str()));
}

// OFFSET: 0x00AD9980
// FUNCTION: fn_17889
bool CPathFinder::LoadAttr(std::string name) {
  C3dAttr* attr;
  const auto found = this->attrCache.find(name);
  if (found != this->attrCache.end()) {
    attr = found->second;
  } else {
    attr = new C3dAttr;
    if (attr == nullptr) {
      return false;
    }

    this->attrCache[name] = attr;
    name += ".gat";
    attr->Load(name.c_str());
  }
  this->attr = attr;
  return true;
}


// OFFSET: 0x007AFDB0
// FUNCTION: fn_49180
template <>
inline std::list<vector3d>::~list() noexcept {
  this->_Tidy();
}

// OFFSET: 0x007AFAC0
// FUNCTION: fn_46531
NamedBinkMovie::NamedBinkMovie() : decoder(nullptr), radius(150.0f) {
}

// OFFSET: 0x007AFE20
// FUNCTION: fn_46532
NamedBinkMovie::~NamedBinkMovie() {
  this->Close();
}

// INLINED
std::string NamedBinkMovie::Name() const {
  return this->name;
}

// OFFSET: 0x007B03C0
// FUNCTION: fn_51873
bool NamedBinkMovie::Open(std::string fileName, int loop) {
  if (fileName.empty()) {
    return false;
  }

  this->Close();
  this->decoder = new (std::nothrow) BinkMovie;
  if (!this->decoder) {
    return false;
  }

  const std::string path = "video\\" + fileName;
  if (this->decoder->Open(path.c_str(), loop, true) == true) {
    this->name = fileName;
    return true;
  }

  return false;
}

// OFFSET: 0x007AFB50
// FUNCTION: fn_09161
BinkMovies::BinkMovies() = default;

// OFFSET: 0x007AFED0
// FUNCTION: fn_09162
BinkMovies::~BinkMovies() {
  std::for_each(this->m_movies.begin(), this->m_movies.end(), [](NamedBinkMovie* movie) {
    delete movie;
  });
}

// OFFSET: 0x007B00F0
// FUNCTION: fn_09165
NamedBinkMovie* BinkMovies::Get(std::string name, int loop) {
  auto found = std::find_if(this->m_movies.begin(), this->m_movies.end(), [name](NamedBinkMovie* movie) {
    return name.compare(movie->Name()) == 0;
  });
  if (this->m_movies.end() != found) {
    return *found;
  }

  NamedBinkMovie* movie = new (std::nothrow) NamedBinkMovie;
  if (!movie) {
    return nullptr;
  }

  if (!movie->Open(name, loop)) {
    delete movie;
    return nullptr;
  }

  this->m_movies.push_back(movie);
  return movie;
}

// OFFSET: 0x007B0040
// FUNCTION: fn_09164
void NamedBinkMovie::AddPosition(MoviePosition position) {
  this->positions.push_back(position);
}

// OFFSET: 0x007B0670
// FUNCTION: fn_49061
void NamedBinkMovie::Update() {
  if (!this->decoder || this->name.empty()) {
    return;
  }

  if (this->decoder->Update() == true) {
    CTexture* texture = g_texMgr.Load(this->name.c_str(), 0, false, true, false);

    if (texture) {
      this->decoder->CopyTo(texture);
    }
  }

  this->UpdateVolume();
}

// OFFSET: 0x007B04F0
// FUNCTION: fn_09166
void BinkMovies::Update() {
  for (NamedBinkMovie* movie : this->m_movies) {
    if (movie) {
      movie->Update();
    }
  }
}

// OFFSET: 0x007B07C0
// FUNCTION: fn_52264
void NamedBinkMovie::UpdateVolume() {
  if (this->positions.empty()) {
    return;
  }

  CPlayer* player = g_modeMgr.GetGameMode()->scene->player;
  if (player) {
    const float* playerPosition = &player->placement.position.x;
    float nearest = 250.0f;

    for (std::list<MoviePosition>::const_iterator position = this->positions.begin(); position != this->positions.end(); ++position) {
      const float x = position->x - playerPosition[0];
      const float y = position->y - playerPosition[1];
      const float z = position->z - playerPosition[2];
      const float distance = SquareRoot((y * y + x * x) + z * z);
      nearest = std::min(nearest, distance);
    }

    if (this->radius > nearest) {
      BinkSetVolume(
        this->decoder->Handle(), 0, static_cast<int>((static_cast<float>(g_soundMgr->sampleVolume) / this->radius) * (this->radius - nearest)) * 256
      );
    } else {
      BinkSetVolume(this->decoder->Handle(), 0, 0);
    }
  }
}

// OFFSET: 0x007B08D0
// FUNCTION: fn_52265
void NamedBinkMovie::Close() {
  if (this->decoder) {
    delete this->decoder;
    this->decoder = nullptr;
  }
}

// OFFSET: 0x007B0900
// FUNCTION: fn_52154
void BinkMovies::DeleteMovies() {
  std::for_each(this->m_movies.begin(), this->m_movies.end(), [](NamedBinkMovie* movie) {
    delete movie;
  });
}

#include "Contents/Items/ItemInfo.h"

// OFFSET: 0x006D54C0
// FUNCTION: fn_06571
bool ITEM_INFO::operator<(const ITEM_INFO& other) const {
  return this->displayName < other.displayName;
}


#include "Client/Session/Session.h"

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
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/WindowId.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "UI/EntryQueue/UIEntryQueueWnd.h"
#include "UI/Window/UIEnums.h"
#include "Script/LuaScript.h"
#include "Script/MiniMapPosition.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Render/Primitives/AlphaRectangle.h"
#include "Render/Renderer.h"
#include "Render/Projection/ScreenGeometry.h"
#include "Render/Projection/ScreenRectangle.h"
#include "Render/Text/FontCache.h"
#include "Render/Text/TextContext.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "UI/Text/ColoredText.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowBorder.h"
#include "UI/Window/WindowManagerWindows.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Client/Replay/Replay.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Buttons/UIBitmapButton.h"
#include "UI/Buttons/UICheckBox.h"
#include "UI/Buttons/ButtonState.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Lists/UIComboBoxDefWnd.h"
#include "Resource/MSGSTRINGID.h"
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <new>
#include <vector>
#include "Contents/Effects/Skills/ClimaxEffect.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Effects/Particles/Particle.h"
#include "UI/Navigation/UINavigationV4Wnd.h"

enum FlyingShipRouteType : int {
  FLYING_SHIP_ROUTE_IZLUDE = 0,
  FLYING_SHIP_ROUTE_EINBROCH = 1,
};

// OFFSET: 0x0041DD10
// FUNCTION: fn_48941
// GLOBAL: gl_24799
CWorldViewMgr g_worldViewMgr;

// OFFSET: 0x00931080
// FUNCTION: fn_12697
void UIRoMapWnd::OnLBtnDown(int, int) {
}

void SetRoMapMarker(std::string name, const WorldViewArea& area, RoMapMarker& marker);

// OFFSET: 0x0091BE80
// FUNCTION: fn_12611
void SetRoMapMarker(std::string name, const WorldViewArea& area, RoMapMarker& marker) {
  const float width = static_cast<float>(area.right - area.left);
  const float height = static_cast<float>(area.bottom - area.top);
  const float centerX = width * 0.5f + static_cast<float>(area.left);
  const float centerY = height * 0.5f + static_cast<float>(area.top);

  marker.name = name;
  marker.area = area;
  marker.center.x = centerX;
  marker.center.y = centerY;
  marker.width = width;
  marker.height = height;
}

// OFFSET: 0x0091CF40
// FUNCTION: fn_12622
void UIRoMapWnd::ClearRecords() {
  this->m_records.clear();
  this->previewTexture = nullptr;
  this->hoverTooltip = 0;
  this->previewArea = nullptr;
  this->selectedRecord = 0;
  this->hoveredRecord = 0;
  this->unknown_00CC = 0;
}

// OFFSET: 0x0091E0F0
// FUNCTION: fn_12625
void UIRoMapWnd::ResetKafraBounds() {
  this->m_kafraBounds.top = 0;
  this->m_kafraBounds.bottom = 0;
  this->m_kafraBounds.left = 0;
  this->m_kafraBounds.right = 0;
}

// OFFSET: 0x0091EBA0
// FUNCTION: fn_12634
void UIRoMapWnd::UpdateNavigationButtons() {
    if (g_windowMgr.navigationWnd != nullptr && !g_navigationManager.expandedMap) {
    this->m_searchButton->Move(-100, -100);
    this->m_searchListButton->Move(-100, -100);
    this->m_searchEdit->Move(-100, -100);
  } else {
    this->m_searchButton->Move(335, 0);
    this->m_searchListButton->Move(375, 3);
    this->m_searchEdit->Move(131, 0);
    g_navigationManager.hideWindow = true;
  }

  this->Invalidate();
}

// OFFSET: 0x009335B0
// FUNCTION: fn_12725
void UIRoMapWnd::OnRBtnUp(int, int) {
  if (g_windowMgr.comboBoxWnd != 0) {
    g_windowMgr.CloseWindow(WID_COMBOBOXWND);
  }

  this->selectedMapIndex = 0;
}

// OFFSET: 0x00916DD0
// FUNCTION: fn_45684
bool UIRoMapWnd::PopulateFieldNames(int x, int y) {
  this->fieldNames.clear();

  unsigned int mapIndex = 0;
  if (CWorldViewMap* map = g_worldViewMgr.CurrentWorld()->MapAt(mapIndex, x, y)) {
    this->selectedMapIndex = mapIndex;
    const auto end = map->fields.end();
    for (auto field = map->fields.begin(); field != end; ++field) {
      this->fieldNames.push_back((*field)->fieldName);
    }
  }

  return !this->fieldNames.empty();
}

// OFFSET: 0x00917070
// FUNCTION: fn_51100
int UIRoMapWnd::CenteredTextX(std::string text, int fontHeight, int bold, int left, int right) {
  return std::abs(static_cast<int>(static_cast<float>(this->TextWidth(text.c_str(), 0, 0, fontHeight, bold, 0) - left - right) * 0.5f));
}

// OFFSET: 0x00919B50
// FUNCTION: fn_12598
void UIRoMapWnd::DrawHoverTooltip() {
  if (this->hoverTooltip != nullptr) {
    delete this->hoverTooltip;
    this->hoverTooltip = nullptr;
  }

  if (this->hoveredRecord == nullptr || this->previewArea == nullptr) {
    return;
  }

  bool leftSide = false;
  int maxWidth = 0;
  const int lineHeight = this->TextHeight(" ", 0, 0, 12, 1, 0) + 3;
  const WorldViewArea rect = this->hoveredRecord->area;
  const WorldViewArea* anchor = this->previewArea;
  int x = anchor->right;
  if (x < rect.right) {
    leftSide = true;
    x = anchor->left - 10;
  } else {
    x += 10;
  }

  int y = anchor->top;
  int count = 0;
  for (std::list<std::string>::const_iterator it = this->hoveredRecord->relatedNames.begin(); it != this->hoveredRecord->relatedNames.end(); ++it) {
    const int width = this->TextWidth(it->c_str(), 0, 0, 12, 1, 0);
    if (maxWidth < width) {
      maxWidth = width;
    }
    ++count;
  }

  maxWidth += 10;
  const int height = lineHeight * count + 7;
  if (leftSide) {
    x -= maxWidth;
  }
  if (x + maxWidth > g_renderer->viewport.width) {
    x = rect.left - maxWidth - 10;
  } else if (!leftSide) {
    y += 17;
  }

  if (height + y > g_renderer->viewport.height) {
    y = g_renderer->viewport.height - height + 10;
  }

  int row = 0;
  for (std::list<std::string>::const_iterator it = this->hoveredRecord->relatedNames.begin(); it != this->hoveredRecord->relatedNames.end(); ++it) {
    const std::uint32_t color = std::strcmp(it->c_str(), g_session.DecodePlayerName()) != 0 ? 0xFFFFFF : 0x8080F0;
    this->DrawOutlinedText(x + 5, y + 5 + row * lineHeight, it->c_str(), 0, color, 0, 0, 12, 1, 0);
    ++row;
  }

  this->hoverTooltip = new RoMapTooltipBox(x, y, maxWidth, height);
  this->DrawRoundedOutline(x, y, maxWidth, height, 0xFFFFFF);
}

// OFFSET: 0x00919E00
// FUNCTION: fn_12599
void UIRoMapWnd::DrawMapNames() {
  const int fontHeight = g_worldViewMgr.dungeonFontSize[g_worldViewMgr.screenScale];
  const std::uint32_t color = g_worldViewMgr.dungeonFontColor;
  const std::uint32_t outline = g_worldViewMgr.dungeonFontOutline;
  std::string name;
  std::vector<CWorldViewMap*>::iterator it = g_worldViewMgr.CurrentWorld()->maps.begin();
  const std::vector<CWorldViewMap*>::iterator end = g_worldViewMgr.CurrentWorld()->maps.end();
  for (; it != end; ++it) {
    const CWorldViewMap* map = *it;
    if (map->id >= 100) {
      continue;
    }

    const int* area = map->fields.empty() ? &map->left : &map->fields.front()->left;
    name = map->name;
    if (name.empty()) {
      continue;
    }

    const int x = this->CenteredTextX(name, fontHeight, 0, area[0], area[2]);
    const int y = area[1] + 2;
    this->DrawTextAt(x + 1, y + 1, name.c_str(), 0, 0, fontHeight, outline, 0, 0);
    this->DrawTextAt(x, y, name.c_str(), 0, 0, fontHeight, color, 0, 0);
  }
}

// OFFSET: 0x0091A0B0
// FUNCTION: fn_12600
void UIRoMapWnd::DrawFieldLabels() {
  if (!this->m_showLabels) {
    return;
  }

  const int townHeight = g_worldViewMgr.dungeonFontSize[g_worldViewMgr.screenScale];
  const int fieldHeight = g_worldViewMgr.mobFont[g_worldViewMgr.screenScale];
  const int levelHeight = g_worldViewMgr.mobLevelFont[g_worldViewMgr.screenScale];
  const std::uint32_t townColor = g_worldViewMgr.dungeonFontColor;
  const std::uint32_t townOutline = g_worldViewMgr.dungeonFontOutline;
  const std::uint32_t fieldColor = g_worldViewMgr.mobColor;
  const std::uint32_t fieldShadow = g_worldViewMgr.mobOutline;
  const std::uint32_t levelColor = g_worldViewMgr.mobLevelColor;
  const std::uint32_t levelOutline = g_worldViewMgr.mobLevelOutline;
  const std::uint32_t borderColor = g_worldViewMgr.boxLineColor;
  std::string name;
  bool atBottom = false;
  std::vector<CWorldViewMap*>::iterator it = g_worldViewMgr.CurrentWorld()->maps.begin();
  const std::vector<CWorldViewMap*>::iterator end = g_worldViewMgr.CurrentWorld()->maps.end();
  for (; it != end; ++it) {
    const CWorldViewMap* map = *it;
    if (map->id < 100) {
      const int* area = map->fields.empty() ? &map->left : &map->fields.front()->left;
      if (!this->m_showLabels) {
        continue;
      }

      name = map->displayName;
      if (name.empty()) {
        continue;
      }

      const int x = this->CenteredTextX(name, townHeight, 0, area[0], area[2]);
      const int y = townHeight + 2 + area[1];
      this->DrawTextAt(x + 1, y + 1, name.c_str(), 0, 0, townHeight, townOutline, 0, 0);
      this->DrawTextAt(x, y, name.c_str(), 0, 0, townHeight, townColor, 0, 0);
      continue;
    }

    std::vector<CWorldViewField*>::const_iterator fieldIt = map->fields.begin();
    const std::vector<CWorldViewField*>::const_iterator fieldEnd = map->fields.end();
    for (; fieldIt != fieldEnd; ++fieldIt) {
      name = (*fieldIt)->fieldName;
      if (name.empty()) {
        continue;
      }

      const CWorldViewField* field = *fieldIt;
      const int width = field->right - field->left;
      const int height = field->bottom - field->top;
      this->DrawRoundedOutline(field->left, field->top, width, height, borderColor);
      int y;
      int levelY;
      if (atBottom) {
        y = field->top + 3;
        levelY = y + (fieldHeight + 3);
        atBottom = false;
      } else {
        y = field->bottom - fieldHeight - 3;
        atBottom = true;
        levelY = y - levelHeight - 3;
      }

      const int x = this->CenteredTextX(name, fieldHeight, 0, field->left, field->right);
      this->DrawTextAt(x + 1, y + 1, name.c_str(), 0, 0, fieldHeight, fieldShadow, 0, 0);
      this->DrawTextAt(x - 1, y - 1, name.c_str(), 0, 0, fieldHeight, fieldShadow, 0, 0);
      this->DrawTextAt(x, y, name.c_str(), 0, 0, fieldHeight, fieldColor, 0, 0);
      name = (*fieldIt)->description;
      if (name.empty()) {
        continue;
      }

      const int levelX = this->CenteredTextX(name, levelHeight, 1, field->left, field->right);
      this->DrawOutlinedText(levelX, levelY, name.c_str(), 0, levelColor, levelOutline, 0, levelHeight, 1, 0);
    }
  }
}

// OFFSET: 0x0091A7D0
// FUNCTION: fn_12601
void UIRoMapWnd::DrawRecordBorders() {
  const std::string mapName = reinterpret_cast<const char*>(g_modeMgr.GetGameMode()->SendMsg(MM_QUERYRSWNAME, 0, 0, 0, 0));
  for (std::list<WorldViewRecord>::const_iterator it = this->m_records.begin(); it != this->m_records.end(); ++it) {
    if (g_worldViewMgr.currentWorld != it->worldIndex) {
      continue;
    }

    const int width = it->area.right - it->area.left;
    const int height = it->area.bottom - it->area.top;
    if (mapName == it->name) {
      this->DrawRoundedOutline(it->area.left, it->area.top, width, height, 0x23AEE8);
    } else {
      this->DrawRoundedOutline(it->area.left, it->area.top, width, height, 0x7EE2F7);
    }
  }
}

// OFFSET: 0x0091A960
// FUNCTION: fn_12602
void UIRoMapWnd::DrawDungeonLinks() {
  CTexture* const positionTexture = g_texMgr.Load("유저인터페이스\\worldview_interface\\wv_dunPos.bmp", 0, true, true, false);
  CTexture* const selectTexture = g_texMgr.Load("유저인터페이스\\worldview_interface\\wv_dunSelect.bmp", 0, true, true, false);
  const std::uint32_t rectColor = g_worldViewMgr.dungeonOverlayColor;
  const std::uint32_t lineColor = g_worldViewMgr.dungeonColor;
  const std::uint32_t selectColor = g_worldViewMgr.dungeonSelectColor;
  std::vector<CWorldViewMap*>::iterator it = g_worldViewMgr.CurrentWorld()->maps.begin();
  const std::vector<CWorldViewMap*>::iterator end = g_worldViewMgr.CurrentWorld()->maps.end();
  for (; it != end; ++it) {
    const CWorldViewMap* map = *it;
    if (map->id >= 100) {
      continue;
    }

    bool isSelected;
    int x;
    int y;
    int width;
    int height;
    if (!map->fields.empty()) {
      const CWorldViewField* field = map->fields.front();
      const WorldViewRecord* selected = this->selectedRecord;
      const int fieldLeft = field->left;
      if (selected != nullptr) {
        isSelected = fieldLeft == selected->area.left && field->right == selected->area.right &&
                     field->top == selected->area.top && field->bottom == selected->area.bottom;
      } else {
        isSelected = false;
      }

      width = field->right - field->left;
      height = field->bottom - field->top;
      const int mapWidth = map->right - map->left;
      const int mapHeight = map->bottom - map->top;
      const float startX = static_cast<float>(width) * 0.5f + static_cast<float>(fieldLeft);
      const float startY = static_cast<float>(height) * 0.5f + static_cast<float>(field->top);
      const float endX = static_cast<float>(mapWidth) * 0.5f + static_cast<float>(map->left);
      const float endY = static_cast<float>(mapHeight) * 0.5f + static_cast<float>(map->top) + 1.0f;

      if (isSelected) {
        CTexture* const lineTexture = g_texMgr.Default();
        const alignas(8) ScreenPoint end{endX, endY};
        const alignas(8) ScreenPoint start{startX, startY};
        DrawScreenLine(start, end, 1, lineTexture, (selectColor & 0xFFFFFF) - 0x1000000);
        DrawTexturedRectangle(map->left, map->top, mapWidth, mapHeight, 0xFFFFFFFF, positionTexture);
      } else {
        CTexture* const lineTexture = g_texMgr.Default();
        const alignas(8) ScreenPoint end{endX, endY};
        const alignas(8) ScreenPoint start{startX, startY};
        DrawScreenLine(start, end, 1, lineTexture, lineColor);
        DrawTexturedRectangle(map->left, map->top, mapWidth, mapHeight, rectColor, positionTexture);
      }

      y = field->top;
      x = field->left;
    } else {
      const WorldViewRecord* selected = this->selectedRecord;
      x = map->left;
      if (selected != nullptr) {
        isSelected = x == selected->area.left && map->right == selected->area.right &&
                     map->top == selected->area.top && map->bottom == selected->area.bottom;
      } else {
        isSelected = false;
      }

      width = map->right - map->left;
      height = map->bottom - map->top;
      y = map->top;
    }

    if (isSelected) {
      DrawTexturedRectangle(x, y, width, height, 0xFFFFFFFF, selectTexture);
    } else {
      DrawTexturedRectangle(x, y, width, height, rectColor, selectTexture);
    }
  }
}

// OFFSET: 0x0091AC50
// FUNCTION: fn_12603
void UIRoMapWnd::DrawMarks() {
  const int count = g_worldViewMgr.MarkCount();
  if (count <= 0) {
    return;
  }

  for (int index = 0; index < count; ++index) {
    const int* area = g_worldViewMgr.MarkAreaAt(index, true);
    if (area == nullptr) {
      continue;
    }

    const int x = area[0] + 1;
    const int y = area[1] + 1;
    const int width = area[2] - area[0] - 2;
    const int height = area[3] - area[1] - 2;
    DrawAlphaRectangle(x, y, width, height, g_worldViewMgr.runColor);
    if (index != 0) {
      const int* previous = g_worldViewMgr.MarkAreaAt(index - 1, true);
      if (previous != nullptr) {
        const ScreenPoint start(
          static_cast<float>(previous[2] - previous[0]) * 0.5f + static_cast<float>(previous[0]),
          static_cast<float>(previous[3] - previous[1]) * 0.5f + static_cast<float>(previous[1])
        );
        const ScreenPoint end(
          static_cast<float>(area[2] - area[0]) * 0.5f + static_cast<float>(area[0]),
          static_cast<float>(area[3] - area[1]) * 0.5f + static_cast<float>(area[1])
        );
        DrawScreenLine(start, end, 5, g_texMgr.Load("유저인터페이스\\worldview_interface\\wv_Airf2.bmp", 0, false, true, false), 0x99FFFFFF);
      }
    }

    const int lastIndex = count - 1;
    if (lastIndex == index) {
      const WorldViewRecord* mark = g_worldViewMgr.MarkAt(lastIndex, true);
      if (mark != nullptr) {
        std::string destination = g_navigationManager.GetDestinationInfo()->GetName();
        destination += ".rsw";
        if (destination == mark->name) {
          CTexture* texture = g_texMgr.Load("유저인터페이스\\worldview_interface\\wv_End.bmp", 0, false, true, false);
          if (texture != nullptr) {
            const std::uint32_t textureHeight = texture->Height();
            const std::uint32_t textureWidth = texture->Width();
            const int drawY = static_cast<int>(
              static_cast<float>(height) * 0.5f + static_cast<float>(y) - static_cast<float>(texture->Height())
            );
            const int drawX = static_cast<int>(
              static_cast<float>(width) * 0.5f + static_cast<float>(x) - static_cast<float>(texture->Width())
            );
            DrawTexturedRectangle(drawX, drawY, textureWidth, textureHeight, 0xCCFFFFFF, texture);
          }
        }
      }
    }
  }
}

// OFFSET: 0x0091B170
// FUNCTION: fn_12604
void UIRoMapWnd::DrawRecordFaces(int) {
  const std::string mapName = reinterpret_cast<const char*>(g_modeMgr.GetGameMode()->SendMsg(MM_QUERYRSWNAME, 0, 0, 0, 0));
  const int faceSize = g_worldViewMgr.screenScale * 2 + 8;
  const int diameter = faceSize * 2;
  std::string image = "유저인터페이스\\worldview_interface\\wv_face1.bmp";
  for (std::list<WorldViewRecord>::const_iterator it = this->m_records.begin(); it != this->m_records.end(); ++it) {
    if (g_worldViewMgr.currentWorld != it->worldIndex) {
      continue;
    }

    const int width = it->area.right - it->area.left;
    const int height = it->area.bottom - it->area.top;
    const int x = static_cast<int>(static_cast<float>(it->area.left - faceSize) + static_cast<float>(width) * 0.5f);
    const int y = static_cast<int>(static_cast<float>(it->area.top - faceSize) + static_cast<float>(height) * 0.5f);
    if (mapName == it->name) {
      image = "유저인터페이스\\worldview_interface\\wv_face1.bmp";
    } else {
      image = "유저인터페이스\\worldview_interface\\wv_face.bmp";
    }

    CTexture* texture = g_texMgr.Load(image.c_str(), 0, false, true, false);
    DrawTexturedRectangle(x, y, diameter, diameter, 0xEEFFFFFF, texture);
  }
}

// OFFSET: 0x00916EF0
// FUNCTION: fn_51858
bool UIRoMapWnd::IsSelectedArea(const WorldViewArea& area) const {
  const WorldViewRecord* selected = this->selectedRecord;
  if (selected != nullptr && area.left == selected->area.left && area.right == selected->area.right && area.top == selected->area.top &&
      area.bottom == selected->area.bottom) {
    return true;
  }

  return false;
}

// OFFSET: 0x0091C600
// FUNCTION: fn_51859
int UIRoMapWnd::MapPositionListAt(int x, int y) const {
  const WorldViewRecord* selected = this->selectedRecord;
  if (selected != nullptr && selected->area.left < x && selected->area.right > x && selected->area.top < y && selected->area.bottom > y) {
    return -1;
  }

  for (std::map<int, MapPosEntry>::iterator it = g_session.m_mapPosBounds.begin(); it != g_session.m_mapPosBounds.end(); ++it) {
    const MapPosRect& rect = it->second.rect;
    if (rect.left < x && rect.right > x && rect.top < y && rect.bottom > y) {
      return it->first;
    }
  }

  return -1;
}

// OFFSET: 0x0091C6B0
// FUNCTION: fn_51860
float UIRoMapWnd::ElapsedSeconds() {
  if (this->m_resetTime == 1) {
    this->m_lastTime = timeGetTime();
    this->m_resetTime = 0;
  }

  const std::uint32_t now = timeGetTime();
  const std::uint32_t delta = now - this->m_lastTime;
  this->m_lastTime = now;
  return static_cast<float>(delta) / 1000.0f;
}

// OFFSET: 0x0091E730
// FUNCTION: fn_51861
bool UIRoMapWnd::IsKafraServiceMap(std::string mapName) {
  return g_kafraServiceMapList.find(mapName) != g_kafraServiceMapList.end();
}

// OFFSET: 0x0093EF00
// FUNCTION: fn_51935
void UIRoMapWnd::DrawMapPositions() {
  const int listCount = static_cast<int>(g_session.m_mapPosBounds.size());
  for (int list = 0; list < listCount; ++list) {
    int index = 0;
    for (std::map<std::string, MapPosEntry>::iterator it = g_session.m_mapPosLists[list].begin(); it != g_session.m_mapPosLists[list].end(); ++it, ++index) {
      const MapPosEntry entry = it->second;
      const int width = entry.rect.right - entry.rect.left;
      const int height = entry.rect.bottom - entry.rect.top;
      this->DrawRoundedOutline(entry.rect.left, entry.rect.top, width, height, 0x8F8FBC);
      std::string name = it->first;
      if (name.size() > 4) {
        name.resize(name.size() - 4);
      }

      const int textOffset = this->TextWidth(name.c_str(), 0, 0, 10, 0, 0) - entry.rect.left - entry.rect.right;
      int x = textOffset / 2;
      if (x < 0) {
        x = -(textOffset / 2);
      }

      int y = entry.rect.top + 2;
      if (index % 2 != 0) {
        y = entry.rect.bottom - 12;
      }

      this->DrawTextAt(x, y, name.c_str(), 0, 0, 10, 0xFFFFFF, 0, 0);
    }
  }
}

// OFFSET: 0x00940D00
// FUNCTION: fn_51863
void UIRoMapWnd::HoverRecordAt(int x, int y) {
  const int currentWorld = g_worldViewMgr.currentWorld;
  this->hoveredRecord = nullptr;
  for (auto it = this->m_records.begin(); it != this->m_records.end(); ++it) {
    if (currentWorld == it->worldIndex && it->area.left < x && it->area.right > x && it->area.top < y && it->area.bottom > y) {
      this->hoveredRecord = &*it;
      break;
    }
  }

  this->Invalidate();
}

// OFFSET: 0x00933D00
// FUNCTION: fn_51865
void CFlyingShipRouteInfo::Reset() {
  if (this->m_moving) {
    this->routeReset = 1;
    this->segmentIndex = 0;
    this->travelledDistance = 0.0f;
    this->m_moving = 0;
    this->m_routeBuilt = 0;
  }
}

// OFFSET: 0x0091E670
// FUNCTION: fn_45669
bool UIRoMapWnd::AddRelatedName(std::string map, std::string name) {
  for (auto it = this->m_records.begin(); it != this->m_records.end(); ++it) {
    if (it->name == map) {
      it->relatedNames.push_back(name);
      return true;
    }
  }

  return false;
}

// OFFSET: 0x0091BF80
// FUNCTION: fn_12612
void UIRoMapWnd::RefreshPartyRecords() {
  const int count = g_session.PartyCount();
  if (count > 0) {
    for (int index = 0; index < count; ++index) {
      MessengerMember member = g_session.PartyAt(index);
      if (member.valid != 0 && member.offline == 0 && !this->AddRelatedName(member.map, member.name)) {
        WorldViewRecord record;
        record.name = member.map;
        record.relatedNames.push_back(member.name);
        if (this->LocateRecord(record)) {
          this->m_records.push_back(record);
        }
      }
    }
  } else {
    std::string map = reinterpret_cast<const char*>(g_modeMgr.GetGameMode()->SendMsg(MM_QUERYRSWNAME, 0, 0, 0, 0));
    WorldViewRecord record;
    record.name = map;
    record.relatedNames.push_back(g_session.DecodePlayerName());
    if (this->LocateRecord(record)) {
      this->m_records.push_back(record);
    }
  }
}

// OFFSET: 0x0091C400
// FUNCTION: fn_12613
bool UIRoMapWnd::LocateRecord(WorldViewRecord& record) {
  std::string name = record.name;
  for (unsigned int index = 0; index < g_worldViewMgr.worlds.size(); ++index) {
    if (CWorldViewField* field = g_worldViewMgr.worlds[index]->FindField(name.c_str())) {
      record.worldIndex = index;
      record.area = field->area;
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00940B80
// FUNCTION: fn_51380
void UIRoMapWnd::SelectRecordAt(int x, int y) {
  if (this->selectedRecord) {
    delete this->selectedRecord;
    this->selectedRecord = nullptr;
  }

  unsigned int mapIndex = 0;
  CWorldViewWorld* world = g_worldViewMgr.CurrentWorld();
  if (!world) {
    return;
  }

  CWorldViewField* field = world->FieldAt(mapIndex, x, y);
  if (!field) {
    return;
  }

  const int mapId = world->maps[mapIndex]->id;
  this->selectedRecord = new WorldViewRecord();
  this->selectedRecord->worldIndex = g_worldViewMgr.currentWorld;
  this->selectedRecord->mapIndex = mapId;
  this->selectedRecord->name = field->name;
  this->selectedRecord->area = field->area;

  this->selectedRecord->screenArea = world->maps[mapIndex]->area;
  this->Invalidate();
}

// OFFSET: 0x00932920
// FUNCTION: fn_12713
void UIRoMapWnd::OnMouseMove(int x, int y) {
  if (this == g_windowMgr.Capture()) {
    return;
  }

  if (this->m_mouseX == x && this->m_mouseY == y) {
    return;
  }

  this->m_mouseX = x;
  this->m_mouseY = y;
  const int currentWorld = g_worldViewMgr.currentWorld;
  this->hoveredRecord = nullptr;
  for (auto it = this->m_records.begin(); it != this->m_records.end(); ++it) {
    if (currentWorld == it->worldIndex && it->area.left < x && it->area.right > x && it->area.top < y && it->area.bottom > y) {
      this->hoveredRecord = &*it;
      break;
    }
  }

  this->Invalidate();

  this->SelectRecordAt(x, y);
}

// OFFSET: 0x0091DBB0
// FUNCTION: fn_12624
void CKafraMoveMapServiceInfo::Build(std::string mapName) {
  std::vector<std::string> names = g_kafraServiceMapList[mapName];
  this->markers.clear();
  for (std::vector<std::string>::iterator it = names.begin(); it != names.end(); ++it) {
    CWorldViewField* field = g_worldViewMgr.worlds[0]->FindField(it->c_str());
    if (field) {
      std::string name = field->name;
      WorldViewArea area = field->area;
      RoMapMarker marker;
      SetRoMapMarker(name, area, marker);
      this->markers.push_back(marker);
    }
  }
}

// OFFSET: 0x0091E080
// FUNCTION: fn_45668
void CKafraMoveMapServiceInfo::SetCurrentMarker(const WorldViewRecord& record) {
  SetRoMapMarker(record.name, record.area, this->current);
}

// OFFSET: 0x00932C80
// FUNCTION: fn_12716
void CKafraMoveMapServiceInfo::Update(UIRoMapWnd* wnd, float elapsed) {
  WorldViewRecord* record = wnd->selectedRecord;
  if (record && g_kafraServiceMapList.find(record->name) != g_kafraServiceMapList.end()) {
    if (this->mapName != record->name) {
      this->mapName = record->name;
      this->Build(record->name);
      this->SetCurrentMarker(*record);
      this->blend = 0.0f;
    }

    this->blend += elapsed;
    if (this->blend > 1.0f) {
      this->blend = 1.0f;
    }
    return;
  }

  this->mapName = "";
  this->markers.clear();
}

// OFFSET: 0x0092B380
// FUNCTION: fn_49038
void CKafraMoveMapServiceInfo::Draw(UIRoMapWnd* wnd) {
  if (!wnd) {
    return;
  }

  wnd->m_kafraBounds.top = 0;
  wnd->m_kafraBounds.bottom = 0;
  wnd->m_kafraBounds.left = 0;
  wnd->m_kafraBounds.right = 0;
  if (this->markers.empty()) {
    return;
  }

  std::map<std::string, RoMapMarker> targets;
  const int count = static_cast<int>(this->markers.size());
  for (int i = 0; i < count; ++i) {
    RoMapMarker from = this->current;
    RoMapMarker to = this->markers[i];
    targets.insert({to.name, to});
    if (to.name == "izlude.rsw") {
      from.center.x = static_cast<float>(from.area.right);
      to.center.x = to.width * 0.8f + static_cast<float>(to.area.left);
      to.center.y = static_cast<float>(to.area.top);
    }

    const ScreenPoint fromMin(static_cast<float>(from.area.left), static_cast<float>(from.area.top));
    const ScreenPoint fromMax(static_cast<float>(from.area.right), static_cast<float>(from.area.bottom));
    const ScreenPoint toMin(static_cast<float>(to.area.left), static_cast<float>(to.area.top));
    const ScreenPoint toMax(static_cast<float>(to.area.right), static_cast<float>(to.area.bottom));
    wnd->DrawArrow(
      from.center, to.center, fromMin, fromMax, toMin, toMax, 10,
      g_texMgr.Load("mapArrow_body.bmp", 1, true, true, false), 20, g_texMgr.Load("mapArrow_head.bmp", 0, true, true, false), this->blend,
      0xAAFFFFFF
    );
  }

  wnd->DrawKafraIcon(
    ScreenPoint{static_cast<float>(this->current.area.right), static_cast<float>(this->current.area.top)}
  );
  for (std::map<std::string, RoMapMarker>::iterator it = targets.begin(); it != targets.end(); ++it) {
    wnd->DrawMapMarker(it->second, 1);
  }
}

// OFFSET: 0x00940510
// FUNCTION: fn_12778
void UIRoMapWnd::DrawKafraMarkers(float elapsed) {
  if (!this) {
    return;
  }

  this->m_kafraMarkers.Update(this, elapsed);
  this->m_kafraBounds.top = 0;
  this->m_kafraBounds.bottom = 0;
  this->m_kafraBounds.left = 0;
  this->m_kafraBounds.right = 0;
  if (this->m_kafraMarkers.markers.empty()) {
    return;
  }

  std::map<std::string, RoMapMarker> targets;
  const int count = static_cast<int>(this->m_kafraMarkers.markers.size());
  for (int i = 0; i < count; ++i) {
    RoMapMarker from = this->m_kafraMarkers.current;
    RoMapMarker to = this->m_kafraMarkers.markers[i];
    targets.insert({to.name, to});
    if (to.name == "izlude.rsw") {
      from.center.x = static_cast<float>(from.area.right);
      to.center.x = to.width * 0.8f + static_cast<float>(to.area.left);
      to.center.y = static_cast<float>(to.area.top);
    }

    const ScreenPoint fromMin(static_cast<float>(from.area.left), static_cast<float>(from.area.top));
    const ScreenPoint fromMax(static_cast<float>(from.area.right), static_cast<float>(from.area.bottom));
    const ScreenPoint toMin(static_cast<float>(to.area.left), static_cast<float>(to.area.top));
    const ScreenPoint toMax(static_cast<float>(to.area.right), static_cast<float>(to.area.bottom));
    this->DrawArrow(
      from.center, to.center, fromMin, fromMax, toMin, toMax, 10,
      g_texMgr.Load("mapArrow_body.bmp", 1, true, true, false), 20, g_texMgr.Load("mapArrow_head.bmp", 0, true, true, false), this->m_kafraMarkers.blend,
      0xAAFFFFFF
    );
  }

  this->DrawKafraIcon(
    ScreenPoint{static_cast<float>(this->m_kafraMarkers.current.area.right), static_cast<float>(this->m_kafraMarkers.current.area.top)}
  );
  for (std::map<std::string, RoMapMarker>::iterator it = targets.begin(); it != targets.end(); ++it) {
    this->DrawMapMarker(it->second, 1);
  }
}

// OFFSET: 0x009409E0
// FUNCTION: fn_12779
void UIRoMapWnd::DrawMapMarker(const RoMapMarker& marker, unsigned char skipSelected) {
  if (skipSelected == 1) {
    const WorldViewRecord* selected = this->selectedRecord;
    if (marker.area.left == selected->area.left && marker.area.right == selected->area.right && marker.area.top == selected->area.top &&
        marker.area.bottom == selected->area.bottom) {
      return;
    }
  }

  this->DrawRoundedOutline(marker.area.left, marker.area.top, static_cast<int>(marker.width), static_cast<int>(marker.height), 0xFFFFFF);
  DrawAlphaRectangle(marker.area.left, marker.area.top, static_cast<int>(marker.width), static_cast<int>(marker.height), 0x66000000);
  std::string name = g_session.GetMapDisplayName(marker.name.c_str());
  this->DrawOutlinedText(marker.area.left + 2, marker.area.top + 5, name.c_str(), 0, 0xD2FF, 0, 0, 12, 1, 0);
}

// OFFSET: 0x009106B0
// FUNCTION: fn_45720
inline CKafraMoveMapServiceInfo::CKafraMoveMapServiceInfo() : blend(0.0f) {
  g_session.m_hotkeyScript->Call("ReadKafraMoveMapServiceInfo", "");
  g_session.m_hotkeyScript->Call("ReadKafraMiniMapPosInfo", "");
}

// OFFSET: 0x009119B0
// FUNCTION: fn_12522
UIRoMapWnd::UIRoMapWnd() : UIFrameWnd(0), previewTexture(nullptr) {
  this->ClearRecords();
  this->m_showLabels = 0;
  this->m_lastTime = 0;
  this->m_resetTime = 1;
  auto& einbrochRoute = this->m_einbrochRoute;
  einbrochRoute.lineTextureName = "유저인터페이스\\worldview_interface\\wv_Airf3.bmp";
  einbrochRoute.lineColor = 0xAAFFFFFF;
  einbrochRoute.routeType = FLYING_SHIP_ROUTE_EINBROCH;
  auto& izludeRoute = this->m_izludeRoute;
  izludeRoute.lineTextureName = "유저인터페이스\\worldview_interface\\wv_Airf3.bmp";
  izludeRoute.lineColor = 0xAAFFFFFF;
  izludeRoute.routeType = FLYING_SHIP_ROUTE_IZLUDE;
  this->m_comboHeight = 18;
  this->m_mouseX = 0;
  this->m_mouseY = 0;
  this->m_kafraBounds.top = 0;
  this->m_kafraBounds.bottom = 0;
  this->m_kafraBounds.left = 0;
  this->m_kafraBounds.right = 0;
}

// OFFSET: 0x009144B0
// FUNCTION: fn_12541
UIRoMapWnd::~UIRoMapWnd() {
  delete this->previewArea;
  delete this->selectedRecord;
  this->previewTexture = nullptr;
}

// OFFSET: 0x0091E4D0
// FUNCTION: fn_12627
bool CFlyingShipRouteInfo::IsRouteMap(std::string mapName) {
  switch (this->routeType) {
  case FLYING_SHIP_ROUTE_IZLUDE:
    if (mapName == "izlude.rsw" || mapName == "ra_fild12.rsw" || mapName == "yuno.rsw") {
      return true;
    }
    break;
  case FLYING_SHIP_ROUTE_EINBROCH:
    if (mapName == "einbroch.rsw" || mapName == "lighthalzen.rsw" || mapName == "hugel.rsw" || mapName == "yuno.rsw") {
      return true;
    }
    break;
  }

  return false;
}

// OFFSET: 0x0091E120
// FUNCTION: fn_12626
void CFlyingShipRouteInfo::BuildRoute(const std::vector<std::string>& mapNames) {
  this->entries.clear();
  for (std::vector<std::string>::const_iterator it = mapNames.begin(); it != mapNames.end(); ++it) {
    CWorldViewField* field = g_worldViewMgr.worlds[0]->FindField(it->c_str());
    if (field) {
      std::string name = field->name;
      WorldViewArea area = field->area;
      RoMapMarker marker;
      SetRoMapMarker(name, area, marker);
      this->entries.push_back(marker);
    }
  }
  this->m_routeBuilt = 1;
}

// OFFSET: 0x00938FF0
// FUNCTION: fn_12754
int UIRoMapWnd::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  switch (message) {
  case UM_COMMAND:
    switch (argument1) {
    case ID_CLOSE:
      g_windowMgr.CloseWindow(WID_ROMAPWND);
      return 0;
    case ID_STATUS: {
      UICheckBox* labelCheck = this->m_labelCheck;
      this->m_showLabels = !this->m_showLabels;
      labelCheck->geometry.state = this->m_showLabels;
      labelCheck->Invalidate();
      this->Invalidate();
      return 0;
    }
    case ID_BASE:
      g_windowMgr.EnsureWindow(WID_NAVIGATIONV4WND);
      if (g_windowMgr.navigationWnd) {
        g_windowMgr.navigationWnd->SendMsg(nullptr, UM_COMMAND, ID_BASE, 0, 0, 0);
      }
      this->UpdateNavigationButtons();
      return 0;
    case ID_SEARCH:
      if (this->m_searchEdit->Length()) {
        std::string name(this->m_searchEdit->Text());
        if (g_navigationManager.SearchNavigation(name, NAVIGATION_SEARCH_ALL, true) == true) {
          this->RefreshWorldMapLevels();
        }
        return 0;
      }
      break;
    }
    break;

  case UM_COMBOBOX_SELECTED:
    if (this->m_worldCombo == sender) {
      g_worldViewMgr.currentWorld = argument1;
      this->Invalidate();
      return 0;
    }
    if (argument1 >= 0 && static_cast<unsigned int>(argument1) < this->fieldNames.size()) {
      {
      std::string name(g_worldViewMgr.CurrentWorld()->maps[this->selectedMapIndex]->fields[argument1]->name);
      if (name.size() > 4) {
        name.resize(name.size() - 4);
      }
      g_navigationManager.expandedMap = false;
      g_navigationManager.SearchNavigation(name, NAVIGATION_SEARCH_ALL, false);
      if (g_windowMgr.LookupWindow(WID_NAVIGATIONV4WND)) {
        g_windowMgr.navigationWnd->SelectRoute(0);
        g_windowMgr.navigationWnd->SelectRouteNode(0);
      }
      this->UpdateNavigationButtons();
      }
      this->Invalidate();
      return 0;
    }
    break;

  case UM_REFRESH:
    this->ClearRecords();
    this->RefreshPartyRecords();
    this->Invalidate();
    return 0;

  case UM_DEFPUSH:
    if (this->m_searchEdit == sender) {
      if (this->m_searchEdit->Length() > 0) {
        this->SendMsg(this->m_searchEdit, UM_COMMAND, ID_SEARCH, 0, 0, 0);
        break;
      }
    }
    [[fallthrough]];

  default:
    return UIFrameWnd::SendMsg(sender, message, argument1, argument2, argument3, argument4);
  }

  return 0;
}

// OFFSET: 0x0091CFB0
// FUNCTION: fn_12623
bool CFlyingShipRouteInfo::UpdateRoute(WorldViewRecord* record) {
  if (record != nullptr && this->IsRouteMap(record->name)) {
    if (this->m_routeBuilt == 1) {
      return true;
    }

    std::string name = record->name;

    switch (this->routeType) {
    case FLYING_SHIP_ROUTE_EINBROCH:
      if (name == "einbroch.rsw") {
        std::vector<std::string> route;
        route.push_back("einbroch.rsw");
        route.push_back("lighthalzen.rsw");
        route.push_back("einbroch.rsw");
        route.push_back("yuno.rsw");
        route.push_back("hugel.rsw");
        route.push_back("yuno.rsw");
        route.push_back("einbroch.rsw");
        this->BuildRoute(route);
        return true;
      } else if (name == "lighthalzen.rsw") {
        std::vector<std::string> route;
        route.push_back("lighthalzen.rsw");
        route.push_back("einbroch.rsw");
        route.push_back("yuno.rsw");
        route.push_back("hugel.rsw");
        route.push_back("yuno.rsw");
        route.push_back("einbroch.rsw");
        route.push_back("lighthalzen.rsw");
        this->BuildRoute(route);
        return true;
      } else if (name == "hugel.rsw") {
        std::vector<std::string> route;
        route.push_back("hugel.rsw");
        route.push_back("yuno.rsw");
        route.push_back("einbroch.rsw");
        route.push_back("lighthalzen.rsw");
        route.push_back("einbroch.rsw");
        route.push_back("yuno.rsw");
        route.push_back("hugel.rsw");
        this->BuildRoute(route);
        return true;
      } else if (name == "yuno.rsw") {
        std::vector<std::string> route;
        route.push_back("yuno.rsw");
        route.push_back("einbroch.rsw");
        route.push_back("lighthalzen.rsw");
        route.push_back("einbroch.rsw");
        route.push_back("yuno.rsw");
        route.push_back("hugel.rsw");
        route.push_back("yuno.rsw");
        this->BuildRoute(route);
        return true;
      } else {
        return false;
      }
    case FLYING_SHIP_ROUTE_IZLUDE: {
      if (name == "izlude.rsw") {
        std::vector<std::string> route;
        route.push_back("izlude.rsw");
        route.push_back("yuno.rsw");
        route.push_back("ra_fild12.rsw");
        route.push_back("izlude.rsw");
        this->BuildRoute(route);
        return true;
      } else if (name == "ra_fild12.rsw") {
        std::vector<std::string> route;
        route.push_back("ra_fild12.rsw");
        route.push_back("izlude.rsw");
        route.push_back("yuno.rsw");
        route.push_back("ra_fild12.rsw");
        this->BuildRoute(route);
        return true;
      } else if (name == "yuno.rsw") {
        std::vector<std::string> route;
        route.push_back("yuno.rsw");
        route.push_back("ra_fild12.rsw");
        route.push_back("izlude.rsw");
        route.push_back("yuno.rsw");
        this->BuildRoute(route);
        return true;
      } else {
        return false;
      }
    }
    }

    return false;
  }

  if (this->m_moving) {
    this->routeReset = 1;
    this->segmentIndex = 0;
    this->travelledDistance = 0.0f;
    this->m_moving = 0;
    this->m_routeBuilt = 0;
  }
  return false;
}

// OFFSET: 0x00932BA0
// FUNCTION: fn_45685
void CFlyingShipRouteInfo::UpdateAnimation(UIRoMapWnd* wnd, float elapsed) {
  const int last = static_cast<int>(this->entries.size()) - 1;
  if (last > 0) {
    this->m_moving = 1;
    if (this->travelledDistance > this->segmentLength) {
      if (this->segmentIndex >= last - 1) {
        wnd->Invalidate();
        this->segmentIndex = -1;
      }
      this->travelledDistance = 0.0f;
      ++this->segmentIndex;
    }

    const float dy = this->entries[this->segmentIndex].center.y - this->entries[this->segmentIndex + 1].center.y;
    const float dx = this->entries[this->segmentIndex].center.x - this->entries[this->segmentIndex + 1].center.x;
    const float distance = SquareRoot(dx * dx + dy * dy);
    if (this->travelledDistance == 0.0f) {
      this->segmentLength = distance;
    }
    this->travelledDistance = elapsed * 200.0f + this->travelledDistance;
    this->segmentProgress = this->travelledDistance / this->segmentLength;
  }
}


// OFFSET: 0x00940400
// FUNCTION: fn_45686
void UIRoMapWnd::UpdateFlyingShipRoute(CFlyingShipRouteInfo* route, float elapsed) {
  if (this != nullptr) {
    if (!route->UpdateRoute(this->selectedRecord)) {
      return;
    }

    route->UpdateAnimation(this, elapsed);
    route->Draw(this);
  }
}

// OFFSET: 0x0091B0A0
// FUNCTION: fn_45666
void UIRoMapWnd::DrawLevelAreas() {
  const int count = g_worldViewMgr.LevelCount();
  if (count <= 0) {
    return;
  }
  for (int index = 0; index < count; ++index) {
    int kind = 0;
    const int* area = g_worldViewMgr.LevelAreaAt(kind, index, true);
    if (area == nullptr) {
      continue;
    }

    const int x = area[0] + 1;
    const int y = area[1] + 1;
    const int width = area[2] - area[0] - 2;
    const int height = area[3] - area[1] - 2;
    DrawAlphaRectangle(x, y, width, height, g_worldViewMgr.searchColors[kind]);
    DrawTexturedRectangle(x, y, width, height, 0xFFFFFFFF, g_texMgr.Load(g_worldViewMgr.searchImages[kind].c_str(), 0, false, true, false));
  }
}

// OFFSET: 0x0091B010
// FUNCTION: fn_45665
void UIRoMapWnd::DrawWorldSelection() {
  if (!g_worldViewMgr.selection.name.empty() && g_worldViewMgr.currentWorld == g_worldViewMgr.selection.worldIndex) {
    const WorldViewArea area = g_worldViewMgr.selection.area;
    DrawTexturedRectangle(
      area.left, area.top, area.right - area.left, area.bottom - area.top, 0xEEFFFFFF,
      g_texMgr.Load("유저인터페이스\\worldview_interface\\wv_Select.bmp", 0, false, true, false)
    );
  }
}

// OFFSET: 0x00919250
// FUNCTION: fn_45766
void UIRoMapWnd::DrawPreviewTexture() {
  constexpr int previewExtent = 130;
  if (this->previewTexture != nullptr) {
    DrawAlphaRectangle(this->previewArea->left, this->previewArea->top, previewExtent, previewExtent, 0x88000000);
    this->previewTexture->Stretch(this->previewArea->left, this->previewArea->top, previewExtent, previewExtent);
  }
}

// OFFSET: 0x0091B750
// FUNCTION: fn_45667
void UIRoMapWnd::DrawPreviewOverlay() {
  const WorldViewRecord* selected = this->selectedRecord;
  if (selected != nullptr && this->previewArea != nullptr) {
    DrawAlphaRectangle(
      selected->area.left, selected->area.top, selected->area.right - selected->area.left, selected->area.bottom - selected->area.top,
      g_worldViewMgr.selectBoxColor
    );
    this->DrawPreviewTexture();
  }

  const RoMapTooltipBox* tooltip = this->hoverTooltip;
  if (tooltip != nullptr) {
    DrawAlphaRectangle(tooltip->x, tooltip->y, tooltip->width, tooltip->height, 0x66000000);
  }
}

// OFFSET: 0x009192A0
// FUNCTION: fn_48427
void UIRoMapWnd::DrawRecordLabels() {
  const int currentWorld = g_worldViewMgr.currentWorld;
  for (std::list<WorldViewRecord>::const_iterator it = this->m_records.begin(); it != this->m_records.end(); ++it) {
    if (currentWorld != it->worldIndex) {
      continue;
    }

    const int left = it->area.left;
    const int right = it->area.right;
    const int top = it->area.top;
    const int bottom = it->area.bottom;
    this->DrawRoundedOutline(left, top, right - left, bottom - top, 0xFFFFFF);
    std::string name = it->name;
    if (name.size() > 4) {
      name.resize(name.size() - 4);
    }

    const int textOffset = this->TextWidth(name.c_str(), 0, 0, 12, 1, 0) - it->area.right - it->area.left;
    int x = textOffset / 2;
    if (x < 0) {
      x = -(textOffset / 2);
    }
    this->DrawOutlinedText(x, it->area.top + 2, name.c_str(), 0, 0xFFFFFF, 0, 0, 12, 1, 0);
    const std::string mapName = reinterpret_cast<const char*>(g_modeMgr.GetGameMode()->SendMsg(MM_QUERYRSWNAME, 0, 0, 0, 0));
    if (mapName == it->name) {
      const std::string mark = "\xA1\xDA";
      const int markOffset = this->TextWidth(mark.c_str(), 0, 0, 12, 1, 0) - it->area.right - it->area.left;
      int markX = markOffset / 2;
      if (markX < 0) {
        markX = -(markOffset / 2);
      }
      this->DrawOutlinedText(markX, it->area.top + 16, mark.c_str(), 0, 0x8080F0, 0xFFFFFF, 0, 12, 1, 0);
    }
  }
}

// OFFSET: 0x009196E0
// FUNCTION: fn_12597
void UIRoMapWnd::DrawWorld() {
  g_worldViewMgr.Draw(this->m_showLabels, 0, 17, this->geometry.width, this->geometry.height - 17);
  this->DrawLevelAreas();
  this->DrawMarks();
  this->DrawWorldSelection();
  this->DrawRecordFaces(1);
  this->DrawDungeonLinks();
  this->DrawPreviewOverlay();

  if (this->m_resetTime == 1) {
    this->m_lastTime = timeGetTime();
    this->m_resetTime = 0;
  }

  const std::uint32_t now = timeGetTime();
  const std::uint32_t delta = now - this->m_lastTime;
  this->m_lastTime = now;
  const float elapsed = static_cast<float>(delta) / 1000.0f;
  this->DrawKafraMarkers(elapsed);
  [this](CFlyingShipRouteInfo& route, float elapsed) {
    if (!route.UpdateRoute(this->selectedRecord)) {
      return;
    }

    const int last = static_cast<int>(route.entries.size()) - 1;
    if (last > 0) {
      route.m_moving = 1;
      if (route.travelledDistance > route.segmentLength) {
        if (route.segmentIndex >= last - 1) {
          this->Invalidate();
          route.segmentIndex = -1;
        }
        route.travelledDistance = 0.0f;
        ++route.segmentIndex;
      }

      const float dy = route.entries[route.segmentIndex].center.y - route.entries[route.segmentIndex + 1].center.y;
      const float dx = route.entries[route.segmentIndex].center.x - route.entries[route.segmentIndex + 1].center.x;
      const float distance = SquareRoot(dx * dx + dy * dy);
      if (route.travelledDistance == 0.0f) {
        route.segmentLength = distance;
      }
      route.travelledDistance = elapsed * 200.0f + route.travelledDistance;
      route.segmentProgress = route.travelledDistance / route.segmentLength;
    }
    route.Draw(this);
  }(this->m_einbrochRoute, elapsed);
  [this](CFlyingShipRouteInfo& route, float elapsed) {
    if (!route.UpdateRoute(this->selectedRecord)) {
      return;
    }

    const int last = static_cast<int>(route.entries.size()) - 1;
    if (last > 0) {
      route.m_moving = 1;
      if (route.travelledDistance > route.segmentLength) {
        if (route.segmentIndex >= last - 1) {
          this->Invalidate();
          route.segmentIndex = -1;
        }
        route.travelledDistance = 0.0f;
        ++route.segmentIndex;
      }

      const float dy = route.entries[route.segmentIndex].center.y - route.entries[route.segmentIndex + 1].center.y;
      const float dx = route.entries[route.segmentIndex].center.x - route.entries[route.segmentIndex + 1].center.x;
      const float distance = SquareRoot(dx * dx + dy * dy);
      if (route.travelledDistance == 0.0f) {
        route.segmentLength = distance;
      }
      route.travelledDistance = elapsed * 200.0f + route.travelledDistance;
      route.segmentProgress = route.travelledDistance / route.segmentLength;
    }
    route.Draw(this);
  }(this->m_izludeRoute, elapsed);
}

// INLINED
static void DisableEdit(UIEditCtrl* edit) {
  edit->disabled = 1;
  edit->Invalidate();
}

// OFFSET: 0x00925530
// FUNCTION: fn_12648
void UIRoMapWnd::OnCreate(int, int) {
  this->m_worldCombo = new UIComboBoxDefWnd();
  this->m_worldCombo->dropdownHeight = 67;
  this->m_worldCombo->SetSize(110, this->m_comboHeight);
  this->m_worldCombo->Move(17, 0);
  this->m_worldCombo->SetBorderColor(100, 100, 100);
  this->m_worldCombo->SetColor(232, 232, 232);
  this->AddChild(this->m_worldCombo);
  const int worldCount = static_cast<int>(g_worldViewMgr.worlds.size());
  for (int index = 0; index < worldCount; ++index) {
    this->m_worldCombo->AddOption(g_worldViewMgr.worlds[index]->name, 0);
  }

  this->m_worldCombo->Select(g_worldViewMgr.SelectCurrentWorld());
  g_worldViewMgr.LoadTextures();
  this->Invalidate();
  {
    std::string name = g_navigationManager.GetCurrentTargetName();
    if (!name.empty()) {
      name.append(".rsw", 4);
      g_worldViewMgr.SelectField(name.c_str());
    } else {
      g_worldViewMgr.ResetSelection();
    }
  }

  this->RefreshWorldMapLevels();
  this->RefreshWorldMapMarks();
  int x = this->geometry.width - 18;
  UIBitmapButton* closeButton = new UIBitmapButton();
  closeButton->SetBitmap("유저인터페이스\\basic_interface\\world_close_off.bmp", BUTTON_STATE_NORMAL, 0);
  closeButton->SetBitmap("유저인터페이스\\basic_interface\\world_close_on.bmp", BUTTON_STATE_HOVER, 0);
  closeButton->SetBitmap("유저인터페이스\\basic_interface\\world_close_on.bmp", BUTTON_STATE_PRESSED, 0);
  closeButton->SetSize(closeButton->BitmapWidth(), closeButton->BitmapHeight());
  closeButton->Move(x, 0);
  closeButton->SetId(ID_CLOSE);
  closeButton->SetTooltip("ctrl+`");
  this->AddChild(closeButton);

  {
    std::string checked = "유저인터페이스\\checkbox_1.bmp";
    std::string unchecked = "유저인터페이스\\checkbox_0.bmp";
    this->m_labelCheck = new (std::nothrow) UICheckBox();
    this->m_labelCheck->SetSize(80, 12);
    this->m_labelCheck->SetImages(checked.c_str(), unchecked.c_str(), LookupMessage(MSI_WORLDMAP_MSG1));
    this->m_labelCheck->SetId(ID_STATUS);
    x -= 82;
    this->m_labelCheck->Move(x, 3);
    this->m_labelCheck->SetChecked(this->m_showLabels);
    this->m_labelCheck->SetTooltip("Tab");
    this->AddChild(this->m_labelCheck);

    this->m_searchButton = new UIBitmapButton();
    this->m_searchButton->SetBitmap("유저인터페이스\\navigation_interface\\NaviSearch_A.bmp", BUTTON_STATE_NORMAL, 0);
    this->m_searchButton->SetBitmap("유저인터페이스\\navigation_interface\\NaviSearch_B.bmp", BUTTON_STATE_HOVER, 0);
    this->m_searchButton->SetBitmap("유저인터페이스\\navigation_interface\\NaviSearch_C.bmp", BUTTON_STATE_PRESSED, 0);
    this->m_searchButton->SetSize(this->m_searchButton->BitmapWidth(), this->m_searchButton->BitmapHeight());
    this->m_searchButton->Move(-100, -100);
    this->m_searchButton->SetId(ID_SEARCH);
    this->m_searchButton->SetTooltip(LookupMessage(MSI_NAVIGATION_SEARCH));
    this->AddChild(this->m_searchButton);

    this->m_searchListButton = new UIBitmapButton();
    this->m_searchListButton->SetBitmap("유저인터페이스\\scroll0down.bmp", BUTTON_STATE_NORMAL, 0);
    this->m_searchListButton->SetBitmap("유저인터페이스\\scroll0down.bmp", BUTTON_STATE_HOVER, 0);
    this->m_searchListButton->SetBitmap("유저인터페이스\\scroll0down.bmp", BUTTON_STATE_PRESSED, 0);
    this->m_searchListButton->SetSize(this->m_searchListButton->BitmapWidth(), this->m_searchListButton->BitmapHeight());
    this->m_searchListButton->Move(-100, -100);
    this->m_searchListButton->SetId(ID_BASE);
    this->m_searchListButton->SetTooltip(LookupMessage(MSI_WORLDMAP_NAVIGATION_SET));
    this->AddChild(this->m_searchListButton);

    this->m_searchEdit = new UIEditCtrl();
    this->m_searchEdit->SetSize(200, 18);
    this->m_searchEdit->Move(-100, -100);
    this->m_searchEdit->maximum = 60;
    this->m_searchEdit->Background(232, 232, 232);
    this->m_searchEdit->Border(200, 100, 100);
    this->m_searchEdit->flat = 0;
    this->m_searchEdit->SetTooltip(LookupMessage(MSI_NAVIGATION_SETSTRING));
    this->AddChild(this->m_searchEdit);
    if (g_replayAnimationScaling != 0) {
      DisableEdit(this->m_searchEdit);
    }

    this->UpdateNavigationButtons();
  }

  this->RefreshPartyRecords();
}

// OFFSET: 0x009160A0
// FUNCTION: fn_49059
void UIRoMapWnd::ApplyExceptionMiniMapOffset(WorldViewRecord* record) {
  if (g_exceptionMiniMapPosList.find(record->name) != g_exceptionMiniMapPosList.end()) {
    const MiniMapPosition offset = g_exceptionMiniMapPosList[record->name];
    record->area.left = static_cast<int>(record->area.left + offset.x);
    record->area.top = static_cast<int>(record->area.top + offset.y);
    record->area.right = static_cast<int>(record->area.right + offset.x);
    record->area.bottom = static_cast<int>(record->area.bottom + offset.y);
  }
}

// OFFSET: 0x00918D70
// FUNCTION: fn_12596
void UIRoMapWnd::DrawSelectedMapPreview() {
  if (this->selectedRecord == nullptr) {
    return;
  }

  if (this->selectedRecord->mapIndex < 100) {
    const WorldViewRecord* record = this->selectedRecord;
    const int right = record->screenArea.right;
    const int left = record->screenArea.left;
    const int top = record->screenArea.top;
    const int bottom = record->screenArea.bottom;
    this->DrawRoundedOutline(left, top, right - left, bottom - top, g_worldViewMgr.dungeonSelectTextColor);
  }

  {
    const WorldViewRecord* record = this->selectedRecord;
    const int right = record->area.right;
    const int left = record->area.left;
    const int top = record->area.top;
    const int bottom = record->area.bottom;
    this->DrawRoundedOutline(left, top, right - left, bottom - top, g_worldViewMgr.dungeonSelectTextColor);
  }

  {
    WorldViewRecord* record = this->selectedRecord;
    const WorldViewArea savedArea = record->area;

    bool hasKafraService;
    {
      const std::string mapName = record->name;
      hasKafraService = g_kafraServiceMapList.find(mapName) != g_kafraServiceMapList.end();
    }
    if (hasKafraService) {
      this->ApplyExceptionMiniMapOffset(this->selectedRecord);
    }

    this->selectedRecord->area = savedArea;
  }

  WorldViewRecord* record = this->selectedRecord;
  int x = record->area.right + 10;
  int y = record->area.top + 10;
  if (x + 130 > g_renderer->viewport.width) {
    x = record->area.left - 140;
  }
  if (y + 130 > g_renderer->viewport.height) {
    y = g_renderer->viewport.height - 130;
  }

  WorldViewArea* previous = this->previewArea;
  this->previewArea = new WorldViewArea(x, y, x + 130, y + 130);
  if (previous != nullptr) {
    delete previous;
  }

  {
    tagRECT area = {x, y, x + 130, y + 130};
    this->FillSurface(0xFFFF00FF, &area);
    std::string name = this->selectedRecord->name;
    if (name.size() > 4) {
      name.resize(name.size() - 4);
    }

    this->DrawOutlinedText(x + 3, y + 115, name.c_str(), 0, 0xFFFFFF, 0x5C5C5C, 0, 12, 1, 0);
    {
      std::string path = "유저인터페이스\\map\\";
      path += name;
      path += ".bmp";
      this->previewTexture = g_texMgr.Load(path.c_str(), 0, true, true, false);
    }

    name = g_session.GetMapDisplayName(this->selectedRecord->name.c_str());
    this->DrawOutlinedText(x + 3, y + 3, name.c_str(), 0, 0xD2FF, 0, 0, 12, 1, 0);
  }
}

// OFFSET: 0x00BA4490
// FUNCTION: fn_19686
void UIEntryQueueListBox::AddEntry(const char* name, int value) {
  const auto result = this->m_entries.insert(std::map<std::string, int>::value_type(name, value));
  if (result.second) {
    this->AddLine(name);
  }
}

// OFFSET: 0x00BA46A0
// FUNCTION: fn_19687
int UIEntryQueueListBox::EntryValue(int index) {
  const std::string name = this->lines[index];
  const auto it = this->m_entries.find(name);
  if (it != this->m_entries.end()) {
    return it->second;
  }

  return -1;
}

// OFFSET: 0x00706B00
// FUNCTION: fn_07050
void CClimaxEffect::Open() {
  this->retained = 1;

  CEZ2STRParticle* particle = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 5));
  particle->Load("climax\\climax\\climax.str");
  particle->m_loop = true;
  this->particles[0] = particle;

  CEZ2STRParticle* bottom = static_cast<CEZ2STRParticle*>(CreateEZ2STRParticle(&this->positionVector, 13));
  switch (this->effectLevel) {
    case 1:
      bottom->Load("climax\\climax_bottom\\climax_bottom_1.str");
      break;
    case 2:
      bottom->Load("climax\\climax_bottom\\climax_bottom_2.str");
      break;
    case 3:
      bottom->Load("climax\\climax_bottom\\climax_bottom_3.str");
      break;
    case 4:
      bottom->Load("climax\\climax_bottom\\climax_bottom_4.str");
      break;
    case 5:
      bottom->Load("climax\\climax_bottom\\climax_bottom_5.str");
      break;
  }

  bottom->m_loop = true;
  this->particles[1] = bottom;
  this->AddEvent(EFFECT_EVENT_SOUND, "effect\\AG_CLIMAX.wav", 0, 0);
}

