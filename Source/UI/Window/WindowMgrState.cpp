#include "Script/LuaScript.h"
#include "Client/Mode/ModeMessage.h"
#include "Render/Drawing/BitmapDrawing.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Contents/Hotkeys/InterfaceHotkey.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/CLoginMode.h"
#include "Client/Mode/ModeDragState.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Application/Registry.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Client/Session/SessionOptionId.h"
#include "Contents/Actors/MercenaryAI.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Messenger/MessengerMember.h"
#include "Contents/Messenger/MessengerWindows.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/UserData/NormalItemSlots.h"
#include "Contents/World/World.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Renderer.h"
#include "Render/Textures/Surface.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "UI/Login/UIEmailAddressWnd.h"
#include "UI/Navigation/UIMemorialDunWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "Contents/Configuration/GameSettingsMgr.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Buttons/UIRadioButton.h"
#include "UI/GameSettings/GameSettingsUI.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Party/UIMiniPartyWnd.h"
#include "UI/Party/MiniPartyWndAreaMgr.h"
#include "UI/Dialogs/UIMessageBox.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Events/UIRoulletteWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Dialogs/UIChooseWnd.h"
#include "UI/Dialogs/UISayDialogWnd.h"
#include "UI/Guild/UIGuildWnd.h"
#include "UI/Items/UIMakeTargetListWnd.h"
#include "UI/Lists/UIComboBoxWnd.h"
#include "UI/Login/UIPasswordWnd.h"
#include "UI/Navigation/UIChooseWarpWnd.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <new>
#include <windows.h>

// OFFSET: 0x00A91EA0
// FUNCTION: fn_51153
bool UIWindowMgr::IsWindowHotkey() {
  bool behavior = false;
  g_session.m_hotkeyScript->Call("IsBeHaviorOfWindow", "d>b", this->GetHotkeyBehavior(), &behavior);
  return behavior;
}
