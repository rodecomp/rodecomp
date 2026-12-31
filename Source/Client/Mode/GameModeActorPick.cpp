#include "Network/Packets/NoticeEnums.h"
#include "Client/Mode/CGameMode.h"
#include "UI/Window/UIEnums.h"
#include "Client/Mode/ModeMessage.h"
#include "Client/Mode/GameModeEnums.h"
#include "Contents/Jobs/JobId.h"
#include "Contents/Skills/SkillId.h"
#include "Contents/Skills/SkillUnitId.h"
#include "UI/GameSettings/TalkType.h"
#include "Client/Input/InputCharset.h"
#include "Client/Session/Session.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Contents/Guild/GuildInfo.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/World/World.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/ContactNpcPacket.h"
#include "Network/Packets/PacketId.h"
#include "UI/Gauges/UIPcGage.h"
#include "UI/Items/UIGradeEnchantWnd.h"
#include "Contents/Actors/MercenaryAI.h"
#include "Utility/Cipher/LocalEncryptedName.h"
#include "Utility/Cipher/Obfuscate.h"
#include "UI/Text/UINameBalloonText.h"
#include "UI/Text/UITransBalloonText.h"
#include "Contents/Actors/ActorPickNode.h"
#include <chrono>
#include "Client/Input/Mouse.h"
#include "Contents/Actors/Item.h"
#include "Client/Browser/WebBrowser.h"

// OFFSET: 0x00CE18A0
// FUNCTION: fn_21332
void CGameMode::ProcessHoveredTarget(int& handled, ActorPickInfo* pick, CGameActor* actor) {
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
  } else if (g_session.IsHostileOutsideGuild() != 0) {
    if (g_session.IsMyGuildId(actor->GetGdid())) {
      attack = 0;
      this->SetCursorAction(CURSOR_ACTION_DEFAULT);
    }
  } else if (this->scene->isSiegeMode != 0) {
    if (g_session.IsMyGuildId(actor->GetGdid())) {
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
    if (g_mouse.buttons[1] == MOUSE_BUTTON_PRESSED && HIBYTE(GetAsyncKeyState(VK_MENU))) {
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

    if (g_session.homunAlive != 0 && g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED && g_session.IsHomunculusSkill(this->skillId)) {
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

  if (g_session.mercenaryAlive != 0 && g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED && HIBYTE(GetAsyncKeyState(VK_MENU))) {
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

  if (attack != 0 && g_session.mercenaryAlive != 0 && g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED && g_session.IsMercenaryOrElementalSkill(this->skillId)) {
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

  if (g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED && attack != 0 && !HIBYTE(GetAsyncKeyState(VK_MENU))) {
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
  } else if (this->forcedAttack == 0 && g_mouse.buttons[0] == MOUSE_BUTTON_RELEASED) {
    this->lastMonGid = 0;
  }

  if ((this->oldMouseX != g_mouse.x || this->oldMouseY != g_mouse.y) && this->forcedAttack == 0 && g_mouse.buttons[0] == MOUSE_BUTTON_IDLE) {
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
      g_windowMgr.RetireWindow(this->nameBalloon);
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
      g_windowMgr.RetireWindow(this->itemNameBalloon);
      this->itemNameBalloon = nullptr;
    }
  }

  UITransBalloonText*& skillBalloon = this->skillBalloon;
  UITransBalloonText*& hintBalloon = this->skillHintBalloon;
  int& shownSkill = this->shownSkillId;
  if (this->skillUseType == SUT_NOSKILL) {
    if (skillBalloon) {
      g_windowMgr.RetireWindow(skillBalloon);
      skillBalloon = nullptr;
    }
    if (hintBalloon) {
      g_windowMgr.RetireWindow(hintBalloon);
      hintBalloon = nullptr;
    }
  } else {
    bool created = false;
    if (!skillBalloon) {
      skillBalloon = new UITransBalloonText();
      skillBalloon->CreateWithSize(8, 8);
      g_windowMgr.AddRendered(skillBalloon);
      created = true;
    }

    if (shownSkill != this->skillId || created == true) {
      shownSkill = this->skillId;
      std::string text;
      if (shownSkill == TARGET_SELECTION_SKILL_CAPTURE) {
        text.assign(OBFUSCATE_KEY_TEXT("Capture Monster", 0x3FA3AFA7035DE3FFULL));
      } else if (shownSkill == TARGET_SELECTION_SKILL_COUPLE) {
        text = OBFUSCATE_KEY_TEXT("Please Marry Me", 0xDB27CB557D038759ULL);
      } else if (shownSkill == TARGET_SELECTION_SKILL_BABY) {
        text = OBFUSCATE_KEY_TEXT("Be my Baby", 0x51BB39B763BBBD8DULL);
      } else if (shownSkill == TARGET_SELECTION_SKILL_COLLECTION) {
        text = OBFUSCATE_KEY_TEXT("Capture Monster", 0x87E3D1C50D572DEFULL);
      } else if (g_session.IsAbracadabraSpecialSkill(shownSkill)) {
        text = OBFUSCATE_KEY_TEXT("????", 0xB7AFBD2FD9FD7501ULL);
      } else {
        text.assign(CSkillInfo::DisplayName(shownSkill));
      }

      this->skillBalloon->SetText(text.c_str(), 35);
      this->skillBalloon->Move(UIWindowMgr::CenterOnViewportX(320 - this->skillBalloon->geometry.width / 2), ScaleByScreenHeight(46));
      this->skillBalloon->SetColors(0x32FF32, 0);
    }

    if (!hintBalloon) {
      this->skillHintBalloon = new UITransBalloonText();
      this->skillHintBalloon->CreateWithSize(8, 8);
      g_windowMgr.AddRendered(this->skillHintBalloon);
      this->skillHintBalloon->SetText(LookupMessage(MSI_SELECTTARGET), 35);
      this->skillHintBalloon->Move(UIWindowMgr::CenterOnViewportX(320 - this->skillHintBalloon->geometry.width / 2), ScaleByScreenHeight(400));
      this->skillHintBalloon->SetColors(0x32FF32, 0);
    }
  }

  if (this->playerGaugeWindow) {
    CPlayer* player = this->scene->player;
    const int x = player->render.screenX - 30;
    const int y = player->render.screenY;
    const int offset = static_cast<int>(static_cast<float>(ScaleByScreenHeight(12)) * player->render.distanceScale);
    if (g_session.IsIllusionActive()) {
      this->playerGaugeWindow->Move(x, y - offset);
    } else {
      this->playerGaugeWindow->Move(x, y + offset);
    }
  }

  if (this->achievementBalloon && timeGetTime() > this->achievementBalloonTick + 10000) {
    g_windowMgr.RetireWindow(this->achievementBalloon);
    this->achievementBalloon = nullptr;
  }
}

// OFFSET: 0x00CE2840
// FUNCTION: fn_52135
void CGameMode::UpdateRegisteredWindows() {
  if (timeGetTime() > this->windowInvalidateTick + 1000) {
    g_windowMgr.InvalidateRegisteredWindows();
    this->windowInvalidateTick = timeGetTime();
  }
}

// OFFSET: 0x00CE2880
// FUNCTION: fn_21334
int CGameMode::HandleActorPick(ActorPickInfo* pick, int result) {
  const unsigned char selfTargetOption = g_serviceOptions.Get(TT_NOSHIFT_ON_OFF);
  const unsigned char forceOption = g_serviceOptions.Get(TT_NOCTRL_ON_OFF);
  const std::uint32_t& aid = pick->accountId;
  const auto requestAction = [&](int confirm) {
    this->RequestPlayerAction(aid, confirm);
    this->forcedAttack = confirm == 0;
  };

  if (aid != g_session.m_aid) {
    switch (pick->kind) {
    case ACTOR_PICK_CHARACTER:
      if (pick->job != JT_WARPNPC && g_session.IsNpcActor(aid, pick->job) == 1) {
        this->SetCursorAction(CURSOR_ACTION_INTERACT);
        if (g_mouse.buttons[0] == MOUSE_BUTTON_HELD) {
          result = MOUSE_INPUT_PASS_THROUGH;
        } else {
          result = MOUSE_INPUT_HANDLED;
        }
      } else if (pick->job != JT_WARPNPC) {
        result = MOUSE_INPUT_HANDLED;
        if (g_session.IsPlayerJob(pick->job)) {
          const int skillMode = this->skillUseType == SUT_TO_CHARACTER || this->skillUseType == SUT_TO_ALL;
          const int shift = HIBYTE(GetAsyncKeyState(VK_SHIFT));
          int attack = shift;
          int support = 0;
          if (skillMode) {
            support = IsSupportSkill(this->skillId);
          }
          if (support) {
            attack = shift == 0;
          }

          CGameActor* actor = this->scene->GetGameActorByAID(aid);
          if (this->scene->isBattleFieldMode == 0) {
            if (g_session.IsHostileOutsideParty()) {
              if (!g_session.IsPartyMember(aid, true)) {
                attack = 1;
              }
            } else if (g_session.IsHostileOutsideGuild() && actor != nullptr) {
              if (!g_session.IsMyGuildId(actor->GetGdid())) {
                attack = 1;
              }
            }

            if (this->scene->isSiegeMode != 0) {
              if (actor != nullptr) {
                if (!g_session.IsMyGuildId(actor->GetGdid()) && !g_guildInfo.IsAlliedGuild(actor->GetGdid())) {
                  attack = 1;
                } else {
                  attack = 0;
                  if (skillMode) {
                    bool optionalSelf = IsShiftTargetableSkill(this->skillId);
                    if (support) {
                      attack = 1;
                    } else {
                      attack = 0;
                    }
                    if ((selfTargetOption != 0 || shift != 0) && optionalSelf == true) {
                      attack = 1;
                    }
                  }
                }
              }
            } else if (pick->pkMode != 0 || this->scene->isPKZone != 0 || this->scene->isEventPVPMode != 0 || g_session.m_isPlayerCombatMap != 0) {
              if (!g_session.IsPartyMember(aid, true)) {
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
            this->lastPcGid = aid;
          } else {
            this->SetCursorAction(skillMode && state != ST_DEAD ? CURSOR_ACTION_SKILL : CURSOR_ACTION_DEFAULT);
            result = MOUSE_INPUT_UNHANDLED;
            if (g_mouse.buttons[0] == MOUSE_BUTTON_IDLE && this->lockOnMouse == 0 && this->lastMonGid == 0) {
              this->lastPcGid = aid;
            }
          }
        } else if (g_session.IsNpcJob(pick->job) == true) {
          this->SetCursorAction(CURSOR_ACTION_INTERACT);
          if (g_mouse.buttons[0] == MOUSE_BUTTON_HELD) {
            result = MOUSE_INPUT_PASS_THROUGH;
          }
        } else if (g_session.IsMonsterClass(pick->job)) {
          const int skillMode = this->skillUseType == SUT_TO_CHARACTER || this->skillUseType == SUT_TO_ALL;
          const int shift = HIBYTE(GetAsyncKeyState(VK_SHIFT));
          int attack = shift == 0;
          int support = 0;
          if (skillMode) {
            support = IsSupportSkill(this->skillId);
          }
          if (support) {
            attack = shift;
          }
          if (selfTargetOption != 0) {
            attack = 1;
          }

          CGameActor* actor = this->scene->GetGameActorByAID(aid);
          if (g_session.IsHostileOutsideGuild() && actor != nullptr && g_session.IsMyGuildId(actor->GetGdid())) {
            attack = 0;
          }
          if (this->scene->isSiegeMode != 0 && actor != nullptr && g_session.IsMyGuildId(actor->GetGdid())) {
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

          if (g_mouse.buttons[0] == MOUSE_BUTTON_IDLE && this->lockOnMouse == 0) {
            this->lastMonGid = aid;
          }
          if (g_mouse.buttons[0] == MOUSE_BUTTON_HELD || g_mouse.buttons[1] == MOUSE_BUTTON_HELD) {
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
          action = this->skillUseType != SUT_TO_SKILL ? CURSOR_ACTION_ATTACK : CURSOR_ACTION_SKILL;
          break;
        default:
          action = this->skillUseType != SUT_TO_SKILL ? CURSOR_ACTION_DEFAULT : CURSOR_ACTION_SKILL;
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
          action = CURSOR_ACTION_SKILL;
          if (this->skillUseType != SUT_TO_SKILL) {
            action = CURSOR_ACTION_ATTACK;
          }
          break;
        default:
          action = this->skillUseType != SUT_TO_SKILL ? CURSOR_ACTION_DEFAULT : CURSOR_ACTION_SKILL;
          break;
        }
      }
      this->SetCursorAction(action);
      if (g_mouse.buttons[0] == MOUSE_BUTTON_HELD) {
        result = MOUSE_INPUT_PASS_THROUGH;
      }
      break;
    }
    case ACTOR_PICK_ITEM:
      result = MOUSE_INPUT_HANDLED;
      this->SetCursorAction(CURSOR_ACTION_PICKUP);
      if (g_mouse.buttons[0] == MOUSE_BUTTON_HELD) {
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
      CGameActor* actor = this->scene->GetGameActorByAID(aid);
      if (actor != nullptr && actor->render.state != ST_DEAD) {
        if (g_session.m_aid == static_cast<std::uint32_t>(actor->ownerAid)) {
          if (actor->objectType == NPC_HO_TYPE && this->skillId == AM_POTIONPITCHER) {
            result = MOUSE_INPUT_HANDLED;
            this->SetCursorAction(CURSOR_ACTION_SKILL_TARGET);
            this->lastMonGid = aid;
          }
        } else {
          CWorld* scene = this->scene;
          if (scene->isPKZone == 1 || g_session.m_isPlayerCombatMap == 1 || scene->isSiegeMode == 1) {
            if (scene->isSiegeMode == 1) {
              CGameActor* owner = scene->GetGameActorByAID(actor->ownerAid);
              if (owner == nullptr || g_session.IsMyGuildId(owner->GetGdid()) == 1 || g_guildInfo.IsAlliedGuild(owner->GetGdid()) == true) {
                break;
              }
            }
            result = MOUSE_INPUT_HANDLED;
            this->SetCursorAction(CURSOR_ACTION_ATTACK);
            this->lastMonGid = aid;
          }
        }
      }
      break;
    }
    }
  }

  if (g_mouse.buttons[0] != MOUSE_BUTTON_PRESSED && g_mouse.buttons[1] != MOUSE_BUTTON_PRESSED) {
    return result;
  }

  switch (pick->kind) {
  case ACTOR_PICK_CHARACTER: {
    if (pick->job == JT_WARPNPC) {
      return result;
    }

    if (g_session.IsNpcActor(aid, pick->job) == 1) {
      const int state = this->scene->player->render.state;
      if (state != ST_STAND && state != ST_SIT) {
        return result;
      }
      if (this->IsItemWorkWindowOpen() == true) {
        break;
      }

      CGameActor* actor = this->scene->GetGameActorByAID(aid);
      int column;
      int row;
      this->WorldCell(actor->placement.position.x, actor->placement.position.z, column, row);
      this->scene->player->SendMsg(nullptr, AM_REQ_CHANGE_DIR, column, row, 0, 0, 0, 0);
      if (g_windowMgr.HasPendingDialog() == true) {
        g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
        const char* message = LookupMessage(MSI_RETRY_AFTER_PROCESS);
        g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 255, CHAT_MESSAGE_ALL_TABS, 0, 0);
        return result;
      }

      PACKET_CZ_CONTACTNPC packet;
      packet.type = 1;
      packet.packetType = ID_CZ_CONTACTNPC;
      packet.npcId = aid;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.packetType), &packet);
      return result;
    }

    const int job = pick->job;
    if (g_session.IsMonsterClass(job)) {
      const int skillMode = this->skillUseType == SUT_TO_CHARACTER || this->skillUseType == SUT_TO_ALL;
      const int shift = HIBYTE(GetAsyncKeyState(VK_SHIFT));
      int attack = shift == 0;
      int support = 0;
      if (skillMode) {
        support = IsSupportSkill(this->skillId);
      }
      if (support) {
        attack = shift;
      }
      if (selfTargetOption != 0) {
        attack = 1;
      }

      if (g_session.homunAlive) {
        if (g_mouse.buttons[1] == MOUSE_BUTTON_PRESSED && HIBYTE(GetAsyncKeyState(VK_MENU))) {
          if (HIBYTE(GetAsyncKeyState(VK_SHIFT))) {
            CGameActor* homun = this->scene->GetGameActorByAID(g_session.m_homunAid);
            if (homun != nullptr && homun->HasActiveHomunculusAI()) {
              AiMessage message = {};
              message.target = aid;
              message.type = ATTACK_OBJECT_CMD;
              homun->SetResMsg2AI(&message, 0);
            }
          } else if (g_session.attackHomunEnemy != 0 && g_session.homunEnemyGid == aid) {
            CGameActor* homun = this->scene->GetGameActorByAID(g_session.m_homunAid);
            if (homun != nullptr && homun->HasActiveHomunculusAI()) {
              AiMessage message = {};
              message.type = ATTACK_OBJECT_CMD;
              message.target = g_session.homunEnemyGid;
              homun->SetMsg2AI(&message, 0);
            }
            g_session.attackHomunEnemy = 0;
          } else {
            this->SetCursorAction(CURSOR_ACTION_SKILL_TARGET);
            g_session.homunEnemyGid = aid;
            g_session.homunEnemyX = 0;
            g_session.homunEnemyY = 0;
            g_session.moveHomunEnemy = 0;
            g_session.attackHomunEnemy = 1;
          }
          g_session.selectHomunEnemy = 1;
        }

        if (g_session.homunAlive && g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED && g_session.IsHomunculusSkill(this->skillId)) {
          CGameActor* homun = this->scene->GetGameActorByAID(g_session.m_homunAid);
          if (homun != nullptr && homun->HasActiveHomunculusAI()) {
            AiMessage message = {};
            message.type = SKILL_OBJECT_CMD;
            message.level = this->skillUseLevel;
            message.skill = this->skillId;
            message.target = aid;
            homun->SetMsg2AI(&message, 0);
          }
          return result;
        }
      }

      if (g_session.mercenaryAlive && g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED && HIBYTE(GetAsyncKeyState(VK_MENU))) {
        if (HIBYTE(GetAsyncKeyState(VK_SHIFT))) {
          CGameActor* mercenary = this->scene->GetGameActorByAID(g_session.m_mercenaryAid);
          if (mercenary != nullptr && mercenary->HasActiveMercenaryAI()) {
            AiMessage message = {};
            message.target = aid;
            message.type = ATTACK_OBJECT_CMD;
            mercenary->SetResMsg2AI(&message, 1);
          }
        } else if (g_session.attackMercenaryEnemy != 0 && g_session.mercenaryEnemyGid == aid) {
          CGameActor* mercenary = this->scene->GetGameActorByAID(g_session.m_mercenaryAid);
          if (mercenary != nullptr && mercenary->HasActiveMercenaryAI()) {
            AiMessage message = {};
            message.type = ATTACK_OBJECT_CMD;
            message.target = g_session.mercenaryEnemyGid;
            mercenary->SetMsg2AI(&message, 1);
          }
          g_session.attackMercenaryEnemy = 0;
        } else {
          this->SetCursorAction(CURSOR_ACTION_SKILL_TARGET);
          g_session.mercenaryEnemyGid = aid;
          g_session.mercenaryEnemyX = 0;
          g_session.mercenaryEnemyY = 0;
          g_session.moveMercenaryEnemy = 0;
          g_session.attackMercenaryEnemy = 1;
        }
        g_session.selectMercenaryEnemy = 1;
      }

      if (attack && g_session.mercenaryAlive && g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED && g_session.IsMercenaryOrElementalSkill(this->skillId)) {
        CGameActor* mercenary = this->scene->GetGameActorByAID(g_session.m_mercenaryAid);
        if (mercenary != nullptr && mercenary->HasActiveMercenaryAI()) {
          AiMessage message = {};
          message.type = SKILL_OBJECT_CMD;
          message.level = this->skillUseLevel;
          message.skill = this->skillId;
          message.target = aid;
          mercenary->SetMsg2AI(&message, 1);
        }
        return result;
      }

      if (g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED && attack && !HIBYTE(GetAsyncKeyState(VK_MENU))) {
        this->SendMsg(MM_SETLOCKONMOUSE, 1, 0, 0, 0);
        this->lastLockOnMonGid = aid;
        this->lastMonGid = aid;
        this->isAutoMoveClickOn = 0;
        if (g_session.GetSiegeMode() == 0 && (HIBYTE(GetAsyncKeyState(VK_CONTROL)) || forceOption != 0)) {
          requestAction(0);
        } else {
          requestAction(1);
        }
        return result;
      }

      if (this->forcedAttack == 0 && g_mouse.buttons[0] == MOUSE_BUTTON_RELEASED) {
        this->lastMonGid = 0;
      }
      return result;
    }

    if (!g_session.IsPlayerJob(job)) {
      break;
    }

    int support = 0;
    const int skillMode = this->skillUseType == SUT_TO_CHARACTER || this->skillUseType == SUT_TO_ALL;
    const int shift = HIBYTE(GetAsyncKeyState(VK_SHIFT));
    int attack = shift;
    if (skillMode) {
      support = IsSupportSkill(this->skillId);
    }
    if (support) {
      attack = shift == 0;
    }
    if (pick->pkMode != 0 || this->scene->isPKZone != 0 || g_session.m_isPlayerCombatMap != 0) {
      attack = 1;
    }
    if (selfTargetOption != 0) {
      attack = 1;
    }

    if (attack && g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED) {
      int index = 0;
      CGameActor* companion;
      bool active = false;
      if (g_session.IsHomunculusSkill(this->skillId) && g_session.homunAlive) {
        companion = this->scene->GetGameActorByAID(g_session.m_homunAid);
        active = companion != nullptr && companion->HasActiveHomunculusAI();
      } else if (g_session.IsMercenaryOrElementalSkill(this->skillId) && g_session.mercenaryAlive) {
        companion = this->scene->GetGameActorByAID(g_session.m_mercenaryAid);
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
        message.target = aid;
        companion->SetMsg2AI(&message, index);
        return result;
      }
    }

    const bool self = aid == g_session.m_aid;
    if (((self && this->skillUseType == SUT_TO_ALL) || !self) && attack) {
      this->SendMsg(MM_SETLOCKONMOUSE, 1, 0, 0, 0);
      this->lastLockOnMonGid = aid;
      this->lastMonGid = aid;
      this->isAutoMoveClickOn = 0;
      if (g_session.GetSiegeMode() == 0 && (HIBYTE(GetAsyncKeyState(VK_CONTROL)) || forceOption != 0)) {
        requestAction(0);
      } else {
        requestAction(1);
      }
    }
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
        this->scene->player->SendMsg(nullptr, AM_PROCEEDTOUCHSKILL, aid, skillUse, 1, 0, 0, 0);
        this->forcedAttack = 0;
      } else {
        this->scene->player->SendMsg(nullptr, AM_PROCEEDTOUCHSKILL, aid, skillUse, 0, 0, 0, 0);
        this->forcedAttack = 1;
      }
      return result;
    }
    default:
      if (this->skillUseType == SUT_TO_SKILL) {
        const long long skillUse = reinterpret_cast<std::intptr_t>(&this->skillUseType);
        this->scene->player->SendMsg(nullptr, AM_PROCEEDTOUCHSKILL, aid, skillUse, 0, 0, 0, 0);
      }
      return result;
    }
  case ACTOR_PICK_PET:
    result = MOUSE_INPUT_UNHANDLED;
    this->SetCursorAction(CURSOR_ACTION_DEFAULT);
    break;
  case ACTOR_PICK_ITEM:
    if (g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED && this->skillUseType == SUT_NOSKILL) {
      this->scene->player->SendMsg(nullptr, AM_PROCEEDPICKUPITEM, aid, 0, 0, 0, 0, 0);
    }
    return result;
  case ACTOR_PICK_COMPANION: {
    this->SetCursorAction(CURSOR_ACTION_DEFAULT);
    if (g_session.IsHomunculusJob(pick->job)) {
      CWorld* scene = this->scene;
      if (
        this->skillId == AM_POTIONPITCHER || ((scene->isPKZone != 0 || scene->isSiegeMode != 0 || g_session.m_isPlayerCombatMap != 0) && !g_session.IsHomunAid(aid))
      ) {
        result = MOUSE_INPUT_UNHANDLED;
        if ((this->scene->isPKZone != 0 || this->scene->isSiegeMode != 0 || g_session.m_isPlayerCombatMap != 0) && !g_session.IsHomunAid(aid)) {
          this->SetCursorAction(CURSOR_ACTION_ATTACK);
        }
        requestAction(1);
      }
      break;
    }

    result = MOUSE_INPUT_UNHANDLED;
    int support = 0;
    const int skillMode = this->skillUseType == SUT_TO_CHARACTER || this->skillUseType == SUT_TO_ALL;
    const int shift = HIBYTE(GetAsyncKeyState(VK_SHIFT));
    int attack = shift;
    if (skillMode) {
      support = IsSupportSkill(this->skillId);
    }
    if (support) {
      attack = shift == 0;
    }
    if (pick->pkMode != 0 || this->scene->isPKZone != 0 || this->scene->isSiegeMode != 0 || g_session.m_isPlayerCombatMap != 0) {
      attack = 1;
    }

    const bool self = aid == g_session.m_mercenaryAid;
    if (!((self && this->skillUseType == SUT_TO_ALL) || !self) || !attack) {
      break;
    }
    this->RequestPlayerAction(aid, 1);
    break;
  }
  }

  return result;
}

// OFFSET: 0x00CE3D30
// FUNCTION: fn_21335
void CGameMode::ProcessHoveredPlayer(int& handled, ActorPickInfo* pick, CGameActor* actor) {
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
    optionalSelf = IsShiftTargetableSkill(this->skillId);
    support = IsSupportSkill(this->skillId);
  }
  if (support) {
    attack = shiftHeld == 0;
  }

  if (pick) {
    if (this->scene->isBattleFieldMode == 0) {
      if (g_session.IsHostileOutsideParty()) {
        if (!g_session.IsPartyMember(actor->render.accountId, true)) {
          attack = 1;
        }
      } else if (g_session.IsHostileOutsideGuild()) {
        if (!g_session.IsMyGuildId(actor->GetGdid())) {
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
            CGameActor* summoner = scene->GetGameActorByAID(actor->ownerAid);
            if (summoner) {
              if (g_session.IsMyGuildId(summoner->GetGdid()) || guildInfo->IsAlliedGuild(summoner->GetGdid())) {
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
            } else if (this->scene->player->render.accountId == static_cast<std::uint32_t>(actor->ownerAid)) {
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
            if (g_session.IsMyGuildId(actor->GetGdid()) || guildInfo->IsAlliedGuild(actor->GetGdid())) {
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
      } else if (pick->pkMode != 0 || scene->isPKZone != 0 || scene->isEventPVPMode != 0 || g_session.m_isPlayerCombatMap != 0) {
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
  if (
    (attack || this->scene->isSiegeMode != 0) && actor->render.state != ST_DEAD && !skillMode && g_session.homunAlive != 0 &&
    g_mouse.buttons[1] == MOUSE_BUTTON_PRESSED && HIBYTE(GetAsyncKeyState(VK_MENU))
  ) {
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

  if (g_session.homunAlive != 0 && g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED && g_session.IsHomunculusSkill(this->skillId)) {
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

  if (
    (attack || this->scene->isSiegeMode != 0) && actor->render.state != ST_DEAD && !skillMode && g_session.mercenaryAlive != 0 &&
    g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED && HIBYTE(GetAsyncKeyState(VK_MENU))
  ) {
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

  if (attack != 0 && g_session.mercenaryAlive != 0 && g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED && g_session.IsMercenaryOrElementalSkill(this->skillId)) {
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
  if (g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED && attack != 0 && !HIBYTE(GetAsyncKeyState(VK_MENU))) {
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

  if (g_mouse.buttons[1] == MOUSE_BUTTON_PRESSED && shiftHeld) {
    if (this->IsOverWeight(true)) {
      return;
    }
    this->SendMsg(MM_SETLOCKONMOUSE, 1, 0, 0, 0);
    g_followActorGid = actor->GetGid();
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

// OFFSET: 0x00CEFB30
// FUNCTION: fn_21404
void CGameMode::AddGuildEmblemWindow(UIWindow* window) {
  this->guildEmblemWindows.push_back(window);
}
