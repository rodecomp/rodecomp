#ifndef RAGNAROK_SOURCE_CONTENTS_MAP_MAPSKYMGR_H
#define RAGNAROK_SOURCE_CONTENTS_MAP_MAPSKYMGR_H

#include "Script/LuaScript.h"
#include "Utility/Math/Vector3d.h"
#include "Utility/Singleton.h"

#include <new>
#include <string>
#include <utility>
#include <vector>

struct CRagEffect;
struct EffectActor;

enum WeatherEffectKind : char {
  WEATHER_EFFECT_CLOUD = 0,
  WEATHER_EFFECT_CLOUD2 = 1,
  WEATHER_EFFECT_CLOUD3 = 2,
  WEATHER_EFFECT_CLOUD4 = 3,
  WEATHER_EFFECT_CLOUD5 = 4,
  WEATHER_EFFECT_CLOUD6 = 5,
  WEATHER_EFFECT_CLOUD7 = 7,
  WEATHER_EFFECT_CLOUD8 = 8,
  WEATHER_EFFECT_STARS = 9,
  WEATHER_EFFECT_CLOUD10 = 10,
  WEATHER_EFFECT_CN_METEOR = 11,
  WEATHER_EFFECT_HAMMER_OF_GOD = 15,
};

struct WeatherColor {
  float r = 0.0f;
  float g;
  float b;

  operator float*() { return &this->r; }
};

class CWeatherEffect {
public:
  // OFFSET: 0x00C7B480
  // FUNCTION: fn_48623
  ~CWeatherEffect() = default;
  CWeatherEffect();

  void AddMapWeather(std::string mapName, std::string weather);
  vector3d GetWindDirection() const;
  void Play(char kind);
  void StartDarken();
  void StopDarken();
  void Fireworks();
  void Maple();
  void StopMaple();
  void Sakura();
  void StopSakura();
  void Snow();
  void StartLightning();
  void StopLightning();
  void Process();
  void ResetEffect();
  void ApplyMapWeather(std::string mapName);
  void ExtendEffect();
  void Unused();

  /* 0000 */ unsigned char darken;
  /* 0001 */ unsigned char enabled;
  /* 0002 */ unsigned char lightning;
  /* 0004 */ std::vector<std::pair<std::string, std::string>> mapWeathers;
  /* 0010 */ EffectActor* actor;
  /* 0014 */ WeatherColor color;
  /* 0020 */ float targetColor[3] = {0.0f, 0.0f, 0.0f};
  /* 002C */ WeatherColor fog;
  /* 0038 */ WeatherColor lightColor;
  /* 0044 */ CRagEffect* effect;
  /* 0048 */ unsigned char padding_0048[0x10];
  /* 0058 */ int counter;
};

class CMapSkyMgr : public Singleton<CMapSkyMgr> {
public:
  __declspec(noinline) CMapSkyMgr();
  virtual ~CMapSkyMgr();

  bool LoadData();
  void ApplyBackgroundFog(const std::string& mapName);
  void ApplyBackgroundColor(const std::string& mapName);
  void Unused();
  void CreateClouds(const std::string& mapName);
  void Apply(const std::string& mapName);
  void ApplyOldClouds(const std::string& mapName);
  void ApplyStars(const std::string& mapName);

private:
  /* 0004 */ LuaScript* m_script;
};

extern CWeatherEffect g_weatherEffect;
extern float g_depthAverageHalf;
extern CMapSkyMgr* g_mapSkyMgr;

// OFFSET: 0x00E5CFB0
// FUNCTION: fn_24375
inline CMapSkyMgr* GetMapSkyMgr() {
  if (!g_mapSkyMgr) {
    g_mapSkyMgr = new (std::nothrow) CMapSkyMgr;
  }

  return g_mapSkyMgr;
}

void IgnoreNull();

#endif
