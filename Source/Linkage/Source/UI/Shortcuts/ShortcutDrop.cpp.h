#pragma once

#include "UI/Skill/UINewSkillListWnd.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Dialogs/UIMessageBoxAutoreturn.h"
#include "UI/Dialogs/UIMessageBox.h"
#include "Client/Session/SessionOptionId.h"
#include "Client/Mode/CLoginMode.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Application/ApplicationWindow.h"

#include "Contents/Items/ItemType.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/ModeDragState.h"
#include "Client/Mode/ModeEvents.h"
#include "Client/Session/Session.h"
#include "Contents/Skills/ClientSkills.h"
#include "UI/Shortcuts/ShortcutDropPredicates.h"
#include "UI/Shortcuts/UIQuickSlotWnd.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "UI/Window/UIWindow.h"
#include <algorithm>
#include <cstdlib>
#include <windows.h>
#include <timeapi.h>

template __declspec(noinline) std::_Tree_find_result<std::map<int, std::int64_t>::_Mybase::_Nodeptr> std::map<int, std::int64_t>::_Mybase::_Find_lower_bound<int>(const int&) const;
template std::list<ShortcutCooldownRecord>::iterator std::find_if<std::list<ShortcutCooldownRecord>::iterator, CooldownIdMatches>(std::list<ShortcutCooldownRecord>::iterator, std::list<ShortcutCooldownRecord>::iterator, CooldownIdMatches);
template __declspec(noinline) std::list<ShortcutCooldownRecord>::iterator std::find<std::list<ShortcutCooldownRecord>::iterator, int>(std::list<ShortcutCooldownRecord>::iterator, std::list<ShortcutCooldownRecord>::iterator, const int&);
template __declspec(noinline) std::list<CooldownState>::iterator std::find_if<std::list<CooldownState>::iterator, SlotMatches>(std::list<CooldownState>::iterator, std::list<CooldownState>::iterator, SlotMatches);
extern template std::list<CooldownState>::iterator std::list<CooldownState>::erase(std::list<CooldownState>::const_iterator) noexcept;

