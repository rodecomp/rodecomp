#pragma once

#include <list>

template <>
// OFFSET: 0x006573A0
// FUNCTION: fn_49397
inline std::list<unsigned long>::~list() noexcept {
  this->_Tidy();
}

#include <vector>
template __declspec(noinline) std::vector<unsigned int>::vector(const std::vector<unsigned int>&);
template __declspec(noinline) void std::vector<unsigned int>::_Change_array(unsigned int* const, const std::size_t, const std::size_t);

#include "Client/Application/Launcher.h"
#include "Utility/Cipher/EncryptedName.h"
#include "Utility/Cipher/XorBytes.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Client/Stove/StoveMgr.h"
#include "Contents/AdventureGuide/AdventureGuideMgr.h"
#include "Contents/Async/AsyncWorkMgr.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Monster/ChampionMonsterMgr.h"
#include "Contents/Clan/ClanInfo.h"
#include "Contents/Configuration/ConfigMgr.h"
#include "Contents/Configuration/GameSettingsMgr.h"
#include "Contents/Effects/EffectResourceSwitcher.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/EffectMemoryMgr.h"
#include "Contents/Emblems/EmblemDataMgr.h"
#include "Contents/Items/EnchantMgr.h"
#include "Contents/EntryQueue/EntryQueueMgr.h"
#include "Contents/Actors/Resources/EquipmentResourceMgr.h"
#include "Contents/Guild/GuildMgr.h"
#include "Contents/Items/ItemDBToIDMgr.h"
#include "Contents/Items/ItemReformMgr.h"
#include "Contents/Items/NeoPackageItemMgr.h"
#include "Contents/Items/SelectPackageItemMgr.h"
#include "Contents/Items/JobCodeForItem.h"
#include "Contents/Map/MapPropertyMgr.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"
#include "Contents/Messenger/WhisperBlockMgr.h"
#include "Contents/Party/AdventurerAgencyMgr.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/Repute/ReputeMgr.h"
#include "Contents/Rodex/RodexMailStore.h"
#include "Contents/Events/RouletteMgr.h"
#include "Contents/Schedule/TimeScheduler.h"
#include "Contents/SignBoard/SignBoard.h"
#include "Contents/Tables/SimpleStringMgr.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Map/TownInfoMgr.h"
#include "Contents/UserData/AccountLinkedUserDataMgr.h"
#include "Contents/UserData/CharacterLinkedUserDataMgr.h"
#include "Network/Http/CURLMgr.h"
#include "Security/NProtectGameGuardMgr.h"
#include "Security/ProcessSecurity.h"
#include "Security/ReassemblyPacketMgr.h"
#include "Security/ThemidaMgr.h"
#include "UI/Cooldowns/CooldownOwner.h"
#include "UI/Party/UIRequestJoinPartyMgr.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Window/UIRegisterMgr.h"
#include "UI/Window/UIWindowMgr.h"
#include "Utility/Async/NMessageMgr.h"
#include "Utility/Hash/GGHashMgr.h"
#include "Archive/GPakUpdate.h"
#include "Archive/PakRegistry.h"
#include "Client/Application/ApplicationWindow.h"
#include "Client/Application/ErrorDialog.h"
#include "Client/Application/UnhandledExceptionHandler.h"
#include "Client/Input/InputCharset.h"
#include "Client/Mode/CLoginMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Client/Application/Timer.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Map/MapInfoMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Skin/SkinMgr.h"
#include "Contents/Sound/SoundConfiguration.h"
#include "Contents/Sound/SoundMgr.h"
#include "Network/Connection/Connection.h"
#include "Network/Connection/ConnectionRuntime.h"
#include "Render/Device/DisplayMode.h"
#include "Render/DX7/RenderSystemDX7.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Renderer.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/Audio/BinkRuntime.h"
#include "Resource/Models/GrannyModelResource.h"
#include "Resource/ResourceMgr.h"
#include "UI/GameSettings/GameSettingsUI.h"
#include "Utility/Math/AffineMatrix.h"
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <float.h>
#include <imm.h>
#include <array>
#include <io.h>
#include <new>
#include <objbase.h>
#include <regex>
#include <string>
#include <windows.h>
#include <shellapi.h>
#include <sys/stat.h>
#include <timeapi.h>
#include <utility>
#include "Resource/MSGSTRINGID.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"

using ThreadIdIterator = std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<DWORD>>, std::_Iterator_base0>;
template __forceinline void std::fill(ThreadIdIterator* const, ThreadIdIterator* const, const ThreadIdIterator&);
template __declspec(noinline) bool std::_Traits_equal<std::char_traits<char>>(const char* const, const std::size_t, const char* const, const std::size_t) noexcept;

template NEO_PACKAGEITEM::CNeoPackageItemMgr* Singleton<NEO_PACKAGEITEM::CNeoPackageItemMgr>::GetInstance();
template NEO_PACKAGEITEM::CPaidPackageItemMgr* Singleton<NEO_PACKAGEITEM::CPaidPackageItemMgr>::GetInstance();
extern template CSelectPackageItemMgr* Singleton<CSelectPackageItemMgr>::GetInstance();
extern template CEnchantMgr* Singleton<CEnchantMgr>::GetInstance();

// OFFSET: 0x004F83E0
// FUNCTION: fn_52558
template bool std::_Matcher<std::string::const_iterator, char, std::regex_traits<char>, std::string::const_iterator>::_Match_pat(std::_Node_base*);

#include <functional>

// OFFSET: 0x005AFE80
// FUNCTION: fn_52509
template std::function<CEfstAction*()>::~function() noexcept;

// OFFSET: 0x005AFEE0
// FUNCTION: fn_52504
template std::function<CSkillAction*()>::~function() noexcept;

// OFFSET: 0x005AFF40
// FUNCTION: fn_52516
template std::function<CSkillObjectAction*()>::~function() noexcept;
