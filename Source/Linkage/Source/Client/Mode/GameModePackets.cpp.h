#pragma once

#include <vector>

#include "UI/Window/WindowId.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Actors/ActorEnums.h"
#include "Contents/CombatTypes.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Contents/Items/ItemType.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/Skills/SkillUnitId.h"
#include "Network/Packets/NoticeEnums.h"
#include "Network/Packets/PacketId.h"
#include "Resource/MSGSTRINGID.h"
#include "UI/Chat/UINewChatWnd.h"
#include "Resource/World/TerrainResource.h"
#include "Client/Application/Launcher.h"
#include "File/ShortcutFilename.h"
#include "Client/Input/InputCharset.h"
#include "Client/Mode/CGameMode.h"
#include "UI/Macro/UIMacroDetectorWnd.h"
#include "UI/Macro/UIMacroBlackListCheckWnd.h"
#include "UI/Items/UILapineScrollBar.h"
#include "UI/Macro/UICaptchaPreviewWnd.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Replay/Replay.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/MousePointer.h"
#include "Contents/Guild/GuildInfo.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Actors/Skill.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Effects/Skills/MonsterSkillEffects.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemNaming.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Rodex/RodexMailStore.h"
#include "Contents/Events/RouletteMgr.h"
#include "Contents/World/World.h"
#include "Contents/Camera/Camera.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Render/RenderSystemBase.h"
#include "Render/Renderer.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Resource/ResourceMgr.h"
#include "Network/TextEncoding.h"
#include "Contents/Events/SpecialPopupMgr.h"
#include "UI/Text/TextMarkup.h"
#include "UI/Items/UIItemStoreWnd.h"
#include "UI/Items/UIItemRepairWnd.h"
#include "UI/Text/UIStaticText.h"
#include "UI/Cooldowns/CooldownOwner.h"
#include "UI/Gauges/UIBarGraph.h"
#include "UI/Text/UIBroadcastBalloon.h"
#include "UI/Status/UIHomunInfoWnd.h"
#include "Contents/Sound/SoundMgr.h"
#include "UI/Status/UIStatusWnd.h"
#include "UI/Status/UIBasicInfoWnd.h"
#include "UI/Shop/UIMerchantItemMyShopWnd.h"
#include "UI/Shop/UIMerchantShopMakeWnd.h"
#include "UI/Shop/UIMerchantItemShopWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Items/UIRefiningWnd.h"
#include "UI/Dialogs/UIWaitWnd.h"
#include "Utility/Math/Vector3d.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/StringUtil.h"
#include "Contents/Guild/GuildMgr.h"
#include "Contents/Items/EnchantMgr.h"
#include "Contents/Items/ItemReformMgr.h"
#include "Contents/Repute/ReputeMgr.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/Items/BarterMarketItemMgr.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Schedule/CheckGDISchedule.h"
#include "Contents/Schedule/EmotionSchedule.h"
#include "Contents/Schedule/TimeScheduler.h"
#include "Contents/Messenger/WhisperBlockMgr.h"
#include "UI/Navigation/NavigationLink.h"
#include "UI/Text/TextWrapping.h"
#include "UI/Text/UITextViewer.h"
#include "Utility/Cipher/XorBytes.h"
#include <algorithm>
#include <set>
#include <direct.h>
#include <io.h>
#include <timeapi.h>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include <xtimec.h>
#include "Contents/Monster/ChampionMonsterMgr.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Skills/GraffiSkill.h"
#include "UI/Party/UIRequestJoinPartyMgr.h"
#include "Contents/RuneSystem/RuneSystem.h"
#include "Contents/Tables/SimpleStringMgr.h"
#include "Contents/Party/PartyJoinResult.h"
#include "Security/NProtectGameGuardMgr.h"
#include "Contents/EntryQueue/EntryQueueMgr.h"
#include "UI/Buttons/UIBalloonOpenBtn.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Client/Application/ErrorDialog.h"
#include "UI/Items/UIItemCollectionWnd.h"
#include "Contents/Map/MapPropertyMgr.h"
#include <ctime>
#include "UI/Chat/UIChatRoomWnd.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "Contents/Clan/ClanInfo.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Utility/Text/LanguageCharset.h"
#include "UI/Edit/UIEditCtrl.h"
#include "Client/Mode/CLoginMode.h"
#include "Contents/Jobs/JobInheritance.h"
#include "UI/Items/UIParaItemShopWnd.h"
#include "Script/LuaScript.h"
#include "Contents/Actors/Item.h"
#include "Contents/ClientState.h"
#include "Contents/Items/ClientItemLists.h"
#include "Contents/Sound/SoundMaker.h"
#include "Contents/Pet/PetEvolutionMgr.h"
#include "UI/Status/UIPetInfoWnd.h"
#include "UI/Items/UIItemIdentifyWnd.h"
#include "UI/Chat/UIChatRoomTitle.h"
#include "Network/Packets/ActorNamePacket.h"
#include "UI/Guild/UIGuild_Storage_Log.h"
#include "Contents/Actors/GroundScope.h"
#include "Contents/Ground/TerrainHeight.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "Contents/Messenger/MessengerWindows.h"
#include "UI/Dialogs/UISayDialogWnd.h"
#include "UI/Guild/UIGuildWnd.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "UI/Items/UIEquipWnd.h"
#include "UI/Items/UIItemWnd.h"
#include "UI/Navigation/UIMemorialDunWnd.h"
#include "UI/Party/UIPartySettingWnd.h"
#include "UI/Quest/UIQuestDisplay.h"
#include "UI/Replay/UIReplayControlWnd.h"
#include "UI/Replay/UIReplayRECControlWnd.h"
#include "UI/Shop/UIMerchantItemPurchaseWnd.h"
#include "UI/Shop/UIMerchantItemWnd.h"
#include "UI/Shop/UIMerchantMirrorItemWnd.h"
#include "UI/Skill/UISkillListWnd.h"
#include "UI/Status/UIPetTamingDeceiveWnd.h"
#include <new>

extern template std::vector<int>::vector(const std::vector<int>&);
extern template std::vector<const char*>::vector(const std::vector<const char*>&);

template __declspec(noinline) decltype(auto) std::list<BroadcastBalloonLine>::emplace_back<std::string&, const int&>(std::string&, const int&);
// OFFSET: 0x00D01210
// FUNCTION: fn_21524
template __declspec(noinline) std::list<BroadcastBalloonLine>::_Nodeptr std::list<BroadcastBalloonLine>::_Emplace<const char*, std::uint32_t&>(const std::list<BroadcastBalloonLine>::_Nodeptr, const char*&&, std::uint32_t&);
template __declspec(noinline) void std::list<CSkillInfo>::clear() noexcept;
template void std::list<BarterMarketItem>::push_back(const BarterMarketItem&);
template bool std::operator==<char, std::char_traits<char>, std::allocator<char>>(const std::string&, const std::string&) noexcept;
// OFFSET: 0x00D01A90
// FUNCTION: fn_21529
template std::vector<SkillListEntry>::pointer std::vector<SkillListEntry>::_Emplace_reallocate<const SkillListEntry&>(const pointer, const SkillListEntry&);
template <>
// OFFSET: 0x00D05150
// FUNCTION: fn_21562
constexpr std::vector<SkillListEntry>::~vector() noexcept {
  this->_Tidy();
}
