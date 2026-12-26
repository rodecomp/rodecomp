#include "Client/Mode/GameModeEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Configuration/GameSettingsMgr.h"
#include "Utility/Cipher/EncryptedName.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Skin/SkinMgr.h"
#include "File/File.h"
#include "Contents/Sound/SoundMgr.h"
#include "File/ResourcePath.h"
#include "Render/DX7/RenderSystemDX7.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/ResourcePreload.h"
#include "UI/GameSettings/GameSettingsUI.h"
#include "UI/GameSettings/TalkType.h"
#include "UI/Items/UIItemWnd.h"
#include "UI/Events/UIRoulletteWnd.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Messenger/WhisperBlockMgr.h"
#include "Contents/World/World.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Application/ApplicationWindow.h"
#include "Client/Session/Session.h"
#include "Network/Packets/ClientOptionPacket.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowManagerWindows.h"
#include "UI/Text/UITransBalloonText.h"
#include "Script/LuaInstance.h"
#include "Script/LuaScript.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Singleton.h"
#include "Utility/Text/StringUtil.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"

#include "Resource/MSGSTRINGID.h"
#include "Network/Packets/PacketId.h"
#include "UI/Navigation/UIMinimapZoomWnd.h"
extern "C" {
#include <lua.h>
}

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <format>
#include <functional>
#include <list>
#include <optional>
#include <utility>
#include <string>
#include <vector>
#include <windows.h>
#include <timeapi.h>

__declspec(noinline) void NotifyServiceOption(bool enabled, int enabledMessage, int disabledMessage, int color);

// OFFSET: 0x006C48C0
// FUNCTION: fn_45461
void GreetFriends() {
  g_session.HiFriends(nullptr);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>("[ To Friends ] : (Hi) *^_^*"), 0x1EFFFF, 0, 0, 0);
}

namespace {
#pragma pack(push, 1)
struct ServiceOptionPacket {
  std::int16_t id;
};

struct WhisperBlockPacket {
  std::int16_t id;
  unsigned char enabled;
};

struct ConfigPacket {
  std::int16_t id;
  int type;
  int value;
};
#pragma pack(pop)
}

// OFFSET: 0x006C5DB0
// FUNCTION: fn_06368
void SendServiceOptionPacket() {
  ServiceOptionPacket packet;
  packet.id = ID_CZ_NOCOSPLAY;
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
}

// OFFSET: 0x006C5E70
// FUNCTION: fn_06370
void NotifyServiceOption(bool enabled, int enabledMessage, int disabledMessage, int color) {
  std::string text;
  if (enabled) {
    if (enabledMessage != MSI_EMPTY) {
      text = LookupMessage(enabledMessage);
    }
  } else if (disabledMessage != MSI_EMPTY) {
    text = LookupMessage(disabledMessage);
  }

  if (!text.empty()) {
    g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text.c_str()), color, 0, 0, 0);
  }
}

// OFFSET: 0x006C6050
// FUNCTION: fn_06372
void NotifyGameModeOption() {
  if (CGameMode* mode = g_modeMgr.GetGameMode()) {
    mode->SendMsg(MM_REQ_RANKING, RANKING_POINT_BLACKSMITH, 0, 0, 0);
  }
}

// OFFSET: 0x006C6080
// FUNCTION: fn_06373
void NotifyGameModeOptionAlt() {
  if (CGameMode* mode = g_modeMgr.GetGameMode()) {
    mode->SendMsg(MM_REQ_RANKING, RANKING_POINT_TAEKWON, 0, 0, 0);
  }
}

// OFFSET: 0x006C60B0
// FUNCTION: fn_06374
void NotifyGameModeMenu() {
  if (CGameMode* mode = g_modeMgr.GetGameMode()) {
    mode->SendMsg(MM_REMEMBER_WARPPOINT, 0, 0, 0, 0);
  }
}

// OFFSET: 0x006C60D0
// FUNCTION: fn_48918
void SaveChatToFile() {
  g_windowMgr.SendNotice(UIM_SAVE_CHAT_TO_FILE, 0, 0, 0, 0, 0);
}

// OFFSET: 0x006C40C0
// FUNCTION: fn_06350
void RotatePlayerDirection(bool clockwise) {
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (!mode) {
    return;
  }

  CPlayer* player = mode->scene->player;
  if (!player) {
    return;
  }

  float angle = static_cast<float>((8 - player->Get8Dir(player->render.angle)) * 45) - mode->camera->camera.yaw;
  if (clockwise) {
    angle -= 45.0f;
    player->render.angle = angle;
    if (angle < 0.0f) {
      angle += 360.0f;
      player->render.angle = angle;
    }
  } else {
    angle += 45.0f;
    player->render.angle = angle;
    if (angle >= 360.0f) {
      angle -= 360.0f;
      player->render.angle = angle;
    }
  }

  mode->SendMsg(MM_CHANGE_DIRECTION, (static_cast<int>(angle) + 180) / 45 % 8, 0, 0, 0);
}

// OFFSET: 0x006C41B0
// FUNCTION: fn_06351
void SendConfigServiceOption(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    ConfigPacket packet;
    packet.id = ID_CZ_CONFIG;
    packet.type = 1;
    packet.value = value;
    GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
  }
}

// OFFSET: 0x006C4220
// FUNCTION: fn_06352
void ApplyServiceOptionFlags(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  g_session.SetServiceFlags(value, value);
}

// OFFSET: 0x006C4270
// FUNCTION: fn_06353
void ApplyServiceOption(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }
}

// INLINED
static int FacingDirection(float angle) {
  return (static_cast<int>(angle) + 180) / 45 % 8;
}

// OFFSET: 0x006C42B0
// FUNCTION: fn_06354
void ToggleSitStand() {
  if (std::find_if(g_activeSkillEffects.begin(), g_activeSkillEffects.end(), [](const ActiveSkillEffect& effect) {
        return effect.id == EFST_SUHIDE;
      }) != g_activeSkillEffects.end()) {
    return;
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  if (!mode) {
    return;
  }

  CPlayer* player = mode->scene->player;
  if (!player) {
    return;
  }

  const int motion = (player->render.curMotion != 2) + 1;
  player->render.curMotion = motion;
  player->render.angle = static_cast<float>(std::ceil(player->render.angle));
  mode->SendMsg(MM_CHANGE_DIRECTION, FacingDirection(player->render.angle), motion, 0, 0);

  if (player->render.state == ST_SIT) {
    std::list<unsigned long>& times = mode->periodicTicks;
    times.pop_front();
    times.push_back(timeGetTime());
    const unsigned long elapsed = times.back() - times.front();
    if (elapsed > 1500 && elapsed < 3000) {
      mode->SendMsg(MM_DORIDORI, 0, 0, 0, 0);
      for (unsigned long& time : times) {
        time = 0;
      }
    }
  }
}

// OFFSET: 0x006C44A0
// FUNCTION: fn_06355
void ApplyServiceOptionXmasWeather(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  CGameMode* mode = g_modeMgr.GetGameMode();
  if (!mode) {
    return;
  }

  const std::string mapName = mode->MapName();
  if (mapName == "xmas_fild01.rsw" || mapName == "xmas.rsw") {
    if (g_serviceOptions.Get(TT_EFFECT_ON_OFF)) {
      g_weatherEffect.Snow();
    } else {
      g_weatherEffect.ExtendEffect();
    }
  }
}

// OFFSET: 0x006C4660
// FUNCTION: fn_06357
void ApplyServiceOptionMapFog(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  g_modeMgr.GetGameMode()->ApplyMapFog(value);
}

// OFFSET: 0x006C46C0
// FUNCTION: fn_06358
void ApplyServiceOptionWithNotice(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (g_serviceOptions.Get(TT_HIDE_AURA_ON_OFF)) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ALREADY_AURA_EFFECT_OFF)), 0x64FFFF, 0, 0, 0);
      return;
    }

    g_modeMgr.GetGameMode()->RefreshActorJobEffects(false);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }
}

// OFFSET: 0x006C48F0
// FUNCTION: fn_06360
void ApplyServiceOptionActorRefresh(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  g_modeMgr.GetGameMode()->RefreshActorJobEffects(false);
}

// OFFSET: 0x006C4750
// FUNCTION: fn_06359
void ShowHelpMessages() {
  g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
  int count = 0;
  g_session.m_hotkeyScript->Call("GetTableSizeForC", "s>d", "HelpMsgStr", &count);
  for (int index = 1; index <= count; ++index) {
    const char* text = nullptr;
    if (g_session.m_hotkeyScript->Call("getHelpMsg", "d>s", index, &text) && std::strlen(text) != 0) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text), 0xFFFF64, 0, 0, 0);
    }
  }
}

// OFFSET: 0x006C5D10
// FUNCTION: fn_06366
void ApplyServiceOptionSessionFlag(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  g_session.m_serviceOption229 = value;
}

// OFFSET: 0x006C5D60
// FUNCTION: fn_06367
void ApplyServiceOptionCursorClip(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  if (value) {
    ClipApplicationCursor();
  } else {
    ReleaseApplicationCursor();
  }
}

// OFFSET: 0x006C5DF0
// FUNCTION: fn_06369
void ApplyServiceOptionAskOnDisable(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value == g_serviceOptions.Get(TT_PETINFO_ALERT_ONOFF)) {
    return;
  }

  if (!value &&
      g_windowMgr.Confirm(LookupMessage(MSI_PETINFO_ALERT), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0) == ID_NO) {
    g_serviceOptions.Set(TT_PETINFO_ALERT_ONOFF, 1);
    g_windowMgr.RefreshGameSettingOption(TT_PETINFO_ALERT_ONOFF);
    return;
  }

  g_session.SendClientOption(value);
}

// OFFSET: 0x006C5FC0
// FUNCTION: fn_06371
void ApplyServiceOptionWindow159(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  if (UIWindow* window = g_windowMgr.EnsureWindow(WID_QUIKSLOTWND)) {
    window->Show(value);
  }
}

// OFFSET: 0x006C60F0
// FUNCTION: fn_06375
void ApplyServiceOptionWindow190(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  if (UIWindow* window = g_windowMgr.LookupWindow(WID_NCASH_CALLWND)) {
    window->Show(value);
  }
}

// OFFSET: 0x006C6150
// FUNCTION: fn_06376
void ApplyServiceOptionWindow267(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  if (UIWindow* window = g_windowMgr.LookupWindow(WID_MILEAGEWND)) {
    window->Show(value);
  }
}

// OFFSET: 0x006C61B0
// FUNCTION: fn_06377
void ApplyServiceOptionWindows189(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  g_windowMgr.SetWindows189Visible(value);
}

// OFFSET: 0x006C6200
// FUNCTION: fn_06378
void ApplyServiceOptionNotifyWindow(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  if (UIWindow* window = static_cast<UIWindow*>(g_windowMgr.minimapZoomWnd)) {
    window->SendMsg(nullptr, UM_COMMAND, ID_REFRESH_MINIMAP_BUTTONS, 0, 0, 0);
  }
}

// OFFSET: 0x006C6260
// FUNCTION: fn_06379
void ApplyServiceOptionWindow268(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  if (UIWindow* window = g_windowMgr.LookupWindow(WID_OPENROULLETTEWND)) {
    window->Show(value);
  }
}

// OFFSET: 0x006C6300
// FUNCTION: fn_06380
void ApplyServiceOptionHideWindow(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  CGameMode* mode = g_modeMgr.GetGameMode();

  if (mode && mode->statusIconTooltip && !g_serviceOptions.Get(id)) {
    mode->statusIconTooltip->Show(WINDOW_HIDDEN);
  }
}

// OFFSET: 0x006C6380
// FUNCTION: fn_06381
void EnableWhisperBlock() {
  g_whisperBlockMgr->Clear();
  WhisperBlockPacket packet;
  packet.id = ID_CZ_SETTING_WHISPER_STATE;
  packet.enabled = 1;
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
}

// OFFSET: 0x006C63D0
// FUNCTION: fn_06382
void DisableWhisperBlock() {
  WhisperBlockPacket packet;
  packet.id = ID_CZ_SETTING_WHISPER_STATE;
  packet.enabled = 0;
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
}

// OFFSET: 0x006C6410
// FUNCTION: fn_06383
void SendWhisperBlockPacket() {
  ServiceOptionPacket packet;
  packet.id = ID_CZ_REQ_WHISPER_LIST;
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
}

// OFFSET: 0x006C6450
// FUNCTION: fn_06384
void ApplyServiceOptionAndSnap(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  g_windowMgr.UpdateSnapRectangles();
}

// OFFSET: 0x006C5A80
// FUNCTION: fn_06363
void ApplyServiceOptionWeatherFlag(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  g_weatherEffect.enabled = value ^ 1;
}

// OFFSET: 0x006C5AD0
// FUNCTION: fn_06364
void ApplyServiceOptionWindow27() {
  if (g_windowMgr.merchantItemMyShopWnd != 0) {
    g_windowMgr.Confirm(LookupMessage(MSI_CANT_OPEN_STORE_WHILE_CHAT), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
    return;
  }

  if (g_windowMgr.merchantShopMakeWnd != 0) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    if (mode) {
      mode->SendMsg(MM_REQ_OPENSTORE, 0, 0, 0, 0);
    }
    return;
  }

  g_windowMgr.EnsureWindow(WID_CHATROOMMAKEWND);
}

// GLOBAL: gl_24912
template <>
CGameSettingsMgr* Singleton<CGameSettingsMgr>::s_instance = nullptr;

// OFFSET: 0x006C45F0
// FUNCTION: fn_06356
void ApplyServiceOptionJitterScale(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  if (value) {
    g_serviceOptionJitterScale = 480.0f;
  } else {
    g_serviceOptionJitterScale = 400.0f;
  }
}

// OFFSET: 0x006C45D0
// FUNCTION: fn_45463
void RequestModeAction48() {
  if (CGameMode* mode = g_modeMgr.GetGameMode()) {
    mode->SendMsg(MM_REQ_EXIT_ROOM, 0, 0, 0, 0);
  }
}

// OFFSET: 0x006C5A10
// FUNCTION: fn_06362
void ApplyItemWndServiceOption(TALKTYPE id, bool value, bool notify, MSGSTRINGID enabledMessage, MSGSTRINGID disabledMessage) {
  if (value != g_serviceOptions.Get(id)) {
    g_serviceOptions.Set(id, value);
    if (notify) {
      NotifyServiceOption(value, enabledMessage, disabledMessage, 0x64FFFF);
    }
  }

  if (g_windowMgr.itemWnd) {
    g_windowMgr.itemWnd->RefreshOptionBox();
  }
}

// OFFSET: 0x006C5A60
// FUNCTION: fn_45464
void RequestModeAction61() {
  if (CGameMode* mode = g_modeMgr.GetGameMode()) {
    mode->SendMsg(MM_REQ_LEAVE_GROUP, 0, 0, 0, 0);
  }
}

// OFFSET: 0x006C6020
// FUNCTION: fn_45465
void NotifyGameModeOptionFirst() {
  if (CGameMode* mode = g_modeMgr.GetGameMode()) {
    mode->SendMsg(MM_REQ_RANKING, RANKING_POINT_ALCHEMIST, 0, 0, 0);
  }
}

// OFFSET: 0x006C62C0
// FUNCTION: fn_45462
void RequestPlayerAction31() {
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (CPlayer* player = mode->scene->player) {
    player->SendMsg(nullptr, AM_REQ_SIT, 0, 0, 0, 0, 0, 0);
  }
}

// OFFSET: 0x006C5B40
// FUNCTION: fn_06365
void ShowPlayerLocation() {
  CGameMode* mode = g_modeMgr.GetGameMode();
  if (!mode) {
    return;
  }

  const auto* player = static_cast<const CRenderObject*>(mode->scene->player);
  if (!player) {
    return;
  }

  const float z = player->placement.position.z;
  int column = 0;
  int row = 0;
  mode->WorldCell(player->placement.position.x, z, column, row);

  std::string name = mode->MapName();
  if (name.size() > 4) {
    name.resize(name.size() - 4);
  }

  const std::string text = std::format("{}({}) : {}, {}", g_session.GetMapDisplayName(mode->MapName().c_str()), name.c_str(), column, row);
  g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
  g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(text.c_str()), 0x64FFFF, 0, 0, 0);
  if (g_serviceType != ServiceGermany) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY2, reinterpret_cast<std::intptr_t>(text.c_str()), 0x64FFFF, 0, 0, 0);
  }
}

// OFFSET: 0x006C4950
// FUNCTION: fn_06361
void CGameSettingsMgr::Init_Func() {
  this->actions[0x6B] = &ApplyServiceOptionActorRefresh;
  this->actions[0x6A] = &ApplyServiceOptionWithNotice;
  this->actions[0x08] = &ApplyServiceOptionXmasWeather;
  this->actions[0x77] = &ApplyServiceOptionWeatherFlag;
  this->actions[0x3C] = &ApplyServiceOptionMapFog;
  this->actions[0xF1] = &ApplyServiceOptionJitterScale;
  this->actions[0x10F] = &ApplyServiceOptionCursorClip;
  this->actions[0x10E] = &ApplyServiceOptionWindow159;
  this->actions[0x108] = &ApplyItemWndServiceOption;
  this->actions[0x128] = &ApplyServiceOptionAskOnDisable;
  this->actions[0x6C] = &ApplyServiceOptionFlags;
  this->actions[0x8D] = &ApplyServiceOptionAndSnap;
  this->actions[0xC9] = &ApplyServiceOptionHideWindow;
  this->actions[0xDA] = &ApplyServiceOptionWindow190;
  this->actions[0xDB] = &ApplyServiceOptionWindow267;
  this->actions[0xDC] = &ApplyServiceOptionWindow268;
  this->actions[0xDF] = &ApplyServiceOptionNotifyWindow;
  this->actions[0xE5] = &ApplyServiceOptionSessionFlag;
  this->actions[0xE7] = &SendConfigServiceOption;
  this->actions[0xFA] = &ApplyServiceOptionWindows189;

  this->functions[0xEF] = &SendServiceOptionPacket;
  this->functions[0x97] = &GreetFriends;
  this->functions[0x0E] = &ShowHelpMessages;
  this->functions[0x16] = &RequestPlayerAction31;
  this->functions[0x17] = &ApplyServiceOptionWindow27;
  this->functions[0x18] = &RequestModeAction48;
  this->functions[0x1B] = &RequestModeAction61;
  this->functions[0x09] = &ShowPlayerLocation;
  this->functions[0x2B] = &NotifyGameModeMenu;
  this->functions[0x33] = &SaveChatToFile;
  this->functions[0x6E] = &ToggleSitStand;
  this->functions[0x6F] = []() { RotatePlayerDirection(false); };
  this->functions[0x70] = []() { RotatePlayerDirection(true); };
  this->functions[0x0F] = &SendWhisperBlockPacket;
  this->functions[0x11] = &EnableWhisperBlock;
  this->functions[0x10] = &DisableWhisperBlock;
  this->functions[0x92] = &NotifyGameModeOption;
  this->functions[0x93] = NotifyGameModeOptionFirst;
  this->functions[0x98] = NotifyGameModeOptionAlt;
}
