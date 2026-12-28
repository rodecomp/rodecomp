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

