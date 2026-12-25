#ifndef RAGNAROK_SOURCE_CONTENTS_CONFIGURATION_GAMESETTINGSMGR_H
#define RAGNAROK_SOURCE_CONTENTS_CONFIGURATION_GAMESETTINGSMGR_H

#include "Resource/MSGSTRINGID.h"
#include "Script/LuaInstance.h"
#include "UI/GameSettings/TalkType.h"
#include "Utility/Singleton.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <list>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

struct GameSettingsOption {
  // OFFSET: 0x006C00E0
  // FUNCTION: fn_06301
  GameSettingsOption() = default;

  /* 0000 */ int id = 300;
  /* 0004 */ int tab;
  /* 0008 */ int type;
  /* 000C */ std::string title;
  /* 0024 */ std::string tooltip;
  /* 003C */ int tipBoxId = 0;
  /* 0040 */ std::string description;
  /* 0058 */ bool defaultValue;
  /* 005C */ MSGSTRINGID enabledMessage = MSI_EMPTY;
  /* 0060 */ MSGSTRINGID disabledMessage = MSI_EMPTY;

  GameSettingsOption(const GameSettingsOption&) = default;
  GameSettingsOption(GameSettingsOption&&) = default;
  GameSettingsOption& operator=(const GameSettingsOption&) = default;
  GameSettingsOption& operator=(GameSettingsOption&&) = default;
  // OFFSET: 0x006C0A00
  // FUNCTION: fn_48495
  ~GameSettingsOption() = default;
};

class CGameSettingsMgr : public Singleton<CGameSettingsMgr> {
public:
  CGameSettingsMgr();
  ~CGameSettingsMgr() override;

  /* 0004 */ CLuaInstance script;
  /* 000C */ std::vector<GameSettingsOption> options;
  /* 0018 */ std::unordered_map<int, std::function<void(TALKTYPE, bool, bool, MSGSTRINGID, MSGSTRINGID)>> actions;
  /* 0038 */ std::unordered_map<int, std::function<void()>> functions;

  bool LoadSettings();
  bool ReadOptionTable();
  void ResetToDefaults();
  void ToggleOption(int id);
  void SetOption(int id, bool value, bool notify);
  void ApplyScriptOption(int id, const char* key);
  bool RunFunction(int id);
  std::optional<GameSettingsOption*> FindOption(int id);
  std::list<int> GetOptionIds(int tab);

private:
  void Init_Func();
};

using GameSettings = CGameSettingsMgr;

void ApplyServiceOption(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage);

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(GameSettingsOption) == 0x64);
static_assert(offsetof(GameSettingsOption, defaultValue) == 0x58);
static_assert(offsetof(GameSettings, options) == 0x0C);
static_assert(sizeof(GameSettings) == 0x58);
#endif

#endif
