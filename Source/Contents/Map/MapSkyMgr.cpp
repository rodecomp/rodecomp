#include "Contents/Map/MapSkyMgr.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Effects/Primitives/EffectPrimitiveState.h"
#include "Contents/Effects/Skills/CloudEffect.h"
#include "Contents/World/World.h"
#include "File/MapName.h"
#include "Render/Renderer.h"
#include "Resource/World/TerrainResource.h"
#include "Utility/Math/AffineMatrix.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <new>
#include <sstream>

// GLOBAL: gl_24482
CWeatherEffect g_weatherEffect;

// GLOBAL: gl_24633
float g_depthAverageHalf = 0.5f;

static_assert(sizeof(std::vector<std::string>) == 12);

// OFFSET: 0x005B8D50
// FUNCTION: fn_03431
CMapSkyMgr::CMapSkyMgr() : m_script(nullptr) {
  this->m_script = new LuaScript();
  this->m_script->Open();
}

// OFFSET: 0x005B8DD0
// FUNCTION: fn_03432
void CMapSkyMgr::Unused() {
}

// OFFSET: 0x005B8DE0
// FUNCTION: fn_46466
CMapSkyMgr::~CMapSkyMgr() {
  if (this->m_script) {
    this->m_script->Close();
    delete this->m_script;
    this->m_script = nullptr;
  }
}

// OFFSET: 0x005B8F00
// FUNCTION: fn_03435
bool CMapSkyMgr::LoadData() {
  return this->m_script->Load("Lua Files\\MapSkyData\\MapSkyData", true, false);
}

// OFFSET: 0x005B8F20
// FUNCTION: fn_46467
void CMapSkyMgr::ApplyBackgroundFog(const std::string& mapName) {
  bool backgroundFog = false;
  this->m_script->Call("IsBackGroundFog", "s>b", mapName.c_str(), &backgroundFog);
  if (backgroundFog == true) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    mode->scene->backgroundFog = backgroundFog;
  }
}

// OFFSET: 0x005B8FF0
// FUNCTION: fn_46468
void CMapSkyMgr::ApplyBackgroundColor(const std::string& mapName) {
  int red = 0;
  int green = 0;
  int blue = 0;
  this->m_script->Call("GetBackgroundColor", "s>ddd", mapName.c_str(), &red, &green, &blue);
  g_renderer->SetClearColor(
      0xFF000000u + (static_cast<unsigned char>(red) << 16) +
      (static_cast<unsigned char>(green) << 8) + static_cast<unsigned char>(blue));
}

// OFFSET: 0x00C7B200
// FUNCTION: fn_20362
CWeatherEffect::CWeatherEffect() {
  this->darken = 0;
  this->enabled = 1;
  this->lightning = 0;
  this->effect = nullptr;
  this->actor = nullptr;
  this->counter = 0;
  this->color.Set(1.0f, 1.0f, 1.0f);
  this->fog.Set(0.0f, 0.0f, 0.0f);
  this->lightColor.Set(1.0f, 1.0f, 1.0f);
}

// OFFSET: 0x00C7B530
// FUNCTION: fn_20365
void CWeatherEffect::AddMapWeather(std::string mapName, std::string weather) {
  std::pair<std::string, std::string> entry;
  entry.second = weather;
  entry.first = mapName;
  this->mapWeathers.push_back(entry);
}

// OFFSET: 0x00C7B6F0
// FUNCTION: fn_20366
vector3d CWeatherEffect::GetWindDirection() const {
  vector3d direction = {0.0f, 0.0f, 0.0f};
  const float sine = ClientSine((this->counter >> 3) + 90);
  const float cosine = ClientCosine((this->counter >> 3) + 90);
  direction.z = 0.0f;
  direction.x = cosine * 1000.0f + sine * 0.0f;
  direction.y = cosine * 0.0f - sine * 1000.0f;
  return direction;
}

// OFFSET: 0x00C7B9E0
// FUNCTION: fn_20368
void CWeatherEffect::StartDarken() {
  this->darken = 1;
}

// OFFSET: 0x00C7B9F0
// FUNCTION: fn_20369
void CWeatherEffect::Fireworks() {
  CGameMode* mode = g_modeMgr.GetGameMode();
  this->actor = mode->scene->player;
  this->actor->LaunchEffect(EF_POKJUK_SOUND, vector3d(), 0.0f);

  for (int count = 0; count < 160; ++count) {
    this->actor->LaunchEffect(EF_POKJUK, vector3d(), 0.0f);
  }
}

// OFFSET: 0x00C7B960
// FUNCTION: fn_45933
void CWeatherEffect::Maple() {
  if (this->effect) {
    if (this->effect->GetDuration() - this->effect->stateCnt <= 300) {
      return;
    }
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  this->actor = mode->scene->player;
  this->effect = this->actor->LaunchEffect(EF_MAPLE, vector3d(), 0.0f);
}

// OFFSET: 0x00C7BAA0
// FUNCTION: fn_45581
void CWeatherEffect::Sakura() {
  if (this->effect) {
    if (this->effect->GetDuration() - this->effect->stateCnt <= 300) {
      return;
    }
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  this->actor = mode->scene->player;
  this->effect = this->actor->LaunchEffect(EF_SAKURA, vector3d(), 0.0f);
}

// OFFSET: 0x00C7BB20
// FUNCTION: fn_20370
void CWeatherEffect::Snow() {
  if (this->effect) {
    if (this->effect->GetDuration() - this->effect->stateCnt <= 300) {
      return;
    }
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  this->actor = mode->scene->player;
  this->effect = this->actor->LaunchEffect(EF_SNOW, vector3d(), 0.0f);
}

// OFFSET: 0x00C7BBA0
// FUNCTION: fn_20371
void CWeatherEffect::StartLightning() {
  this->lightning = 1;
  this->counter = 0;
}

// OFFSET: 0x00C7BBB0
// FUNCTION: fn_20372
void CWeatherEffect::Process() {
  if (this->darken == 1) {
    if (this->color.x > 0.5f) {
      this->color.x -= 0.005f;
    }
    if (this->color.y > 0.5f) {
      this->color.y -= 0.005f;
    }
  } else if (this->lightning == 1) {
    ++this->counter;
    if (this->counter > 1000) {
      this->lightning = 0;
    }
    if ((this->counter / 3 & 1) == 0) {
      this->color.x = 0.2f;
      this->color.y = 0.2f;
    } else {
      this->color.x = 1.0f;
      this->color.y = 1.0f;
    }
  } else {
    if (this->color.x < 1.0f && this->color.x < this->targetColor.x) {
      this->color.x += 0.005f;
    }
    if (this->color.y < 1.0f && this->color.y < this->targetColor.y) {
      this->color.y += 0.005f;
    }
    if (this->color.z < 1.0f && this->color.z < this->targetColor.z) {
      this->color.z += 0.005f;
    }
  }

  if (this->effect && !this->actor->Contains(this->effect)) {
    this->effect = nullptr;
  }

  this->lightColor.x = 1.0f - (1.0f - this->fog.x) * (1.0f - this->color.x);
  this->lightColor.y = 1.0f - (1.0f - this->fog.y) * (1.0f - this->color.y);
  this->lightColor.z = 1.0f - (1.0f - this->fog.z) * (1.0f - this->color.z);
}

// OFFSET: 0x00C7BD30
// FUNCTION: fn_20373
void CWeatherEffect::ResetEffect() {
  this->effect = nullptr;
}

// OFFSET: 0x00C7BD40
// FUNCTION: fn_20374
void CWeatherEffect::ApplyMapWeather(std::string mapName) {
  if (!g_serviceOptions.Get(TT_EFFECT_ON_OFF)) {
    return;
  }

  for (auto entry = this->mapWeathers.begin(); entry != this->mapWeathers.end(); ++entry) {
    if (entry->first != mapName) {
      continue;
    }

    if (entry->second == "snow") {
      this->Snow();
    } else if (entry->second == "sakura") {
      this->Sakura();
    } else if (entry->second == "pokjuk") {
      this->Fireworks();
    }
  }
}

// OFFSET: 0x00C7C010
// FUNCTION: fn_20375
void CWeatherEffect::Unused() {
}

// OFFSET: 0x00C7C020
// FUNCTION: fn_52227
void CWeatherEffect::StopMaple() {
  if (this->effect) {
    this->effect->SetStateDuration(this->effect->stateCnt + 300);
  }
}

// OFFSET: 0x00C7C040
// FUNCTION: fn_20376
void CWeatherEffect::StopDarken() {
  this->darken = 0;
}

// OFFSET: 0x00C7C050
// FUNCTION: fn_52229
void CWeatherEffect::StopSakura() {
  if (this->effect) {
    this->effect->SetStateDuration(this->effect->stateCnt + 300);
  }
}

// OFFSET: 0x00C7C070
// FUNCTION: fn_20377
void CWeatherEffect::ExtendEffect() {
  if (this->effect) {
    this->effect->SetStateDuration(this->effect->stateCnt + 300);
  }
}

// OFFSET: 0x00C7C090
// FUNCTION: fn_20378
void CWeatherEffect::StopLightning() {
  this->lightning = 0;
}

// INLINED
static int ClampedRandom(int range) {
  if (range == 0) {
    return 0;
  }
  const int value = rand() % range;
  return value >= 0 ? value : 0;
}

// INLINED
static void SetCloudColor(CCloud* cloud, unsigned char red, unsigned char green, unsigned char blue) {
  cloud->red = red;
  cloud->green = green;
  cloud->blue = blue;
}

// INLINED
static void SetCloudVelocity(CCloud* cloud, float x, float y, float z) {
  cloud->scaleBase = x;
  cloud->scaleRange = y;
  cloud->scaleAmplitude = z;
}

// INLINED
static void SetCloudScriptParameters(CCloud* cloud, int fadeInBase, float fadeInStep, int fadeInRange, int fadeOutBase, float fadeOutStep, int fadeOutRange) {
  cloud->fadeInStep = fadeInStep;
  cloud->fadeInBase = fadeInBase;
  cloud->fadeInRange = fadeInRange;
  cloud->fadeOutStep = fadeOutStep;
  cloud->fadeOutBase = fadeOutBase;
  cloud->fadeOutRange = fadeOutRange;
}

// INLINED
static void SetCloudSpan(CCloud* cloud, float x, float z) {
  cloud->offsetRangeX = x;
  cloud->offsetRangeZ = z;
}

// OFFSET: 0x005B90F0
// FUNCTION: fn_03436
void CMapSkyMgr::CreateClouds(const std::string& mapName) {
  int typeCount = 0;
  this->m_script->Call("GetCloudTypeNum", "s>d", mapName.c_str(), &typeCount);

  const float mapWidth = static_cast<float>(
    g_modeMgr.GetGameMode()->scene->terrain->width * g_modeMgr.GetGameMode()->scene->terrain->cellSize);
  const float mapHeight = static_cast<float>(
    g_modeMgr.GetGameMode()->scene->terrain->height * g_modeMgr.GetGameMode()->scene->terrain->cellSize);

  for (int type = 1; type <= typeCount; ++type) {
    int count = 0;
    int range = 130;
    int red = 0;
    int green = 0;
    int blue = 0;
    double velX = 0.0;
    double velY = 0.0;
    double velZ = 0.0;
    double param2 = 0.0;
    double param5 = 0.0;
    int param0 = 0;
    int param1 = 0;
    int param3 = 0;
    int param4 = 0;
    double posY = 0.0;
    double param7 = 0.0;
    unsigned char flag = 1;

    this->m_script->Call(
      "GetCloudInfo",
      "sd>dddddlllddlddlllb",
      mapName.c_str(),
      type,
      &count,
      &range,
      &red,
      &green,
      &blue,
      &velX,
      &velY,
      &velZ,
      &param0,
      &param1,
      &param2,
      &param3,
      &param4,
      &param5,
      &posY,
      &param7,
      &flag
    );

    const float spanX = mapWidth / static_cast<float>(count + 1);
    const float spanZ = mapHeight / static_cast<float>(count + 1);
    for (int index = 0; index < count; ++index) {
      const int signX = ClampedRandom(2);
      const int offsetX = ClampedRandom(static_cast<int>(mapWidth * 0.5f));
      const float x = static_cast<float>((1 - 2 * signX) * offsetX);

      const int signZ = ClampedRandom(2);
      const int offsetZ = ClampedRandom(static_cast<int>(mapHeight * 0.5f));
      const float z = static_cast<float>((1 - 2 * signZ) * offsetZ);
      vector3d position;
      position = vector3d(x, static_cast<float>(posY), z);

      CEffectMgr* effectMgr = g_effectMgr;
      CEffect* spawned = effectMgr->Spawn(0, EF_MAP_CLOUD, position, 0, -1, 0, 0);
      if (!spawned) {
        continue;
      }

      auto* cloud = static_cast<CCloud*>(spawned);
      cloud->range = range;
      SetCloudColor(cloud, static_cast<unsigned char>(red), static_cast<unsigned char>(green), static_cast<unsigned char>(blue));
      SetCloudVelocity(cloud, static_cast<float>(velX), static_cast<float>(velY), static_cast<float>(velZ));
      SetCloudScriptParameters(cloud, param0, static_cast<float>(param2), param1, param3, static_cast<float>(param5), param4);
      cloud->offsetRangeY = static_cast<float>(param7);
      SetCloudSpan(cloud, spanX, spanZ);
      cloud->renderFlag = flag;
      cloud->ResetParticles();
    }
  }
}

// OFFSET: 0x005B95F0
// FUNCTION: fn_03437
void CMapSkyMgr::Apply(const std::string& mapName) {
  std::string sky = ScriptMapName(mapName.c_str());
  unsigned char exists = 0;
  this->m_script->Call("IsExistMapSkyData", "s>b", sky.c_str(), &exists);
  if (exists == 0) {
    g_renderer->SetClearColor(0xFF000000u);
    return;
  }

  this->ApplyBackgroundColor(sky);

  this->ApplyStars(sky);
  this->CreateClouds(sky);
  this->ApplyOldClouds(sky);
  this->ApplyBackgroundFog(sky);
}

// OFFSET: 0x005B9A80
// FUNCTION: fn_48981
void CMapSkyMgr::ApplyOldClouds(const std::string& mapName) {
  int oldCount = 0;
  this->m_script->Call("GetOldCloudTypeNum", "s>d", mapName.c_str(), &oldCount);
  for (int index = 1; index <= oldCount; ++index) {
    int info = -1;
    this->m_script->Call("GetOldCloudInfo", "sd>d", mapName.c_str(), index, &info);
    if (info != -1) {
      g_weatherEffect.Play(static_cast<char>(info));
    }
  }
}

// OFFSET: 0x005B9BF0
// FUNCTION: fn_48982
void CMapSkyMgr::ApplyStars(const std::string& mapName) {
  unsigned char drawStar = 0;
  this->m_script->Call("IsDrawStar", "s>b", mapName.c_str(), &drawStar);
  if (drawStar == 1) {
    g_weatherEffect.Play(WEATHER_EFFECT_STARS);
  }
}

// GLOBAL: gl_24480
template <>
CMapSkyMgr* Singleton<CMapSkyMgr>::s_instance = nullptr;

// OFFSET: 0x00E5D100
// FUNCTION: fn_24378
void IgnoreNull() {
}

// OFFSET: 0x00E5D110
// FUNCTION: fn_24379
extern "C" void RegisterLowercaseName(const char* name) {
  if (!name) {
    return;
  }

  std::string lowered(name);
  std::transform(lowered.begin(), lowered.end(), lowered.begin(), [](unsigned char character) { return static_cast<char>(std::tolower(character)); });

  std::vector<std::string>::iterator it = g_session.skyMapNames.begin();
  for (; it != g_session.skyMapNames.end(); ++it) {
    if (it->compare(lowered.c_str()) == 0) {
      break;
    }
  }

  if (g_session.skyMapNames.end() == it) {
    g_session.skyMapNames.push_back(lowered.c_str());
  }
}

#include "Contents/Map/MapInfoMgr.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Tables/MessageTable.h"
#include "Render/DeviceContext/DCBitmap.h"
#include "Render/DeviceContext/DeviceContext.h"
#include "Render/Renderer.h"
#include "Render/Text/TextContext.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Script/NLuaState.h"
#include "Utility/Text/FormatString.h"

#include "Resource/MSGSTRINGID.h"
extern "C" {
#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
}

#include <timeapi.h>

#include <algorithm>
#include <cstring>
#include <new>
#include <utility>

template <>
// OFFSET: 0x006CE200
// FUNCTION: fn_49408
inline std::map<std::string, MapInfo>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// GLOBAL: gl_24842
CMapInfoMgr* g_mapInfoMgr;

// OFFSET: 0x006CDD80
// FUNCTION: fn_46451
CMapInfoMgr::CMapInfoMgr() : m_display(nullptr) {
  this->m_initialized = true;
}

// OFFSET: 0x006CDE30
// FUNCTION: fn_06480
MapNameDisplay::MapNameDisplay(std::string name, std::string subName, std::string bmp) {
  const std::string path = FormatOwnedString("유저인터페이스\\display_mapname\\%s.png", bmp.c_str());
  this->m_texture = g_texMgr.Load(path.c_str(), 0, false, true, false);
  if (this->m_texture != nullptr) {
    this->m_width = static_cast<unsigned short>(g_renderer->viewport.width);
    this->m_height = static_cast<unsigned short>(static_cast<float>(g_renderer->viewport.height) * 0.2f);
    const float scale = static_cast<float>(this->m_height) / static_cast<float>(this->m_texture->Height());

    this->m_dc = CreateBitmapDC(this->m_width, this->m_height, false);
    this->m_dc->Fill(nullptr, 0);
    this->m_dc->SetAlpha(true);

    TextContext text(*this->m_dc);
    text.SetColor(0xFFFFFF);
    const int family = g_serviceType != ServiceKorea ? 0 : 29;

    text.SetFont(family, static_cast<int>(scale * 16.0f), 1, 0);
    SIZE nameSize;
    text.Measure(name.c_str(), static_cast<int>(std::strlen(name.c_str())), &nameSize);
    text.Draw(
      static_cast<int>(static_cast<float>(this->m_width - nameSize.cx) * 0.5f), static_cast<int>(scale * 72.0f), name.c_str(),
      static_cast<int>(std::strlen(name.c_str()))
    );

    text.SetFont(family, static_cast<int>(scale * 44.0f), 1, 0);
    SIZE subNameSize;
    text.Measure(subName.c_str(), static_cast<int>(std::strlen(subName.c_str())), &subNameSize);
    text.Draw(
      static_cast<int>(static_cast<float>(this->m_width - subNameSize.cx) * 0.5f), static_cast<int>(scale * 95.0f), subName.c_str(),
      static_cast<int>(std::strlen(subName.c_str()))
    );

    this->m_dc->SetAlpha(static_cast<unsigned char>(0xFF));
    this->m_startTime = timeGetTime();
  }
}

// OFFSET: 0x006CE530
// FUNCTION: fn_47492
// OFFSET: 0x006CE6A0
// FUNCTION: fn_06483
CMapInfoMgr::~CMapInfoMgr() {
  this->m_maps.clear();
  if (this->m_display != nullptr) {
    delete this->m_display;
    this->m_display = nullptr;
  }
}

// OFFSET: 0x006CE820
// FUNCTION: fn_06484
void CMapInfoMgr::AddMapDisplayName(std::string map, std::string name, bool show) {
  this->m_maps[map].m_displayName = name;
  this->m_maps[map].m_showDisplayName = show;
}

// OFFSET: 0x006CE8C0
// FUNCTION: fn_06485
void CMapInfoMgr::AddMapSignName(std::string map, std::string name, std::string subName) {
  this->m_maps[map].m_sign = std::make_pair(name, subName);
}

// OFFSET: 0x006CEAA0
// FUNCTION: fn_06486
bool CMapInfoMgr::Create() {
  if (g_mapInfoMgr == nullptr) {
    g_mapInfoMgr = new (std::nothrow) CMapInfoMgr();
    if (g_mapInfoMgr != nullptr) {
      if (!g_mapInfoMgr->m_initialized) {
        delete g_mapInfoMgr;
        g_mapInfoMgr = nullptr;
        return false;
      }

      return true;
    }
  }

  return false;
}

// OFFSET: 0x006CEBB0
// FUNCTION: fn_06487
void CMapInfoMgr::ShowMapName(std::string map) {
  const MapInfo* info = this->FindMapInfo(map);
  if (info == nullptr || !info->m_showDisplayName) {
    return;
  }

  std::string bmp = info->m_backgroundBmp;
  if (bmp.size() == 0) {
    bmp.assign("noname", 6);
  }

  std::string name = info->m_sign.first;
  std::string subName = info->m_sign.second;
  if (name.size() == 0 && subName.size() == 0) {
    subName = this->m_emptyName;
  }

  if (this->m_display != nullptr) {
    delete this->m_display;
    this->m_display = nullptr;
  }

  this->m_display = new MapNameDisplay(name, subName, bmp);
}

// OFFSET: 0x006CED70
// FUNCTION: fn_06488
void CMapInfoMgr::Destroy() {
  if (g_mapInfoMgr != nullptr) {
    delete g_mapInfoMgr;
    g_mapInfoMgr = nullptr;
  }
}

// OFFSET: 0x006CED90
// FUNCTION: fn_06489
const char* CMapInfoMgr::GetDisplayName(std::string map) {
  const MapInfo* info = this->FindMapInfo(map);
  if (info == nullptr) {
    return this->m_emptyName.c_str();
  }

  return info->m_displayName.c_str();
}

// OFFSET: 0x006CEE20
// FUNCTION: fn_06490
MapInfo* CMapInfoMgr::FindMapInfo(std::string map) {
  std::string name = map;
  const std::size_t at = name.rfind("@");
  if (at != std::string::npos && at >= 4) {
    name.erase(at - 4, 3);
  }

  const auto found = std::find_if(this->m_maps.begin(), this->m_maps.end(), [name](std::pair<std::string, MapInfo> entry) {
    return entry.first.compare(name) == 0;
  });
  if (found != this->m_maps.end()) {
    return &found->second;
  }

  return nullptr;
}

// OFFSET: 0x006CEF60
// FUNCTION: fn_06491
const char* CMapInfoMgr::GetSignSubName(std::string map) {
  const MapInfo* info = this->FindMapInfo(map);
  if (info != nullptr) {
    return info->m_sign.second.c_str();
  }

  return this->m_emptyName.c_str();
}

// OFFSET: 0x006CEFF0
// FUNCTION: fn_06492
bool CMapInfoMgr::LoadScript() {
  this->m_emptyName = LookupMessage(MSI_NOWHERE);

  NLuaState lua;
  if (!lua.IsValid()) {
    return false;
  }

  luaL_openlibs(lua.GetState());
  lua_register(lua.GetState(), "AddMapDisplayName", CMapInfoMgr::L_AddMapDisplayName);
  lua_register(lua.GetState(), "AddMapSignName", CMapInfoMgr::L_AddMapSignName);
  lua_register(lua.GetState(), "AddMapBackgroundBmp", CMapInfoMgr::L_AddMapBackgroundBmp);

  if (luaL_loadfile(lua.GetState(), "system\\mapInfo_true.lub") != 0) {
    MessageBoxA(nullptr, lua_tostring(lua.GetState(), -1), "CMapInfoMgr", MB_OK);
    return false;
  }
  if (lua_pcall(lua.GetState(), 0, 0, 0) != 0) {
    MessageBoxA(nullptr, lua_tostring(lua.GetState(), -1), "CMapInfoMgr", MB_OK);
    return false;
  }

  lua_getglobal(lua.GetState(), "main");
  if (lua_pcall(lua.GetState(), 0, 2, 0) != 0) {
    MessageBoxA(nullptr, lua_tostring(lua.GetState(), -1), "CMapInfoMgr", MB_OK);
    return false;
  }

  return true;
}

// OFFSET: 0x006CF160
// FUNCTION: fn_46654
inline bool MapNameDisplay::Draw() {
  if (this->m_texture == nullptr) {
    return false;
  }

  int alpha = 255;
  const DWORD elapsed = timeGetTime() - this->m_startTime;
  if (elapsed > 5000) {
    alpha = 5255 - elapsed;
    if (alpha <= 0) {
      return false;
    }
  }

  const std::uint32_t color = (alpha << 24) | 0xFFFFFF;
  const float scale = static_cast<float>(this->m_height) / static_cast<float>(this->m_texture->Height());
  const int width = static_cast<int>(static_cast<float>(this->m_texture->Width()) * scale);
  this->m_texture->StretchTintedTo(
    static_cast<int>(static_cast<float>(this->m_width - width) * 0.5f), static_cast<int>(static_cast<float>(g_renderer->viewport.height) * 0.12f), width,
    this->m_height, color
  );
  this->m_dc->Draw(0, static_cast<int>(static_cast<float>(g_renderer->viewport.height) * 0.12f), this->m_width, this->m_height, color);
  return true;
}

// OFFSET: 0x006CF290
// FUNCTION: fn_06493
void CMapInfoMgr::DrawMapName() {
  if (this->m_display != nullptr && !this->m_display->Draw()) {
    delete this->m_display;
    this->m_display = nullptr;
  }
}

// OFFSET: 0x006CF600
// FUNCTION: fn_06495
int CMapInfoMgr::L_AddMapBackgroundBmp(lua_State* state) {
  if (!lua_isstring(state, -2)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argument 1nd is must string");
  } else {
    const std::string map = lua_tostring(state, -2);
    if (!lua_isstring(state, -1)) {
      lua_pushboolean(state, 0);
      lua_pushstring(state, "argument 2st is must string");
    } else {
      const std::string bmp = lua_tostring(state, -1);
      lua_pushboolean(state, 1);
      lua_pushstring(state, "good");
      CMapInfoMgr* const manager = g_mapInfoMgr;
      manager->AddMapBackgroundBmp(map, bmp);
    }
  }

  return 2;
}

// OFFSET: 0x006CF860
// FUNCTION: fn_06496
int CMapInfoMgr::L_AddMapDisplayName(lua_State* state) {
  if (!lua_isstring(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argument 1st is must string");
  } else {
    const std::string map = lua_tostring(state, -3);
    if (!lua_isstring(state, -2)) {
      lua_pushboolean(state, 0);
      lua_pushstring(state, "argument 2nd is must string");
    } else {
      const std::string name = lua_tostring(state, -2);
      if (lua_type(state, -1) != LUA_TBOOLEAN) {
        lua_pushboolean(state, 0);
        lua_pushstring(state, "argument 3th is must boolean");
      } else {
        const bool show = lua_toboolean(state, -1) > 0;
        lua_pushboolean(state, 1);
        lua_pushstring(state, "good");
        CMapInfoMgr* const manager = g_mapInfoMgr;
        manager->AddMapDisplayName(map, name, show);
      }
    }
  }

  return 2;
}

// OFFSET: 0x006CFB10
// FUNCTION: fn_06497
int CMapInfoMgr::L_AddMapSignName(lua_State* state) {
  if (!lua_isstring(state, -3)) {
    lua_pushboolean(state, 0);
    lua_pushstring(state, "argument 1st is must string");
  } else {
    const std::string map = lua_tostring(state, -3);
    if (!lua_isstring(state, -2)) {
      lua_pushboolean(state, 0);
      lua_pushstring(state, "argument 2nd is must string");
    } else {
      const std::string name = lua_tostring(state, -2);
      if (!lua_isstring(state, -1)) {
        lua_pushboolean(state, 0);
        lua_pushstring(state, "argument 3st is must string");
      } else {
        const std::string subName = lua_tostring(state, -1);
        lua_pushboolean(state, 1);
        lua_pushstring(state, "good");
        CMapInfoMgr* const manager = g_mapInfoMgr;
        manager->AddMapSignName(map, name, subName);
      }
    }
  }

  return 2;
}

// OFFSET: 0x006CE620
// FUNCTION: fn_46562
MapInfo::~MapInfo() {
}
