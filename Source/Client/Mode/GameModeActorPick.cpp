#include "Contents/Actors/ActorEnums.h"
#include "Render/Projection/RenderProjection.h"
#include "Client/Mode/GameModeResultEnums.h"
#include "Client/Mode/ModeDragState.h"
#include "Contents/Ground/TerrainHeight.h"
#include "Network/Packets/NoticeEnums.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "UI/Window/WindowId.h"
#include "UI/Window/ReplayChunkTag.h"
#include "Network/Packets/ActorNamePacket.h"
#include "Network/Packets/UiOpenPacket.h"
#include "Client/Mode/CGameMode.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "Client/Mode/GameModeEnums.h"
#include "Contents/Items/ItemId.h"
#include "Contents/Items/ItemType.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/Skills/SkillUnitId.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Mode/CLoginMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Replay/Replay.h"
#include "Client/Input/InputCharset.h"
#include "Client/Session/MemorialDungeonState.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/GameActor.h"
#include "Contents/Actors/Npc.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Effects/Core/DummyEffectLauncher.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Effects/Skills/SkillEffects.h"
#include "Contents/Effects/Core/RagEffect.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/Jobs/JobInheritance.h"
#include "Contents/Guild/GuildInfo.h"
#include "Contents/Guild/GuildMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/MousePointer.h"
#include "Contents/Actors/RenderObject.h"
#include "Contents/Items/ItemInfo.h"
#include "Contents/Items/ItemDescriptionCopy.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "Contents/Effects/Particles/Particle.h"
#include "Contents/Skills/ClientSkills.h"
#include "Contents/Skills/SkillInfo.h"
#include "Contents/Sound/SoundMgr.h"
#include "Contents/World/World.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketLengths.h"
#include "Network/Packets/PacketId.h"
#include "Network/Packets/UseSkillPacket.h"
#include "Render/Renderer.h"
#include "Resource/World/TerrainResource.h"
#include "Script/LuaScript.h"
#include "UI/Text/UIBroadcastBalloon.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Edit/UIEditCtrl.h"
#include "Contents/Actors/GrannyGameActor.h"
#include "Utility/Text/FormatString.h"
#include "Utility/Text/TextTokens.h"
#include "Client/Application/Launcher.h"
#include "UI/Navigation/NavigationLink.h"
#include "Contents/Quest/RenewQuestMgr.h"
#include "Contents/Party/AdventurerAgencyMgr.h"
#include "Contents/Skills/AutomaticSkills.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "Contents/Map/MapInfoMgr.h"
#include <timeapi.h>
#include "File/File.h"
#include "Client/Stove/StoveMgr.h"
#include "Contents/Events/ShowRankingScheduler.h"
#include "Render/Primitives/TextureQuad.h"
#include "UI/Cooldowns/CooldownOwner.h"
#include "Utility/Text/HexString.h"
#include "Client/Application/Timer.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Messenger/WhisperBlockMgr.h"
#include "Contents/Tables/ForbiddenWords.h"
#include "Contents/Items/BarterMarketItemMgr.h"
#include "Client/Input/Language.h"
#include "UI/Chat/UIChatRoomMakeWnd.h"
#include "UI/Gauges/UIPcGage.h"
#include "Render/Projection/ScreenGeometry.h"
#include "UI/Shop/UIMerchantShopMakeWnd.h"
#include "UI/Items/UIRefiningWnd.h"
#include "UI/Items/UIGradeEnchantWnd.h"
#include "UI/Items/UISwapEquipmentWnd.h"
#include "UI/Monster/UIMonsterInfoWnd.h"
#include "Contents/Clan/ClanInfo.h"
#include "Contents/Actors/ActorStateFlags.h"
#include "Contents/Actors/MercenaryAI.h"
#include "Contents/Items/SelectPackageItemMgr.h"
#include "Contents/Jobs/JobNames.h"
#include "Contents/Navigation/NavigationManager.h"
#include "UI/Guild/UIGuildWnd.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Contents/Tables/SimpleStringMgr.h"
#include "File/ShortcutFilename.h"
#include "UI/Dialogs/UICntWnd.h"
#include "UI/Dialogs/UINormalMB.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fmt/core.h>
#include <mbstring.h>
#include <new>
#include "Client/Application/ApplicationWindow.h"
#include "UI/Login/UINewSelectCharWnd.h"
#include "Network/TextEncoding.h"
#include "Resource/MSGSTRINGID.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/CryptName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "UI/Chat/UIChatRoomWnd.h"
#include "UI/Dialogs/UIChooseWnd.h"
#include "UI/Login/UIPasswordWnd.h"
#include "UI/Navigation/UIMiniMapWnd.h"
#include "UI/Replay/UIReplayControlWnd.h"
#include "UI/Replay/UIReplayRECControlWnd.h"
#include "Contents/Schedule/Schedule.h"
#include "UI/Text/UINameBalloonText.h"
#include "UI/Text/UITransBalloonText.h"
#include "Contents/Messenger/ClientMessenger.h"
#include "Contents/Messenger/EquipmentPropertiesMgr.h"
#include "Contents/Actors/ActorPickNode.h"
#include "Client/Application/Registry.h"
#include "Contents/Schedule/CheckGDISchedule.h"
#include "Contents/Schedule/TimeScheduler.h"
#include "Render/Textures/TextureCache.h"
#include "Security/ReassemblyPacketMgr.h"
#include "UI/Dialogs/UIWaitWnd.h"
#include <chrono>
#include <winsock2.h>
#include "UI/Dialogs/UIWordDisplayWnd.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/RenderSystemBase.h"
#include "Resource/ResourceMgr.h"
#include "Security/NProtectGameGuardMgr.h"
#include "Utility/Cipher/XorBytes.h"
#include "Client/Input/Mouse.h"
#include "Contents/Actors/Skill.h"
#include "Contents/Actors/Item.h"
#include "UI/Chat/UIChatRoomTitle.h"
#include "UI/Shop/UIMerchantShopTitle.h"
#include "UI/Text/UIStaticText.h"
#include "Contents/Items/ItemNaming.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "UI/Navigation/UINavigationWnd.h"
#include "Contents/Effects/Core/EffectActor.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Contents/SignBoard/SignBoard.h"
#include "Contents/Sound/SoundMaker.h"
#include "Contents/Movement/TerrainPathSearch.h"
#include "Contents/UserData/AccountLinkedUserDataMgr.h"
#include "Network/Packets/GameTickPacket.h"
#include "UI/Buttons/UITextButton.h"
#include "UI/Macro/UIMacroUserInfoWnd.h"
#include "UI/Layout/SnapMgr.h"
#include "UI/CashShop/UIMileageWnd.h"
#include "UI/Window/UIWindowFactory.h"
#include <list>
#include <windows.h>
#include "Contents/World/WorldModelView.h"
#include "Contents/World/WorldTerrainPicking.h"
#include "UI/Dialogs/UIMenuWnd.h"
#include "UI/Window/InputFocus.h"
#include "Client/Application/ApplicationMessages.h"
#include "Client/Mode/ModeFade.h"
#include "Contents/Actors/ActorNameCard.h"
#include "Contents/Async/AsyncWorkMgr.h"
#include "Contents/Emblems/EmblemDataMgr.h"
#include "Client/Stove/StovePCSDK.h"
#include "Utility/Hash/GGHashMgr.h"
#include "Contents/Actors/GroundScope.h"
#include "Resource/Sprites/ActionResource.h"
#include "Resource/Sprites/SpriteResource.h"
#include "Client/Browser/WebBrowser.h"
#include "Contents/Configuration/GameSettingsMgr.h"
#include <direct.h>
#include <format>
#include <io.h>

#pragma pack(push, 1)
struct ContactNpcPacket {
  /* 0000 */ std::int16_t packetType;
  /* 0002 */ std::uint32_t npcId;
  /* 0006 */ unsigned char type;
};
#pragma pack(pop)

// INLINED
static int ScreenCenterX(int x) {
  return (g_renderer->viewport.width - 640) / 2 + x;
}

// INLINED
static int ScreenRatioY(int y) {
  return g_renderer->viewport.height * y / 480;
}

// OFFSET: 0x00CE18A0
// FUNCTION: fn_21332
void CGameMode::ProcessActorClick(int& handled, ActorPickInfo* pick, CGameActor* actor) {
  const unsigned char selfTargetOption = g_serviceOptions.Get(TT_NOSHIFT_ON_OFF);
  const unsigned char forceOption = g_serviceOptions.Get(TT_NOCTRL_ON_OFF);
  const BOOL skillHanging = this->skillUseType == SUT_TO_CHARACTER || this->skillUseType == SUT_TO_ALL;
  const BOOL shiftHeld = HIBYTE(GetAsyncKeyState(VK_SHIFT));
  int attack = !shiftHeld;
  BOOL isGoodSkill = FALSE;
  if (skillHanging) {
    isGoodSkill = IsSupportSkill(this->skillId);
  }
  if (isGoodSkill) {
    attack = shiftHeld;
  }

  if (skillHanging) {
    this->SetCursorAction(CURSOR_ACTION_SKILL_TARGET);
  } else if (actor->objectType == NPC_PET_TYPE) {
    this->SetCursorAction(CURSOR_ACTION_DEFAULT);
  } else if (g_session.GetMapProperty08() != 0) {
    if (g_session.IsLocalPlayerAid(actor->GetGdid())) {
      attack = 0;
      this->SetCursorAction(CURSOR_ACTION_DEFAULT);
    }
  } else if (this->scene->isSiegeMode != 0) {
    if (g_session.IsLocalPlayerAid(actor->GetGdid())) {
      attack = 0;
      this->SetCursorAction(CURSOR_ACTION_DEFAULT);
    }
  } else {
    this->SetCursorAction(CURSOR_ACTION_ATTACK);
  }

  handled = MOUSE_INPUT_HANDLED;
  if (selfTargetOption) {
    attack = 1;
  }

  const std::uint32_t& homunAid = g_session.m_homunAid;
  const std::uint32_t& mercenaryAid = g_session.m_mercenaryAid;
  if (g_session.homunAlive != 0) {
    if (g_mouse.buttons[1] == 1 && HIBYTE(GetAsyncKeyState(VK_MENU))) {
      if (HIBYTE(GetAsyncKeyState(VK_SHIFT))) {
        CGameActor* homun = this->scene->GetGameActorByAID(homunAid);
        if (homun && homun->HasActiveHomunculusAI()) {
          AiMessage message = {};
          message.type = ATTACK_OBJECT_CMD;
          message.target = actor->render.accountId;
          homun->SetResMsg2AI(&message, 0);
        }
      } else if (g_session.attackHomunEnemy != 0 && g_session.homunEnemyGid == actor->render.accountId) {
        CGameActor* homun = this->scene->GetGameActorByAID(homunAid);
        if (homun && homun->HasActiveHomunculusAI()) {
          AiMessage message = {};
          message.type = ATTACK_OBJECT_CMD;
          message.target = g_session.homunEnemyGid;
          homun->SetMsg2AI(&message, 0);
        }
        g_session.attackHomunEnemy = 0;
      } else {
        this->SetCursorAction(CURSOR_ACTION_SKILL_TARGET);
        g_session.homunEnemyGid = actor->render.accountId;
        g_session.homunEnemyX = 0;
        g_session.homunEnemyY = 0;
        g_session.moveHomunEnemy = 0;
        g_session.attackHomunEnemy = 1;
      }
      g_session.selectHomunEnemy = 1;
    }

    if (g_session.homunAlive != 0 && g_mouse.buttons[0] == 1 && g_session.IsHomunculusSkill(this->skillId)) {
      CGameActor* homun = this->scene->GetGameActorByAID(homunAid);
      if (homun && homun->homunAI && homun->homunAI->state) {
        AiMessage message = {};
        message.type = SKILL_OBJECT_CMD;
        message.level = this->skillUseLevel;
        message.skill = this->skillId;
        message.target = actor->render.accountId;
        homun->SetMsg2AI(&message, 0);
      }
      return;
    }
  }

  if (g_session.mercenaryAlive != 0 && g_mouse.buttons[0] == 1 && HIBYTE(GetAsyncKeyState(VK_MENU))) {
    if (HIBYTE(GetAsyncKeyState(VK_SHIFT))) {
      CGameActor* mercenary = this->scene->GetGameActorByAID(mercenaryAid);
      if (mercenary && mercenary->HasActiveMercenaryAI()) {
        AiMessage message = {};
        message.type = ATTACK_OBJECT_CMD;
        message.target = actor->render.accountId;
        mercenary->SetResMsg2AI(&message, 1);
      }
    } else if (g_session.attackMercenaryEnemy != 0 && g_session.mercenaryEnemyGid == actor->render.accountId) {
      CGameActor* mercenary = this->scene->GetGameActorByAID(mercenaryAid);
      if (mercenary && mercenary->HasActiveMercenaryAI()) {
        AiMessage message = {};
        message.type = ATTACK_OBJECT_CMD;
        message.target = g_session.mercenaryEnemyGid;
        mercenary->SetMsg2AI(&message, 1);
      }
      g_session.attackMercenaryEnemy = 0;
    } else {
      this->SetCursorAction(CURSOR_ACTION_SKILL_TARGET);
      g_session.mercenaryEnemyGid = actor->render.accountId;
      g_session.mercenaryEnemyX = 0;
      g_session.mercenaryEnemyY = 0;
      g_session.moveMercenaryEnemy = 0;
      g_session.attackMercenaryEnemy = 1;
    }
    g_session.selectMercenaryEnemy = 1;
  }

  if (attack != 0 && g_session.mercenaryAlive != 0 && g_mouse.buttons[0] == 1 && g_session.IsMercenarySkill(this->skillId)) {
    CGameActor* mercenary = this->scene->GetGameActorByAID(mercenaryAid);
    if (mercenary && mercenary->HasActiveMercenaryAI()) {
      AiMessage message = {};
      message.type = SKILL_OBJECT_CMD;
      message.level = this->skillUseLevel;
      message.skill = this->skillId;
      message.target = actor->render.accountId;
      mercenary->SetMsg2AI(&message, 1);
    }
    return;
  }

  if (g_mouse.buttons[0] == 1 && attack != 0 && !HIBYTE(GetAsyncKeyState(VK_MENU))) {
    this->SendMsg(MM_SETLOCKONMOUSE, 1, 0, 0, 0);
    this->lastLockOnMonGid = this->lastMonGid;
    this->isAutoMoveClickOn = 0;
    if (g_session.GetSiegeMode() == 0 && (HIBYTE(GetAsyncKeyState(VK_CONTROL)) || forceOption != 0)) {
      this->RequestPlayerAction(this->lastMonGid, 0);
      this->forcedAttack = 1;
    } else {
      this->RequestPlayerAction(this->lastMonGid, 1);
      this->forcedAttack = 0;
    }
  } else if (this->forcedAttack == 0 && g_mouse.buttons[0] == 3) {
    this->lastMonGid = 0;
  }

  if ((this->oldMouseX != g_mouse.x || this->oldMouseY != g_mouse.y) && this->forcedAttack == 0 && g_mouse.buttons[0] == 0) {
    this->lastMonGid = 0;
  }

  this->ShowActorNameBalloon(this->lastMonGid);
  if (actor->render.state == ST_DEAD) {
    this->lastMonGid = 0;
  }
}

// OFFSET: 0x00CE1FA0
// FUNCTION: fn_21333
void CGameMode::UpdateBalloons() {
  if (this->nameBalloon) {
    if (this->isNameBalloonPlaced == 0) {
      this->isNameBalloonPlaced = 1;
      if (this->balloonActorId == g_session.m_aid) {
        this->PlaceWindowAtActor(this->nameBalloon, this->scene->player);
      } else {
        CRenderObject* actor = this->scene->GetGameActorByAID(this->balloonActorId);
        if (actor) {
          this->PlaceWindowAtActor(this->nameBalloon, actor);
        } else {
          CItem* item = this->scene->GetItemByAID(this->balloonActorId);
          if (item) {
            this->PlaceWindowAtActor(this->nameBalloon, item);
          }
        }
      }
    } else {
      g_windowMgr.Schedule(this->nameBalloon);
      this->nameBalloon = nullptr;
    }
  }

  if (this->itemNameBalloon) {
    if (this->isItemNameBalloonPlaced == 0) {
      this->isItemNameBalloonPlaced = 1;
      if (this->balloonActorId == g_session.m_aid) {
        this->PlaceWindowAtActor(this->itemNameBalloon, this->scene->player);
      } else {
        CRenderObject* actor = this->scene->GetGameActorByAID(this->balloonActorId);
        if (actor) {
          this->PlaceWindowAtActor(this->itemNameBalloon, actor);
        } else {
          CItem* item = this->scene->GetItemByAID(this->balloonActorId);
          if (item) {
            this->PlaceWindowAtActor(this->itemNameBalloon, item);
          }
        }
      }
    } else {
      g_windowMgr.Schedule(this->itemNameBalloon);
      this->itemNameBalloon = nullptr;
    }
  }

  UITransBalloonText*& skillBalloon = this->skillBalloon;
  UITransBalloonText*& hintBalloon = this->skillHintBalloon;
  int& shownSkill = this->shownSkillId;
  if (this->skillUseType == SUT_NOSKILL) {
    if (skillBalloon) {
      g_windowMgr.Schedule(skillBalloon);
      skillBalloon = nullptr;
    }
    if (hintBalloon) {
      g_windowMgr.Schedule(hintBalloon);
      hintBalloon = nullptr;
    }
  } else {
    bool created = false;
    if (!skillBalloon) {
      skillBalloon = new UITransBalloonText();
      skillBalloon->SetSize(8, 8);
      g_windowMgr.AddRendered(skillBalloon);
      created = true;
    }

    if (shownSkill != this->skillId || created == true) {
      shownSkill = this->skillId;
      std::string text;
      if (shownSkill == TARGET_SELECTION_SKILL_CAPTURE) {
        text.assign(OBFUSCATE_TEXT("Capture Monster", 0x3FA3AFA7035DE3FFULL));
      } else if (shownSkill == TARGET_SELECTION_SKILL_COUPLE) {
        text = OBFUSCATE_TEXT("Please Marry Me", 0xDB27CB557D038759ULL);
      } else if (shownSkill == TARGET_SELECTION_SKILL_BABY) {
        text = OBFUSCATE_TEXT("Be my Baby", 0x51BB39B763BBBD8DULL);
      } else if (shownSkill == TARGET_SELECTION_SKILL_COLLECTION) {
        text = OBFUSCATE_TEXT("Capture Monster", 0x87E3D1C50D572DEFULL);
      } else if (g_session.IsAbracadabraSpecialSkill(shownSkill)) {
        text = OBFUSCATE_TEXT("????", 0xB7AFBD2FD9FD7501ULL);
      } else {
        text.assign(CSkillInfo::DisplayName(shownSkill));
      }

      this->skillBalloon->SetText(text.c_str(), 35);
      this->skillBalloon->Move(ScreenCenterX(320 - this->skillBalloon->geometry.width / 2), ScreenRatioY(46));
      this->skillBalloon->SetColors(0x32FF32, 0);
    }

    if (!hintBalloon) {
      this->skillHintBalloon = new UITransBalloonText();
      this->skillHintBalloon->SetSize(8, 8);
      g_windowMgr.AddRendered(this->skillHintBalloon);
      this->skillHintBalloon->SetText(LookupMessage(MSI_SELECTTARGET), 35);
      this->skillHintBalloon->Move(ScreenCenterX(320 - this->skillHintBalloon->geometry.width / 2), ScreenRatioY(400));
      this->skillHintBalloon->SetColors(0x32FF32, 0);
    }
  }

  if (this->itemWindow) {
    CPlayer* player = this->scene->player;
    const int x = player->render.screenX - 30;
    const int y = player->render.screenY;
    const int offset = static_cast<int>(static_cast<float>(ScreenRatioY(12)) * player->render.distanceScale);
    if (g_session.IsScreenShakeActive()) {
      this->itemWindow->Move(x, y - offset);
    } else {
      this->itemWindow->Move(x, y + offset);
    }
  }

  if (this->achievementBalloon && timeGetTime() > this->achievementBalloonTick + 10000) {
    g_windowMgr.Schedule(this->achievementBalloon);
    this->achievementBalloon = nullptr;
  }
}

// OFFSET: 0x00CE2880
// FUNCTION: fn_21334
int CGameMode::HandleActorPick(ActorPickInfo* pick, int result) {
  CPlayer*& player = this->scene->player;
  const unsigned char selfTargetOption = g_serviceOptions.Get(TT_NOSHIFT_ON_OFF);
  const unsigned char forceOption = g_serviceOptions.Get(TT_NOCTRL_ON_OFF);
  const int& siegeMode = g_session.m_isSiegeZone;
  const std::uint32_t& homunAid = g_session.m_homunAid;
  const std::uint32_t& mercenaryAid = g_session.m_mercenaryAid;
  GuildInfo* guildInfo = &g_guildInfo;

  if (pick->accountId != g_session.m_aid) {
    switch (pick->kind) {
    case ACTOR_PICK_CHARACTER:
      if (pick->job != JT_WARPNPC && g_session.IsAllyActor(pick->accountId, pick->job) == 1) {
        this->SetCursorAction(CURSOR_ACTION_INTERACT);
        if (g_mouse.buttons[0] == 2) {
          result = MOUSE_INPUT_PASS_THROUGH;
        } else {
          result = MOUSE_INPUT_HANDLED;
        }
      } else if (pick->job != JT_WARPNPC) {
        result = MOUSE_INPUT_HANDLED;
        if (g_session.IsPlayerJob(pick->job)) {
          const std::intptr_t mode = this->skillUseType;
          int skillMode;
          unsigned int shift;
          unsigned int support;
          unsigned int attack;
          if (mode == SUT_TO_CHARACTER || mode == SUT_TO_ALL) {
            skillMode = 1;
            shift = HIBYTE(GetAsyncKeyState(VK_SHIFT));
            support = IsSupportSkill(this->skillId);
            attack = shift;
            if (support) {
              skillMode = 1;
              attack = shift == 0;
            }
          } else {
            skillMode = 0;
            shift = HIBYTE(GetAsyncKeyState(VK_SHIFT));
            attack = shift;
            support = 0;
          }

          CGameActor* actor = this->scene->GetGameActorByAID(pick->accountId);
          if (this->scene->isBattleFieldMode == 0) {
            if (g_session.GetMapProperty07()) {
              if (!g_session.IsPartyMember(pick->accountId, true)) {
                attack = 1;
              }
            } else if (g_session.GetMapProperty08() && actor != nullptr) {
              if (!g_session.IsLocalPlayerAid(actor->GetGdid())) {
                attack = 1;
              }
            }

            if (this->scene->isSiegeMode != 0) {
              if (actor != nullptr) {
                if (!g_session.IsLocalPlayerAid(actor->GetGdid()) && !guildInfo->HasRelatedGuild(actor->GetGdid())) {
                  attack = 1;
                } else {
                  attack = 0;
                  if (skillMode) {
                    bool optionalSelf = IsOptionalSelfTargetSkill(this->skillId);
                    attack = support;
                    if ((selfTargetOption != 0 || shift != 0) && optionalSelf == true) {
                      attack = 1;
                    }
                  }
                }
              }
            } else if (pick->healthState != 0 || this->scene->isPKZone != 0 || this->scene->isEventPVPMode != 0 || siegeMode != 0) {
              if (!g_session.IsPartyMember(pick->accountId, true)) {
                attack = 1;
              }
            }
          } else if (actor != nullptr && g_session.playerTeam != actor->render.battleTeam) {
            attack = 1;
          }

          int state = ST_DEAD;
          if (actor != nullptr) {
            state = actor->render.state;
          }
          if (attack && state != ST_DEAD) {
            this->SetCursorAction(!skillMode ? CURSOR_ACTION_ATTACK : CURSOR_ACTION_SKILL_TARGET);
            result = MOUSE_INPUT_HANDLED;
            this->lastPcGid = pick->accountId;
          } else {
            this->SetCursorAction(skillMode && state != ST_DEAD ? CURSOR_ACTION_SKILL : CURSOR_ACTION_DEFAULT);
            result = MOUSE_INPUT_UNHANDLED;
            if (g_mouse.buttons[0] == 0 && this->lockOnMouse == 0 && this->lastMonGid == 0) {
              this->lastPcGid = pick->accountId;
            }
          }
        } else if (g_session.IsNpcJob(pick->job) == true) {
          this->SetCursorAction(CURSOR_ACTION_INTERACT);
          if (g_mouse.buttons[0] == 2) {
            result = MOUSE_INPUT_PASS_THROUGH;
          }
        } else if (g_session.IsMonsterClass(pick->job)) {
          const std::intptr_t mode = this->skillUseType;
          int skillMode;
          unsigned int attack;
          if (mode == SUT_TO_CHARACTER || mode == SUT_TO_ALL) {
            skillMode = 1;
            const int shift = HIBYTE(GetAsyncKeyState(VK_SHIFT));
            attack = shift == 0;
            if (IsSupportSkill(this->skillId)) {
              attack = shift;
              skillMode = 1;
            }
          } else {
            skillMode = 0;
            attack = HIBYTE(GetAsyncKeyState(VK_SHIFT)) == 0;
          }
          if (selfTargetOption != 0) {
            attack = 1;
          }

          CGameActor* actor = this->scene->GetGameActorByAID(pick->accountId);
          if (g_session.GetMapProperty08() && actor != nullptr && g_session.IsLocalPlayerAid(actor->GetGdid())) {
            attack = 0;
          }
          if (this->scene->isSiegeMode != 0 && actor != nullptr && g_session.IsLocalPlayerAid(actor->GetGdid())) {
            attack = 0;
          }

          if (this->isAutoMoveClickOn != 0) {
            if (attack) {
              if (skillMode) {
                this->SetCursorAction(CURSOR_ACTION_SKILL_TARGET);
              } else if (actor != nullptr && actor->objectType == NPC_PET_TYPE) {
                this->SetCursorAction(CURSOR_ACTION_DEFAULT);
              } else {
                this->SetCursorAction(CURSOR_ACTION_ATTACK);
              }
            } else {
              if (skillMode) {
                this->SetCursorAction(CURSOR_ACTION_SKILL);
              } else {
                this->SetCursorAction(CURSOR_ACTION_DEFAULT);
              }
            }
          }

          if (g_mouse.buttons[0] == 0 && this->lockOnMouse == 0) {
            this->lastMonGid = pick->accountId;
          }
          if (g_mouse.buttons[0] == 2 || g_mouse.buttons[1] == 2) {
            result = MOUSE_INPUT_PASS_THROUGH;
          }
        }
      } else {
        this->SetCursorAction(CURSOR_ACTION_WARP);
        result = MOUSE_INPUT_PASS_THROUGH;
      }
      break;
    case ACTOR_PICK_GROUND_SKILL: {
      result = MOUSE_INPUT_HANDLED;
      int action;
      if (g_session.GetSiegeMode()) {
        switch (pick->job) {
        case UNT_ICEWALL:
        case UNT_BLASTMINE:
        case UNT_SKIDTRAP:
        case UNT_ANKLESNARE:
        case UNT_LANDMINE:
        case UNT_SHOCKWAVE:
        case UNT_SANDMAN:
        case UNT_FLASHER:
        case UNT_FREEZINGTRAP:
        case UNT_CLAYMORETRAP:
        case UNT_TALKIEBOX:
        case UNT_GROUNDDRIFT_WIND:
        case UNT_GROUNDDRIFT_DARK:
        case UNT_GROUNDDRIFT_POISON:
        case UNT_GROUNDDRIFT_WATER:
        case UNT_GROUNDDRIFT_FIRE:
        case UNT_EARTHSTRAIN:
        case UNT_MAGENTATRAP:
        case UNT_COBALTTRAP:
        case UNT_MAIZETRAP:
        case UNT_VERDURETRAP:
        case UNT_FIRINGTRAP:
        case UNT_ICEBOUNDTRAP:
        case UNT_ELECTRICSHOCKER:
        case UNT_CLUSTERBOMB:
        case UNT_REVERBERATION:
        case UNT_NETHERWORLD:
        case UNT_THORNS_TRAP:
        case UNT_WALLOFTHORN:
        case UNT_DEMONIC_FIRE:
        case UNT_FIRE_EXPANSION_SMOKE_POWDER:
        case UNT_FIRE_EXPANSION_TEAR_GAS:
        case UNT_POWER_OF_GAIA:
        case UNT_GROUNDDRIFT_NEUTRAL:
        case UNT_DEEPBLINDTRAP:
        case UNT_SOLIDTRAP:
        case UNT_SWIFTTRAP:
        case UNT_FLAMETRAP:
          action = this->skillUseType == SUT_TO_SKILL ? CURSOR_ACTION_SKILL : CURSOR_ACTION_ATTACK;
          break;
        default:
          action = this->skillUseType == SUT_TO_SKILL ? CURSOR_ACTION_SKILL : CURSOR_ACTION_DEFAULT;
          break;
        }
      } else {
        switch (pick->job) {
        case UNT_ICEWALL:
        case UNT_BLASTMINE:
        case UNT_CLAYMORETRAP:
        case UNT_REVERBERATION:
        case UNT_NETHERWORLD:
        case UNT_WALLOFTHORN:
        case UNT_DEEPBLINDTRAP:
        case UNT_SOLIDTRAP:
        case UNT_SWIFTTRAP:
        case UNT_FLAMETRAP:
          action = CURSOR_ACTION_ATTACK;
          if (this->skillUseType == SUT_TO_SKILL) {
            action = CURSOR_ACTION_SKILL;
          }
          break;
        default:
          action = this->skillUseType == SUT_TO_SKILL ? CURSOR_ACTION_SKILL : CURSOR_ACTION_DEFAULT;
          break;
        }
      }
      this->SetCursorAction(action);
      if (g_mouse.buttons[0] == 2) {
        result = MOUSE_INPUT_PASS_THROUGH;
      }
      break;
    }
    case ACTOR_PICK_ITEM:
      result = MOUSE_INPUT_HANDLED;
      this->SetCursorAction(CURSOR_ACTION_PICKUP);
      if (g_mouse.buttons[0] == 2) {
        result = MOUSE_INPUT_PASS_THROUGH;
      }
      break;
    case ACTOR_PICK_PET:
      result = MOUSE_INPUT_UNHANDLED;
      this->SetCursorAction(CURSOR_ACTION_DEFAULT);
      break;
    case ACTOR_PICK_COMPANION: {
      result = MOUSE_INPUT_UNHANDLED;
      this->SetCursorAction(CURSOR_ACTION_DEFAULT);
      CGameActor* actor = this->scene->GetGameActorByAID(pick->accountId);
      if (actor != nullptr && actor->render.state != ST_DEAD) {
        if (g_session.m_aid == static_cast<std::uint32_t>(actor->emblemVersion)) {
          if (actor->objectType == NPC_HO_TYPE && this->skillId == AM_POTIONPITCHER) {
            result = MOUSE_INPUT_HANDLED;
            this->SetCursorAction(CURSOR_ACTION_SKILL_TARGET);
            this->lastMonGid = pick->accountId;
          }
        } else {
          CWorld* scene = this->scene;
          if (scene->isPKZone == 1 || siegeMode == 1 || scene->isSiegeMode == 1) {
            if (scene->isSiegeMode == 1) {
              CGameActor* owner = scene->GetGameActorByAID(actor->emblemVersion);
              if (owner == nullptr || g_session.IsLocalPlayerAid(owner->GetGdid()) == 1 || guildInfo->HasRelatedGuild(owner->GetGdid()) == true) {
                break;
              }
            }
            this->SetCursorAction(CURSOR_ACTION_ATTACK);
            result = MOUSE_INPUT_HANDLED;
            this->lastMonGid = pick->accountId;
          }
        }
      }
      break;
    }
    }
  }

  if (g_mouse.buttons[0] == 1 || g_mouse.buttons[1] == 1) {
    switch (pick->kind) {
    case ACTOR_PICK_CHARACTER: {
      if (pick->job == JT_WARPNPC) {
        return result;
      }

      if (g_session.IsAllyActor(pick->accountId, pick->job) == 1) {
        const int state = player->render.state;
        if (state != ST_STAND && state != ST_SIT) {
          return result;
        }
        if (this->IsMenuWindowOpen() == true) {
          return result;
        }

        CGameActor* actor = this->scene->GetGameActorByAID(pick->accountId);
        int column;
        int row;
        this->WorldCell(actor->placement.position.x, actor->placement.position.z, column, row);
        player->SendMsg(nullptr, AM_REQ_CHANGE_DIR, column, row, 0, 0, 0, 0);
        if (g_windowMgr.HasPendingDialog() == true) {
          g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
          g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RETRY_AFTER_PROCESS)), 255, 25, 0, 0);
          return result;
        }

        ContactNpcPacket packet;
        packet.packetType = ID_CZ_CONTACTNPC;
        packet.npcId = pick->accountId;
        packet.type = 1;
        GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
        return result;
      }

      const int job = pick->job;
      if (g_session.IsMonsterClass(job)) {
        const std::intptr_t mode = this->skillUseType;
        unsigned int attack;
        if (mode == SUT_TO_CHARACTER || mode == SUT_TO_ALL) {
          const int shift = HIBYTE(GetAsyncKeyState(VK_SHIFT));
          attack = shift == 0;
          if (IsSupportSkill(this->skillId)) {
            attack = shift;
          }
        } else {
          attack = HIBYTE(GetAsyncKeyState(VK_SHIFT)) == 0;
        }
        if (selfTargetOption != 0) {
          attack = 1;
        }

        if (g_session.homunAlive) {
          if (g_mouse.buttons[1] == 1 && HIBYTE(GetAsyncKeyState(VK_MENU))) {
            if (HIBYTE(GetAsyncKeyState(VK_SHIFT))) {
              CGameActor* homun = this->scene->GetGameActorByAID(homunAid);
              if (homun != nullptr && homun->HasActiveHomunculusAI()) {
                AiMessage message = {};
                message.type = ATTACK_OBJECT_CMD;
                message.target = pick->accountId;
                homun->SetResMsg2AI(&message, 0);
              }
            } else if (g_session.attackHomunEnemy != 0 && g_session.homunEnemyGid == pick->accountId) {
              CGameActor* homun = this->scene->GetGameActorByAID(homunAid);
              if (homun != nullptr && homun->HasActiveHomunculusAI()) {
                AiMessage message = {};
                message.type = ATTACK_OBJECT_CMD;
                message.target = g_session.homunEnemyGid;
                homun->SetMsg2AI(&message, 0);
              }
              g_session.attackHomunEnemy = 0;
            } else {
              this->SetCursorAction(CURSOR_ACTION_SKILL_TARGET);
              g_session.homunEnemyGid = pick->accountId;
              g_session.homunEnemyX = 0;
              g_session.homunEnemyY = 0;
              g_session.moveHomunEnemy = 0;
              g_session.attackHomunEnemy = 1;
            }
            g_session.selectHomunEnemy = 1;
          }

          if (g_session.homunAlive && g_mouse.buttons[0] == 1 && g_session.IsHomunculusSkill(this->skillId)) {
            CGameActor* homun = this->scene->GetGameActorByAID(homunAid);
            if (homun != nullptr && homun->HasActiveHomunculusAI()) {
              AiMessage message = {};
              message.type = SKILL_OBJECT_CMD;
              message.level = this->skillUseLevel;
              message.skill = this->skillId;
              message.target = pick->accountId;
              homun->SetMsg2AI(&message, 0);
            }
            return result;
          }
        }

        if (g_session.mercenaryAlive && g_mouse.buttons[0] == 1 && HIBYTE(GetAsyncKeyState(VK_MENU))) {
          if (HIBYTE(GetAsyncKeyState(VK_SHIFT))) {
            CGameActor* mercenary = this->scene->GetGameActorByAID(mercenaryAid);
            if (mercenary != nullptr && mercenary->HasActiveMercenaryAI()) {
              AiMessage message = {};
              message.type = ATTACK_OBJECT_CMD;
              message.target = pick->accountId;
              mercenary->SetResMsg2AI(&message, 1);
            }
          } else if (g_session.attackMercenaryEnemy != 0 && g_session.mercenaryEnemyGid == pick->accountId) {
            CGameActor* mercenary = this->scene->GetGameActorByAID(mercenaryAid);
            if (mercenary != nullptr && mercenary->HasActiveMercenaryAI()) {
              AiMessage message = {};
              message.type = ATTACK_OBJECT_CMD;
              message.target = g_session.mercenaryEnemyGid;
              mercenary->SetMsg2AI(&message, 1);
            }
            g_session.attackMercenaryEnemy = 0;
          } else {
            this->SetCursorAction(CURSOR_ACTION_SKILL_TARGET);
            g_session.mercenaryEnemyGid = pick->accountId;
            g_session.mercenaryEnemyX = 0;
            g_session.mercenaryEnemyY = 0;
            g_session.moveMercenaryEnemy = 0;
            g_session.attackMercenaryEnemy = 1;
          }
          g_session.selectMercenaryEnemy = 1;
        }

        if (attack && g_session.mercenaryAlive && g_mouse.buttons[0] == 1 && g_session.IsMercenarySkill(this->skillId)) {
          CGameActor* mercenary = this->scene->GetGameActorByAID(mercenaryAid);
          if (mercenary != nullptr && mercenary->HasActiveMercenaryAI()) {
            AiMessage message = {};
            message.type = SKILL_OBJECT_CMD;
            message.level = this->skillUseLevel;
            message.skill = this->skillId;
            message.target = pick->accountId;
            mercenary->SetMsg2AI(&message, 1);
          }
          return result;
        }

        if (g_mouse.buttons[0] == 1 && attack && !HIBYTE(GetAsyncKeyState(VK_MENU))) {
          this->SendMsg(MM_SETLOCKONMOUSE, 1, 0, 0, 0);
          this->lastLockOnMonGid = pick->accountId;
          this->lastMonGid = pick->accountId;
          this->isAutoMoveClickOn = 0;
          int forced;
          int confirm;
          if (g_session.GetSiegeMode() == 0 && (HIBYTE(GetAsyncKeyState(VK_CONTROL)) || forceOption != 0)) {
            forced = 1;
            confirm = 0;
          } else {
            forced = 0;
            confirm = 1;
          }
          this->RequestPlayerAction(pick->accountId, confirm);
          this->forcedAttack = forced;
          return result;
        }

        if (this->forcedAttack == 0 && g_mouse.buttons[0] == 3) {
          this->lastMonGid = 0;
        }
        return result;
      }

      if (!g_session.IsPlayerJob(job)) {
        break;
      }

      const std::intptr_t mode = this->skillUseType;
      unsigned int attack;
      if (mode == SUT_TO_CHARACTER || mode == SUT_TO_ALL) {
        const int shift = HIBYTE(GetAsyncKeyState(VK_SHIFT));
        attack = shift;
        if (IsSupportSkill(this->skillId)) {
          attack = shift == 0;
        }
      } else {
        attack = HIBYTE(GetAsyncKeyState(VK_SHIFT));
      }
      if (pick->healthState != 0 || this->scene->isPKZone != 0 || siegeMode != 0) {
        attack = 1;
      }
      if (selfTargetOption != 0) {
        attack = 1;
      }

      if (attack && g_mouse.buttons[0] == 1) {
        int index = 0;
        CGameActor* companion;
        bool active = false;
        if (g_session.IsHomunculusSkill(this->skillId) && g_session.homunAlive) {
          companion = this->scene->GetGameActorByAID(homunAid);
          active = companion != nullptr && companion->HasActiveHomunculusAI();
        } else if (g_session.IsMercenarySkill(this->skillId) && g_session.mercenaryAlive) {
          companion = this->scene->GetGameActorByAID(mercenaryAid);
          if (companion != nullptr && companion->HasActiveMercenaryAI()) {
            index = 1;
            active = true;
          }
        }
        if (active) {
          AiMessage message = {};
          message.type = SKILL_OBJECT_CMD;
          message.level = this->skillUseLevel;
          message.skill = this->skillId;
          message.target = pick->accountId;
          companion->SetMsg2AI(&message, index);
          return result;
        }
      }

      const bool self = pick->accountId == g_session.m_aid;
      if (!((self && this->skillUseType == SUT_TO_ALL) || !self) || !attack) {
        return result;
      }

      this->SendMsg(MM_SETLOCKONMOUSE, 1, 0, 0, 0);
      this->lastLockOnMonGid = pick->accountId;
      this->lastMonGid = pick->accountId;
      this->isAutoMoveClickOn = 0;
      if (g_session.GetSiegeMode() == 0 && (HIBYTE(GetAsyncKeyState(VK_CONTROL)) || forceOption != 0)) {
        this->RequestPlayerAction(pick->accountId, 0);
        this->forcedAttack = 1;
        return result;
      }
      this->RequestPlayerAction(pick->accountId, 1);
      this->forcedAttack = 0;
      return result;
    }
    case ACTOR_PICK_GROUND_SKILL:
      switch (pick->job) {
      case UNT_ICEWALL:
      case UNT_BLASTMINE:
      case UNT_CLAYMORETRAP:
      case UNT_REVERBERATION:
      case UNT_NETHERWORLD:
      case UNT_WALLOFTHORN:
      case UNT_DEEPBLINDTRAP:
      case UNT_SOLIDTRAP:
      case UNT_SWIFTTRAP:
      case UNT_FLAMETRAP: {
        const int skill = this->skillId;
        if (skill == RG_STRIPWEAPON || skill == RG_STRIPSHIELD || skill == RG_STRIPARMOR || skill == RG_STRIPHELM) {
          return result;
        }

        this->SendMsg(MM_SETLOCKONMOUSE, 1, 0, 0, 0);
        this->isAutoMoveClickOn = 0;
        const int skillUse = reinterpret_cast<int>(&this->skillUseType);
        if (!HIBYTE(GetAsyncKeyState(VK_CONTROL)) && forceOption == 0) {
          this->scene->player->SendMsg(nullptr, AM_PROCEEDTOUCHSKILL, pick->accountId, skillUse, 1, 0, 0, 0);
          this->forcedAttack = 0;
        } else {
          this->scene->player->SendMsg(nullptr, AM_PROCEEDTOUCHSKILL, pick->accountId, skillUse, 0, 0, 0, 0);
          this->forcedAttack = 1;
        }
        return result;
      }
      default:
        if (this->skillUseType == SUT_TO_SKILL) {
          const long long skillUse = static_cast<long long>(reinterpret_cast<int>(this)) + offsetof(CGameMode, skillUseType);
          this->scene->player->SendMsg(nullptr, AM_PROCEEDTOUCHSKILL, pick->accountId, skillUse, 0, 0, 0, 0);
        }
        return result;
      }
    case ACTOR_PICK_PET:
      this->SetCursorAction(CURSOR_ACTION_DEFAULT);
      return MOUSE_INPUT_UNHANDLED;
    case ACTOR_PICK_ITEM:
      if (g_mouse.buttons[0] == 1 && this->skillUseType == SUT_NOSKILL) {
        this->scene->player->SendMsg(nullptr, AM_PROCEEDPICKUPITEM, pick->accountId, 0, 0, 0, 0, 0);
      }
      break;
    case ACTOR_PICK_COMPANION: {
      this->SetCursorAction(CURSOR_ACTION_DEFAULT);
      if (g_session.IsMercenaryJob(pick->job)) {
        CWorld* scene = this->scene;
        if (this->skillId == AM_POTIONPITCHER || ((scene->isPKZone != 0 || scene->isSiegeMode != 0 || siegeMode != 0) && !g_session.IsHomunAid(pick->accountId))) {
          if ((this->scene->isPKZone != 0 || this->scene->isSiegeMode != 0 || siegeMode != 0) && !g_session.IsHomunAid(pick->accountId)) {
            this->SetCursorAction(CURSOR_ACTION_ATTACK);
          }
          this->RequestPlayerAction(pick->accountId, 1);
          this->forcedAttack = 0;
          return MOUSE_INPUT_UNHANDLED;
        }
        break;
      }

      result = MOUSE_INPUT_UNHANDLED;
      const std::intptr_t mode = this->skillUseType;
      unsigned int attack;
      if (mode == SUT_TO_CHARACTER || mode == SUT_TO_ALL) {
        const int shift = HIBYTE(GetAsyncKeyState(VK_SHIFT));
        attack = shift;
        if (IsSupportSkill(this->skillId)) {
          attack = shift == 0;
        }
      } else {
        attack = HIBYTE(GetAsyncKeyState(VK_SHIFT));
      }
      if (pick->healthState != 0 || this->scene->isPKZone != 0 || this->scene->isSiegeMode != 0 || siegeMode != 0) {
        attack = 1;
      }

      const bool self = pick->accountId == mercenaryAid;
      if (!((self && this->skillUseType == SUT_TO_ALL) || !self) || !attack) {
        return result;
      }
      this->RequestPlayerAction(pick->accountId, 1);
      return result;
    }
    }
  }
  return result;
}

// OFFSET: 0x00CE3D30
// FUNCTION: fn_21335
void CGameMode::ProcessActorPick(int& handled, ActorPickInfo* pick, CGameActor* actor) {
  const unsigned char selfTargetOption = g_serviceOptions.Get(TT_NOSHIFT_ON_OFF);
  const unsigned char forceOption = g_serviceOptions.Get(TT_NOCTRL_ON_OFF);
  int skillMode;
  if (this->skillUseType == SUT_TO_CHARACTER || this->skillUseType == SUT_TO_ALL) {
    skillMode = 1;
  } else {
    skillMode = 0;
  }
  const BOOL shiftHeld = HIBYTE(GetAsyncKeyState(VK_SHIFT));
  unsigned int attack = shiftHeld;
  unsigned int support = 0;
  bool optionalSelf = false;
  if (skillMode) {
    optionalSelf = IsOptionalSelfTargetSkill(this->skillId);
    support = IsSupportSkill(this->skillId);
  }
  if (support) {
    attack = shiftHeld == 0;
  }

  if (pick) {
    if (this->scene->isBattleFieldMode == 0) {
      if (g_session.GetMapProperty07()) {
        if (!g_session.IsPartyMember(actor->render.accountId, true)) {
          attack = 1;
        }
      } else if (g_session.GetMapProperty08()) {
        if (!g_session.IsLocalPlayerAid(actor->GetGdid())) {
          attack = 1;
        }
      }

      CWorld* scene = this->scene;
      if (scene->isSiegeMode != 0) {
        if (actor) {
          GuildInfo* guildInfo = &g_guildInfo;

          switch (actor->objectType) {
          case NPC_HO_TYPE:
          case NPC_MERSOL_TYPE:
          case NPC_ELEMENTAL_TYPE:
          case NPC_ABR_TYPE:
          case NPC_BIONIC_TYPE: {
            CGameActor* summoner = scene->GetGameActorByAID(actor->emblemVersion);
            if (summoner) {
              if (g_session.IsLocalPlayerAid(summoner->GetGdid()) || guildInfo->HasRelatedGuild(summoner->GetGdid())) {
                attack = 0;
                if (skillMode) {
                  if (support) {
                    attack = 1;
                  }
                  if ((selfTargetOption || shiftHeld) && optionalSelf == true) {
                    attack = 1;
                  }
                }
              } else {
                attack = 1;
              }
            } else if (this->scene->player->render.accountId == static_cast<std::uint32_t>(actor->emblemVersion)) {
              attack = 0;
              if (skillMode) {
                if (support) {
                  attack = 1;
                }
                if ((selfTargetOption || shiftHeld) && optionalSelf == true) {
                  attack = 1;
                }
              }
            }
            break;
          }
          default:
            if (g_session.IsLocalPlayerAid(actor->GetGdid()) || guildInfo->HasRelatedGuild(actor->GetGdid())) {
              attack = 0;
              if (skillMode) {
                if (support) {
                  attack = 1;
                }
                if ((selfTargetOption || shiftHeld) && optionalSelf == true) {
                  attack = 1;
                }
              }
            } else {
              attack = 1;
            }
            break;
          }
        }
      } else if (pick->healthState != 0 || scene->isPKZone != 0 || scene->isEventPVPMode != 0 || g_session.m_isSiegeZone != 0) {
        if (!g_session.IsPartyMember(actor->render.accountId, true)) {
          attack = 1;
        }
      }
    } else if (actor) {
      if (g_session.playerTeam != actor->render.battleTeam) {
        attack = 1;
      }
    }
  }

  if (attack && actor->render.state != ST_DEAD) {
    this->SetCursorAction(skillMode == 0 ? CURSOR_ACTION_ATTACK : CURSOR_ACTION_SKILL_TARGET);
    handled = MOUSE_INPUT_HANDLED;
  } else if (skillMode && actor->render.state != ST_DEAD) {
    this->SetCursorAction(CURSOR_ACTION_SKILL);
  } else {
    this->SetCursorAction(CURSOR_ACTION_DEFAULT);
  }

  const std::uint32_t& homunAid = g_session.m_homunAid;
  const std::uint32_t& mercenaryAid = g_session.m_mercenaryAid;
  if ((attack || this->scene->isSiegeMode != 0) && actor->render.state != ST_DEAD && !skillMode && g_session.homunAlive != 0 && g_mouse.buttons[1] == 1 && HIBYTE(GetAsyncKeyState(VK_MENU))) {
    if (HIBYTE(GetAsyncKeyState(VK_SHIFT))) {
      CGameActor* homun = this->scene->GetGameActorByAID(homunAid);
      if (homun && homun->HasActiveHomunculusAI()) {
        AiMessage message = {};
        message.type = ATTACK_OBJECT_CMD;
        message.target = actor->render.accountId;
        homun->SetResMsg2AI(&message, 0);
      }
    } else if (g_session.attackHomunEnemy != 0 && g_session.homunEnemyGid == actor->render.accountId) {
      CGameActor* homun = this->scene->GetGameActorByAID(homunAid);
      if (homun && homun->HasActiveHomunculusAI()) {
        AiMessage message = {};
        message.type = ATTACK_OBJECT_CMD;
        message.target = g_session.homunEnemyGid;
        homun->SetMsg2AI(&message, 0);
      }
      g_session.attackHomunEnemy = 0;
    } else {
      this->SetCursorAction(CURSOR_ACTION_SKILL_TARGET);
      g_session.homunEnemyGid = actor->render.accountId;
      g_session.homunEnemyX = 0;
      g_session.homunEnemyY = 0;
      g_session.moveHomunEnemy = 0;
      g_session.attackHomunEnemy = 1;
    }
    g_session.selectHomunEnemy = 1;
  }

  if (g_session.homunAlive != 0 && g_mouse.buttons[0] == 1 && g_session.IsHomunculusSkill(this->skillId)) {
    CGameActor* homun = this->scene->GetGameActorByAID(homunAid);
    if (homun && homun->homunAI && homun->homunAI->state) {
      AiMessage message = {};
      message.type = SKILL_OBJECT_CMD;
      message.level = this->skillUseLevel;
      message.skill = this->skillId;
      message.target = actor->render.accountId;
      homun->SetMsg2AI(&message, 0);
    }
    return;
  }

  if ((attack || this->scene->isSiegeMode != 0) && actor->render.state != ST_DEAD && !skillMode && g_session.mercenaryAlive != 0 && g_mouse.buttons[0] == 1 && HIBYTE(GetAsyncKeyState(VK_MENU))) {
    if (HIBYTE(GetAsyncKeyState(VK_SHIFT))) {
      CGameActor* mercenary = this->scene->GetGameActorByAID(mercenaryAid);
      if (mercenary && mercenary->HasActiveMercenaryAI()) {
        AiMessage message = {};
        message.type = ATTACK_OBJECT_CMD;
        message.target = actor->render.accountId;
        mercenary->SetResMsg2AI(&message, 1);
      }
    } else if (g_session.attackMercenaryEnemy != 0 && g_session.mercenaryEnemyGid == actor->render.accountId) {
      CGameActor* mercenary = this->scene->GetGameActorByAID(mercenaryAid);
      if (mercenary && mercenary->HasActiveMercenaryAI()) {
        AiMessage message = {};
        message.type = ATTACK_OBJECT_CMD;
        message.target = g_session.mercenaryEnemyGid;
        mercenary->SetMsg2AI(&message, 1);
      }
      g_session.attackMercenaryEnemy = 0;
    } else {
      this->SetCursorAction(CURSOR_ACTION_SKILL_TARGET);
      g_session.mercenaryEnemyGid = actor->render.accountId;
      g_session.mercenaryEnemyX = 0;
      g_session.mercenaryEnemyY = 0;
      g_session.moveMercenaryEnemy = 0;
      g_session.attackMercenaryEnemy = 1;
    }
    g_session.selectMercenaryEnemy = 1;
  }

  if (attack != 0 && g_session.mercenaryAlive != 0 && g_mouse.buttons[0] == 1 && g_session.IsMercenarySkill(this->skillId)) {
    CGameActor* mercenary = this->scene->GetGameActorByAID(mercenaryAid);
    if (mercenary && mercenary->HasActiveMercenaryAI()) {
      AiMessage message = {};
      message.type = SKILL_OBJECT_CMD;
      message.level = this->skillUseLevel;
      message.skill = this->skillId;
      message.target = actor->render.accountId;
      mercenary->SetMsg2AI(&message, 1);
    }
    return;
  }

  int& forced = this->forcedAttack;
  if (g_mouse.buttons[0] == 1 && attack != 0 && !HIBYTE(GetAsyncKeyState(VK_MENU))) {
    this->SendMsg(MM_SETLOCKONMOUSE, 1, 0, 0, 0);
    this->lastLockOnMonGid = actor->render.accountId;
    this->isAutoMoveClickOn = 0;
    if (g_session.GetSiegeMode() == 0 && (HIBYTE(GetAsyncKeyState(VK_CONTROL)) || forceOption != 0)) {
      this->RequestPlayerAction(actor->render.accountId, 0);
      if (!skillMode) {
        forced = 1;
      }
    } else {
      this->RequestPlayerAction(actor->render.accountId, 1);
      forced = 0;
    }
  }

  if (g_mouse.buttons[1] == 1 && shiftHeld) {
    if (this->IsOverWeight(true)) {
      return;
    }
    this->SendMsg(MM_SETLOCKONMOUSE, 1, 0, 0, 0);
    g_hoverActorGid = actor->GetPkState();
    this->isAutoMoveClickOn = 0;
  }

  int balloonAid;
  if (this->oldMouseX == g_mouse.x && this->oldMouseY == g_mouse.y) {
    balloonAid = this->lastPcGid;
  } else {
    this->lastPcGid = 0;
    balloonAid = 0;
  }
  this->ShowActorNameBalloon(balloonAid);
}
