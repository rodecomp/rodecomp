#include "UI/Window/ReplayChunkTag.h"
#include "Client/Mode/GameModeEnums.h"
#include "Contents/Effects/Core/EffectTypes.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "Contents/Hotkeys/InterfaceHotkey.h"
#include "UI/Chat/UISubChatHisWnd.h"
#include "Client/Browser/WebBrowser.h"
#include "Client/Input/Mouse.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Replay/ReplayEvent.h"
#include "Client/Session/SessionOptionId.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Network/Connection/Connection.h"
#include "Network/Packets/PacketId.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/TextureCache.h"
#include "UI/Navigation/UIMemorialDunWnd.h"
#include "UI/Layout/SnapMgr.h"
#include "UI/Lists/UIDropDownBox.h"
#include "UI/Lists/UITabControl.h"
#include "UI/Party/MiniPartyWndAreaMgr.h"
#include "UI/Navigation/UIRoMapWnd.h"
#include "UI/Navigation/UINavigationV4Wnd.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Resource/ResourceMgr.h"
#include "Contents/Sound/SoundMgr.h"
#include "UI/GameSettings/UIHotKeyWnd.h"
#include "Client/Mode/CGameMode.h"
#include "Contents/Actors/Pc.h"
#include "Contents/World/World.h"
#include "Contents/Events/RouletteMgr.h"
#include "UI/Items/UIItemStoreWnd.h"
#include "UI/Events/UIRoulletteWnd.h"
#include "Render/DeviceContext/DCSurface.h"
#include "UI/Text/UIBroadcastBalloon.h"
#include <algorithm>
#include "UI/Window/UIRegisterMgr.h"
#include "Contents/Clan/ClanInfo.h"
#include "UI/Login/UIWaitDBSaveWnd.h"
#include "UI/Dialogs/UIMessageBox.h"
#include "Render/Primitives/AlphaRectangle.h"
#include "UI/Cooldowns/CooldownOwner.h"
#include "UI/Text/TextWrapping.h"
#include "UI/Chat/UIWhisperWnd.h"
#include "UI/Chat/UIChatRoomWnd.h"

#include "Contents/Configuration/GameSettingsMgr.h"
#include "UI/GameSettings/GameSettingsUI.h"
#include "Contents/RuneSystem/RuneSystem.h"
#include "Contents/Map/MapPropertyMgr.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Contents/Messenger/MessengerWindows.h"
#include "Contents/Skills/ClientSkills.h"
#include "Resource/Bitmap/TextureNames.h"
#include "UI/Acceptance/UIAutoMessageWnd.h"
#include "UI/Acceptance/UIJoinPartyAcceptWnd.h"
#include "UI/CashEmotion/UICashEmotionListWnd.h"
#include "UI/CashShop/UICashShopWnd.h"
#include "UI/Chat/UIChatRoomMakeWnd.h"
#include "UI/Chat/UISubChatMiniWnd.h"
#include "UI/Clan/UIClanWnd.h"
#include "UI/Dialogs/UIBookWnd.h"
#include "UI/Navigation/UIChooseWarpWnd.h"
#include "UI/Dialogs/UIChooseWnd.h"
#include "UI/Dialogs/UIDisconnectedServerMsgWnd.h"
#include "UI/Dialogs/UIEditctrlWnd.h"
#include "UI/Skill/UIGraffiStrboxWnd.h"
#include "UI/Dialogs/UILoadingWnd.h"
#include "UI/Dialogs/UIMenuWnd.h"
#include "UI/Navigation/UIMiniMapWnd.h"
#include "UI/Navigation/UIMinimapZoomWnd.h"
#include "UI/Dialogs/UINoticeConfirmWnd.h"
#include "UI/Dialogs/UINotifyJobLevelUpWnd.h"
#include "UI/Quest/UINotifyQuestWnd.h"
#include "UI/Dialogs/UINpcEditDialogWnd.h"
#include "UI/Status/UIPetTamingDeceiveWnd.h"
#include "UI/Dialogs/UIProhibitListWnd.h"
#include "UI/Dialogs/UIQuitWnd.h"
#include "UI/Dialogs/UIRestartWnd.h"
#include "UI/Dialogs/UISayDialogWnd.h"
#include "UI/Login/UISecondPasswordEditWnd.h"
#include "UI/Items/UISelectCartWnd.h"
#include "UI/Dialogs/UITipOfTheDayWnd.h"
#include "UI/Dialogs/UITipboxWnd.h"
#include "UI/Dialogs/UIToolTipWnd.h"
#include "UI/Dialogs/UIWaitWnd.h"
#include "UI/Edit/UICandidateWnd.h"
#include "UI/Emotion/UIEmotionWnd.h"
#include "UI/EntryQueue/UIEntryQueueWnd.h"
#include "UI/Guild/UIGuildHelperWnd.h"
#include "UI/Guild/UIGuildWnd.h"
#include "UI/Guild/UIGuild_Storage_Log.h"
#include "UI/Items/UIItemSellWnd.h"
#include "UI/Items/UIItemSellWnd2.h"
#include "UI/Items/UIItemShopWnd2.h"
#include "UI/Items/UIItemStoreFindWnd.h"
#include "UI/Items/UIItemStoreSubWnd.h"
#include "UI/Items/UIMerchantItemLogWnd.h"
#include "UI/Items/UIParaItemShopWnd.h"
#include "UI/Items/MergeItemWnd.h"
#include "UI/Items/UICardItemIllustWnd.h"
#include "UI/Items/UIEquipWnd.h"
#include "UI/Items/UIIllustWnd.h"
#include "UI/Items/UIItemCollectionWnd.h"
#include "UI/Items/UIItemParamChangeDisplayWnd.h"
#include "UI/Items/UIItemRepairWnd.h"
#include "UI/Items/UIMakeTargetListWnd.h"
#include "UI/Items/UIMakeTargetProcessWnd.h"
#include "UI/Items/UIMakeTargetResultWnd.h"
#include "UI/Items/UINotifyItemObtainWnd.h"
#include "UI/Items/UISpellListWnd.h"
#include "UI/Items/UIWeaponRefineWnd.h"
#include "UI/Lists/UIComboBoxWnd.h"
#include "UI/Menu/UIMenuIconWnd.h"
#include "UI/Party/UIApplyForPartyWnd.h"
#include "UI/Party/UIPartySettingWnd.h"
#include "UI/Party/UIRegisterPartyWnd.h"
#include "UI/Party/UIRequestJoinPartyWnd.h"
#include "UI/Quest/UIQuestDisplay.h"
#include "UI/Quest/UIRenewQuestWnd.h"
#include "UI/Rodex/UIRodexComposeWnd.h"
#include "UI/Rodex/UIRodexInboxWnd.h"
#include "UI/RuneSystem/UIRuneSystemWnd.h"
#include "UI/Shop/UIMerchantItemMyShopWnd.h"
#include "UI/Shop/UIMerchantItemPurchaseMSGWnd.h"
#include "UI/Shop/UIMerchantItemPurchaseWnd.h"
#include "UI/Shop/UIMerchantItemShopWnd.h"
#include "UI/Shop/UIMerchantItemWnd.h"
#include "UI/Shop/UIMerchantMirrorItemWnd.h"
#include "UI/Shop/UIMerchantShopMakeWnd.h"
#include "UI/Shop/UInCash_CallWnd.h"
#include "UI/Shortcuts/UIShortCutWnd.h"
#include "UI/Skill/UISkillDescribeWnd.h"
#include "UI/Skill/UISkillListWnd.h"
#include "UI/Skill/UISkillNameChangeWnd.h"
#include "UI/Status/UIStatusWnd.h"
#include "UI/StylingShop/UIStylingShopWnd.h"
#include "UI/Achievement/UIAchWnd.h"
#include "UI/Shop/UIBartermarketWnd.h"
#include "UI/Macro/UICaptchaPreviewWnd.h"
#include "UI/Macro/UICaptchaRegisterWnd.h"
#include "UI/Items/UIChangeMaterialWnd.h"
#include "UI/Events/UICheckAttendanceWnd.h"
#include "UI/Items/UIGradeEnchantWnd.h"
#include "UI/GameSettings/UIHotkeyGuideWnd.h"
#include "UI/Items/UIItemReformWnd.h"
#include "UI/Items/UILapineScrollBar.h"
#include "UI/Items/UILapineUpgradeBoxWnd.h"
#include "UI/Macro/UIMacroBlackListCheckWnd.h"
#include "UI/Macro/UIMacroDetectorWnd.h"
#include "UI/Macro/UIMacroUserInfoWnd.h"
#include "UI/Items/UIPreviewEquipWnd.h"
#include "UI/Items/UIRefiningWnd.h"
#include "UI/Repute/UIReputeWnd.h"
#include "UI/Text/UIRoundBoxTooltipWnd.h"
#include "UI/Dialogs/UIAccountLimitedToolWnd.h"
#include "UI/Buttons/UIBalloonOpenBtn.h"
#include "UI/Shop/UIBank_NewWnd.h"
#include "UI/Status/UIBasicInfoWnd.h"
#include "UI/GameSettings/UIBattleMsgOptionWnd.h"
#include "UI/Login/UIChangeNameWnd.h"
#include "UI/Items/UICollectionSystemWnd.h"
#include "UI/Skill/UIDebuffRemoveWnd.h"
#include "UI/GameSettings/UIEscOptionWnd.h"
#include "UI/Status/UIHomunInfoWnd.h"
#include "UI/Status/UIJobListWnd.h"
#include "UI/Login/UILoginOTPWnd.h"
#include "UI/Login/UILoginWnd.h"
#include "UI/Login/UIMakeCharWnd.h"
#include "UI/Status/UIMerInfoWnd.h"
#include "UI/CashShop/UIMileageWnd.h"
#include "UI/Dialogs/MessageBoxType.h"
#include "UI/Monster/UIMonsterDisplayWnd.h"
#include "UI/Monster/UIMonsterInfoWnd.h"
#include "UI/Navigation/UINavigationHelpWnd.h"
#include "UI/Login/UINewMakeCharWnd.h"
#include "UI/Skill/UINewSkillListWnd.h"
#include "UI/Dialogs/UINoteWnd.h"
#include "UI/Dialogs/UINoticeWnd.h"
#include "UI/Rodex/UIOpenMailBoxWnd.h"
#include "UI/Events/UIOpenRoulletteWnd.h"
#include "UI/Party/UIPartyBookingHelpWnd.h"
#include "UI/Status/UIPetEvolutionWnd.h"
#include "UI/Status/UIPetInfoWnd.h"
#include "UI/Dialogs/UIRPImageWnd.h"
#include "UI/Dialogs/UIRPImageWnd2.h"
#include "UI/Status/UIRebirthWnd.h"
#include "UI/Replay/UIReplayControlWnd.h"
#include "UI/Replay/UIReplayRECControlWnd.h"
#include "UI/Rodex/UIRodexContentsWnd.h"
#include "UI/Items/UISecondCostumeWnd.h"
#include "UI/Party/UISeekPartyMBWnd.h"
#include "UI/Party/UISeekPartyWnd.h"
#include "UI/Login/UISelCharForUServerWnd.h"
#include "UI/Replay/UISelectReplayDataWnd.h"
#include "UI/Login/UISelectServerWnd.h"
#include "UI/Navigation/UIShowWarpWnd.h"
#include "UI/Dialogs/UITransMenuWnd.h"
#include "UI/Dialogs/UIVideoWnd.h"
#include "UI/Edit/ItemFilterEnums.h"
#include "UI/GameSettings/UIViewCameraInfoWnd.h"

namespace {
#pragma pack(push, 1)
struct AddFriendPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ char name[24];
};

struct BankingCheckPacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint32_t aid;
};

struct HeaderOnlyPacket {
  /* 0000 */ std::int16_t id;
};

struct ShortcutRotatePacket {
  /* 0000 */ std::int16_t id;
  /* 0002 */ std::uint16_t option;
  /* 0004 */ unsigned char row;
};
#pragma pack(pop)

static_assert(sizeof(BankingCheckPacket) == 6);
static_assert(sizeof(ShortcutRotatePacket) == 5);
static_assert(sizeof(AddFriendPacket) == 26);
static_assert(offsetof(AddFriendPacket, name) == 2);
}

// GLOBAL: gl_24525
template <>
CMiniPartyWndAreaMgr* Singleton<CMiniPartyWndAreaMgr>::s_instance = nullptr;

// OFFSET: 0x0049E310
// FUNCTION: fn_49178
// GLOBAL: gl_24366
UIWindowMgr g_windowMgr;

// STRING: st_04179
static const char g_windowManagerDiagnosticFile[] = "C:\\repositories\\RagnarokClient\\RagnarokClient\\UIWindowMgr.cpp";

// GLOBAL: gl_24696
RenderDiagnostic g_renderDiagnostic = {0, ""};

// OFFSET: 0x00A8C200
// FUNCTION: fn_17130
void UIWindowMgr::ForgetWindowReferences(UIWindow* removed) {
  if (this->inputWindow && (this->inputWindow == removed || this->inputWindow->IsDescendantOf(removed))) {
    this->inputWindow = nullptr;
  }

  if (this->focusWindow && (this->focusWindow == removed || this->focusWindow->IsDescendantOf(removed))) {
    this->focusWindow = nullptr;
  }

  if (this->previousMouseWnd && (this->previousMouseWnd == removed || this->previousMouseWnd->IsDescendantOf(removed))) {
    this->previousMouseWnd = nullptr;
  }

  if (this->dropDownBoxWnd && this->dropDownBoxWnd == removed) {
    this->dropDownBoxWnd = nullptr;
  }

  if (this->keyboardCommandRootWnd && (this->keyboardCommandRootWnd == removed || this->keyboardCommandRootWnd->IsDescendantOf(removed))) {
    this->keyboardCommandRootWnd = nullptr;
  }
}

// OFFSET: 0x00AA5E90
// FUNCTION: fn_17226
void UIWindowMgr::DeferDeletion(UIWindow* window) {
  if (!window) {
    return;
  }

  this->ForgetWindowReferences(window);
  this->deferredDeletion.insert(window);
  window->Show(WINDOW_HIDDEN);
}

// OFFSET: 0x00AA73B0
// FUNCTION: fn_17238
void UIWindowMgr::DrawWindows() {
  BalloonRectangle rectangle;

  this->DrawBottomWindows();

  for (auto entry = this->rendered.begin(); entry != this->rendered.end(); ++entry) {
    UIWindow* window = *entry;
    if (window->geometry.visible != 0 && (this->macroBlackListCheckWnd == nullptr || window->geometry.id == WID_MACROBLACKLISTCHECKWND)) {
      g_renderDiagnostic.line = 3783;
      g_renderDiagnostic.file = g_windowManagerDiagnosticFile;
      if (window->geometry.id == WID_MERCHANTSHOPTITLE) {
        window->Invalidate();
      }

      g_renderDiagnostic.line = 3811;
      g_renderDiagnostic.file = g_windowManagerDiagnosticFile;
      window->Update(0);
      g_renderDiagnostic.line = 3815;
      g_renderDiagnostic.file = g_windowManagerDiagnosticFile;
      if (window->GetTransBoxInfo(&rectangle) == true) {
        DrawAlphaRectangle(rectangle.x, rectangle.y, rectangle.width, rectangle.height, rectangle.color);
        g_renderDiagnostic.line = 3823;
        g_renderDiagnostic.file = g_windowManagerDiagnosticFile;
      } else if (window->GetCustomTransBoxInfo(&rectangle) == true) {
        window->DrawTransBox();
        g_renderDiagnostic.line = 3829;
        g_renderDiagnostic.file = g_windowManagerDiagnosticFile;
      }

      if (window == this->roMapWnd) {
        this->roMapWnd->DrawWorld();
      }

      g_renderDiagnostic.line = 3835;
      g_renderDiagnostic.file = g_windowManagerDiagnosticFile;
      if (window->m_cached == 1) {
        CTexture* texture = window->m_texture;
        if (texture != nullptr) {
          texture->Draw(window->geometry.x, window->geometry.y, window->geometry.width, window->geometry.height, window->Color());
        }
        g_renderDiagnostic.line = 3844;
        g_renderDiagnostic.file = g_windowManagerDiagnosticFile;
      } else {
        CDC* surface = window->geometry.surface;
        surface->Draw(
          window->geometry.x, window->geometry.y, window->geometry.width, window->geometry.height, window->Color()
        );
        g_renderDiagnostic.line = 3850;
        g_renderDiagnostic.file = g_windowManagerDiagnosticFile;
      }
      window->FlushPrimitives();
      g_renderDiagnostic.line = 3860;
      g_renderDiagnostic.file = g_windowManagerDiagnosticFile;
      g_cooldownOwner->SubmitNormal();
      g_renderDiagnostic.line = 3866;
      g_renderDiagnostic.file = g_windowManagerDiagnosticFile;
      if (window == this->roulletteWnd) {
        g_rouletteMgr->Draw();
      }

      g_renderDiagnostic.line = 3873;
      g_renderDiagnostic.file = g_windowManagerDiagnosticFile;
      window->DrawOnTop();
      g_renderDiagnostic.line = 3877;
      g_renderDiagnostic.file = g_windowManagerDiagnosticFile;
    }
  }

  g_renderDiagnostic.line = 3886;
  g_renderDiagnostic.file = g_windowManagerDiagnosticFile;
}

// OFFSET: 0x00AA7670
// FUNCTION: fn_48729
void UIWindowMgr::DrawBottomWindows() {
  for (auto overlay = this->bottomWindows.begin(); overlay != this->bottomWindows.end(); ++overlay) {
    overlay->second->Update(0);
    CDC* surface = overlay->second->geometry.surface;
    surface->Draw(
      overlay->second->geometry.x, overlay->second->geometry.y, overlay->second->geometry.width,
      overlay->second->geometry.height, overlay->second->Color()
    );
  }
}

// OFFSET: 0x00A94FD0
// FUNCTION: fn_17179
void UIWindowMgr::InitializeReplayPolicy() {
  for (int i = 0; i < 10041; ++i) {
    this->policy[i] = {};
    this->policy[i].actions[3] = 1;
  }

  this->policy[15].actions[3] = 0;
  this->policy[16].actions[3] = 0;
  this->policy[17].actions[3] = 0;
  this->policy[22].actions[3] = 0;
  this->policy[23].actions[3] = 0;
  this->policy[24].actions[3] = 0;
  this->policy[25].actions[3] = 0;
  this->policy[27].actions[3] = 0;
  this->policy[28].actions[3] = 0;
  this->policy[31].actions[3] = 0;
  this->policy[32].actions[3] = 0;
  this->policy[35].actions[3] = 0;
  this->policy[39].actions[3] = 0;
  this->policy[41].actions[3] = 0;
  this->policy[43].actions[3] = 1;
  this->policy[44].actions[3] = 0;
  this->policy[45].actions[3] = 0;
  this->policy[56].actions[3] = 0;
  this->policy[70].actions[3] = 0;
  this->policy[73].actions[3] = 0;
  this->policy[74].actions[3] = 0;
  this->policy[79].actions[3] = 0;
  this->policy[80].actions[3] = 0;
  this->policy[88].actions[3] = 0;
  this->policy[90].actions[3] = 0;
  this->policy[94].actions[3] = 0;
  this->policy[99].actions[3] = 0;
  this->policy[100].actions[3] = 0;
  this->policy[105].actions[3] = 0;
  this->policy[107].actions[3] = 0;
  this->policy[109].actions[3] = 0;
  this->policy[110].actions[3] = 0;
  this->policy[111].actions[3] = 0;
  this->policy[113].actions[3] = 0;
  this->policy[119].actions[3] = 0;
  this->policy[125].actions[3] = 0;
  this->policy[160].actions[3] = 1;
  this->policy[161].actions[3] = 1;
  this->policy[174].actions[3] = 0;
  this->policy[176].actions[3] = 0;
  this->policy[178].actions[3] = 0;
  this->policy[177].actions[3] = 0;
  this->policy[179].actions[3] = 0;
  this->policy[203].actions[3] = 0;
  this->policy[157].actions[3] = 0;
  this->policy[209].actions[3] = 0;
  this->policy[210].actions[3] = 0;
  this->policy[275].actions[3] = 0;
  this->policy[315].actions[3] = 0;
  this->policy[8].actions[5] = 1;
  this->policy[22].actions[5] = 1;
  this->policy[23].actions[5] = 1;
  this->policy[24].actions[5] = 1;
  this->policy[31].actions[5] = 1;
  this->policy[10011].actions[5] = 1;
  this->policy[33].actions[5] = 1;
  this->policy[40].actions[5] = 1;
  this->policy[41].actions[5] = 1;
  this->policy[42].actions[5] = 1;
  this->policy[43].actions[5] = 1;
  this->policy[44].actions[5] = 1;
  this->policy[160].actions[5] = 1;
  this->policy[161].actions[5] = 1;
  this->policy[174].actions[5] = 1;
  this->policy[175].actions[5] = 1;
  this->policy[178].actions[5] = 1;
  this->policy[36].actions[5] = 1;
  this->policy[159].actions[5] = 1;
  this->policy[80].actions[5] = 1;
  this->policy[1].actions[6] = 1;
  this->policy[4].actions[6] = 1;
  this->policy[15].actions[6] = 1;
  this->policy[27].actions[6] = 1;
  this->policy[28].actions[6] = 1;
  this->policy[31].actions[6] = 1;
  this->policy[10011].actions[6] = 1;
  this->policy[41].actions[6] = 1;
  this->policy[55].actions[6] = 1;
  this->policy[56].actions[6] = 1;
  this->policy[84].actions[6] = 1;
  this->policy[88].actions[6] = 1;
  this->policy[100].actions[6] = 1;
  this->policy[101].actions[6] = 1;
  this->policy[113].actions[6] = 1;
  this->policy[116].actions[6] = 1;
  this->policy[120].actions[6] = 1;
  this->policy[121].actions[6] = 1;
  this->policy[128].actions[6] = 1;
  this->policy[125].actions[6] = 1;
  this->policy[130].actions[6] = 1;
  this->policy[145].actions[6] = 1;
  this->policy[168].actions[6] = 1;
  this->policy[169].actions[6] = 1;
  this->policy[174].actions[6] = 1;
  this->policy[181].actions[6] = 1;
  this->policy[191].actions[6] = 1;
  this->policy[203].actions[6] = 1;
  this->policy[16].actions[7] = 1;
  this->policy[17].actions[7] = 1;
  this->policy[23].actions[7] = 1;
  this->policy[24].actions[7] = 1;
  this->policy[25].actions[7] = 1;
  this->policy[28].actions[7] = 1;
  this->policy[31].actions[7] = 1;
  this->policy[10011].actions[7] = 1;
  this->policy[32].actions[7] = 1;
  this->policy[33].actions[7] = 1;
  this->policy[35].actions[7] = 1;
  this->policy[39].actions[7] = 1;
  this->policy[41].actions[7] = 1;
  this->policy[43].actions[7] = 1;
  this->policy[44].actions[7] = 1;
  this->policy[45].actions[7] = 1;
  this->policy[70].actions[7] = 1;
  this->policy[73].actions[7] = 1;
  this->policy[74].actions[7] = 1;
  this->policy[79].actions[7] = 1;
  this->policy[80].actions[7] = 1;
  this->policy[94].actions[7] = 1;
  this->policy[105].actions[7] = 1;
  this->policy[107].actions[7] = 1;
  this->policy[109].actions[7] = 1;
  this->policy[110].actions[7] = 1;
  this->policy[111].actions[7] = 1;
  this->policy[119].actions[7] = 1;
  this->policy[161].actions[7] = 1;
  this->policy[174].actions[7] = 1;
  this->policy[176].actions[7] = 1;
  this->policy[178].actions[7] = 1;
  this->policy[177].actions[7] = 1;
  this->policy[179].actions[7] = 1;
  this->policy[203].actions[7] = 1;
  this->policy[157].actions[7] = 1;
  this->policy[209].actions[7] = 1;
  this->policy[210].actions[7] = 1;
  this->policy[321].actions[7] = 1;
  this->policy[322].actions[7] = 1;
  this->policy[307].actions[7] = 1;
  this->policy[247].actions[7] = 1;
  this->policy[316].actions[7] = 1;
}

// OFFSET: 0x00AA5F70
// FUNCTION: fn_17227
UIWindow* UIWindowMgr::LookupWindow(WindowId id) {
  if (g_replayAnimationScaling != 0 && id == WID_REPLAYMESSAGEBOXWND) {
    return this->replayMessageBoxWnd;
  }

  switch (id) {
  case WID_LOGINWND:
    return this->loginWnd;
  case WID_LOGINOTPWND:
    return this->loginOTPWnd;
  case WID_CHATWND:
    return this->chatWnd;
  case WID_CHATROOMMAKEWND:
    return this->chatRoomMakeWnd;
  case WID_CHATROOMCHANGEWND:
    return this->chatRoomChangeWnd;
  case WID_CHATROOMWND:
    return this->chatRoomWnd;
  case WID_MESSENGERGROUPWND:
    return this->messengerGroupWnd;
  case WID_SKILLLISTWND:
    return this->skillListWnd;
  case WID_GUILDMEMBERMANAGEWND:
    return this->guildMemberManageWnd;
  case WID_GUILDINFOMANAGEWND:
    return this->guildInfoManageWnd;
  case WID_PETINFOWND:
    return this->petInfoWnd;
  case WID_GUILDSKILLWND:
    return this->guildSkillWnd;
  case WID_PROHIBITLISTWND:
    return this->prohibitListWnd;
  case WID_HOMUNINFOWND:
    return this->homunInfoWnd;
  case WID_SKILLLISTWND_SKILLTAB_0:
    return this->homunculusSkillWnd;
  case WID_MERINFOWND:
    return this->mercenaryInfoWnd;
  case WID_SKILLLISTWND_SKILLTAB_1:
    return this->mercenarySkillWnd;
  case WID_ITEMSTOREWND:
    return this->itemStoreWnd;
  case WID_COLLECTIONSYSTEMWND:
    return this->collectionSystemWnd;
  case WID_QUESTDISPLAY:
    return this->questDisplayWnd;
  case WID_NAVIGATIONV4WND:
    return this->navigationWnd;
  case WID_CLANINFOMANAGEWND:
    return this->clanInfoManageWnd;
  case WID_GUILD_STORAGE_LOG:
    return this->guildStorageLogWnd;
  case WID_MINIMAPWND:
    return this->miniMapWnd;
  case WID_NEWSELECTCHARWND:
    return this->newSelectCharWnd;
  case WID_BANK_NEWWND:
    return this->bankNewWnd;
  case WID_EDITCTRLWND:
    return this->editCtrlWnd;
  case WID_CAPTCHAREGISTERWND:
    return this->captchaRegisterWnd;
  case WID_MACRODETECTORWND:
    return this->macroDetectorWnd;
  case WID_MACROREPORTERWND:
    return this->macroReporterWnd;
  case WID_MACROUSERINFOWND:
    return this->macroUserInfoWnd;
  case WID_CAPTCHAPREVIEWWND:
    return this->captchaPreviewWnd;
  case WID_MINIPARTYWND:
    if (!this->snapExcluded.empty()) {
      return this->snapExcluded.front();
    }
    [[fallthrough]];
  case WID_CASHSHOP_WND:
    return this->cashShopWnd;
  case WID_TIPBOXWND:
    return this->tipboxWnd;
  case WID_RPIMAGEWND2:
    return this->rpImageWnd2;
  case WID_MACROBLACKLISTCHECKWND:
    return this->macroBlackListCheckWnd;
  case WID_WAITDBSAVEWND:
    return this->waitDBSaveWnd;
  default: {
    const auto found = this->windows.find(id);
    return found != this->windows.end() ? found->second : nullptr;
  }
  }
}

// OFFSET: 0x00AA6430
// FUNCTION: fn_17228
void UIWindowMgr::OnChatWndCreated() {
}

// OFFSET: 0x00AA1800
// FUNCTION: fn_17209
void UIWindowMgr::ResetWindows() {
  this->windows.clear();
  this->previousMouseWnd = nullptr;
  this->inputWindow = nullptr;
  this->focusWindow = nullptr;
  this->chatWnd = nullptr;
  this->loadingWnd = 0;
  this->basicInfoWnd = 0;
  this->itemWnd = 0;
  this->equipWnd = 0;
  this->nCashWnd = 0;
  this->statusWnd = 0;
  this->minimapZoomWnd = 0;
  this->itemDropCntWnd = nullptr;
  this->sayDialogWnd = 0;
  this->sayDialogOverlayWnd = 0;
  this->choose3Wnd = 0;
  this->itemIdentifyWnd = 0;
  this->itemCompositionWnd = 0;
  this->chooseWarpWnd = 0;
  this->menuWnd = 0;
  this->comboBoxWnd = 0;
  this->itemCollectionWnd = 0;
  this->comboBoxIDWnd = 0;
  this->itemCollectionComparisonWnd = 0;
  this->combinedCardItemCollectionWnd = 0;
  this->itemParamChangeDisplayWnd = 0;
  this->skillDescribeWnd = nullptr;
  this->quitWnd = 0;
  this->restartWnd = 0;
  this->cardItemIllustWnd = 0;
  this->notifyLevelUpWnd = 0;
  this->notifyJobLevelUpWnd = 0;
  this->notifyQuestWnd = 0;
  this->nCashCallWnd = 0;
  this->itemShopWnd = 0;
  this->itemShopWnd2 = 0;
  this->itemPurchaseWnd = 0;
  this->itemSellWnd = 0;
  this->itemSellWnd2 = 0;
  this->chooseSellBuyWnd = 0;
  this->paraItemShopWnd = 0;
  this->paraItemPurchaseWnd = 0;
  this->chatRoomMakeWnd = nullptr;
  this->chatRoomChangeWnd = nullptr;
  this->chatRoomWnd = nullptr;
  this->passwordWnd = 0;
  this->exchangeAcceptWnd = 0;
  this->itemStoreWnd = nullptr;
  for (int i = 0; i < 7; ++i) {
    this->itemStoreTabWnds[i] = 0;
  }
  this->itemStoreLastTabWnd = 0;
  this->itemStoreFindWnd = 0;
  this->skillListWnd = nullptr;
  this->messengerGroupWnd = nullptr;
  this->joinPartyAcceptWnd = 0;
  this->coupleAcceptWnd = 0;
  this->starPlaceAcceptWnd = 0;
  this->mixAcceptWnd = 0;
  this->yourItemWnd = 0;
  this->babyAcceptWnd = 0;
  this->babyAcceptWnd2 = 0;
  this->joinGuildAcceptWnd = 0;
  this->allyGuildAcceptWnd = 0;
  this->shortCutWnd = nullptr;
  this->tipOfTheDayWnd = 0;
  this->merchantItemWnd = 0;
  this->merchantMirrorItemWnd = nullptr;
  this->merchantShopMakeWnd = 0;
  this->merchantItemShopWnd = 0;
  this->merchantItemPurchaseWnd = 0;
  this->merchantItemMyShopWnd = 0;
  this->candidateWnd = 0;
  this->compositionWnd = 0;
  this->keyStrokeWnd = 0;
  this->partySettingWnd = 0;
  this->skillNameChangeWnd = 0;
  this->npcEditDialogWnd = 0;
  this->npcTextEditDialogWnd = 0;
  this->notifyItemObtainWnd = 0;
  this->guildInfoManageWnd = nullptr;
  this->guildMemberManageWnd = nullptr;
  this->guildPositionManageWnd = 0;
  this->guildSkillWnd = nullptr;
  this->guildBanishedMemberWnd = 0;
  this->guildNoticeWnd = 0;
  this->guildTotalInfoWnd = 0;
  this->friendOptionWnd = 0;
  this->guildLeaveReasonDescWnd = 0;
  this->guildBanReasonDescWnd = 0;
  this->illustWnd = 0;
  for (int i = 0; i < 10; ++i) {
    this->multiIllustWnds[i] = 0;
  }
  this->petInfoWnd = nullptr;
  this->petEggListWnd = 0;
  this->petTamingDeceiveWnd = 0;
  this->itemRepairWnd = 0;
  this->makingArrowListWnd = 0;
  this->selectCartWnd = 0;
  this->emotionWnd = 0;
  this->cashEmotionListWnd = 0;
  this->bookWnd = 0;
  this->joinFriendAcceptWnd = 0;
  this->homunInfoWnd = nullptr;
  this->homunculusSkillWnd = nullptr;
  this->mercenaryInfoWnd = nullptr;
  this->mercenarySkillWnd = nullptr;
  this->autoMessageWnd = 0;
  this->secondPasswordInputWnd = 0;
  this->secondPasswordEditWnd = 0;
  this->newSelectCharWnd = nullptr;
  this->selCharForUServerWnd = nullptr;
  this->rebirthWnd = 0;
  this->subChatHistoryWnd = nullptr;
  this->secondSubChatHistoryWnd = nullptr;
  this->subChatMiniWnd = nullptr;
  this->battleMsgOptionWnd = 0;
  this->memorialDunWnd = 0;
  this->otherEquipWnd = 0;
  this->roMapWnd = 0;
  this->hotkeyWnd = 0;
  this->escOptionWnd = 0;
  this->buyingShopMakeWnd = 0;
  this->buyingShopMirrorItemWnd = nullptr;
  this->buyingShopMyItemsWnd = 0;
  this->buyingShopItemsWnd = 0;
  this->buyingShopPurchaseWnd = 0;
  this->monsterDisplayWnd = 0;
  this->retainedWindows.clear();
  this->seekPartyWnd = 0;
  this->seekPartyMessageWnd = 0;
  this->jobListWnd = 0;
  this->seekPartyListWnd = 0;
  this->partyBookingHelpWnd = 0;
  this->collectionSystemWnd = nullptr;
  this->replayRecordControlWnd = nullptr;
  this->unknown_01D8 = 0;
  this->questDisplayWnd = nullptr;
  this->navigationWnd = nullptr;
  this->unknown_0440 = 0;
  this->clanInfoManageWnd = nullptr;
  this->bankNewWnd = nullptr;
  this->messageBoxes.clear();
  this->guildStorageLogWnd = nullptr;
  this->weaponRefineWnd = 0;
  this->makeTargetProcessWnd = 0;
  this->makeTargetListWnd = 0;
  this->secondCostumeWnd = nullptr;
  this->openMailBoxWnd = 0;
  this->rodexInboxWnd = 0;
  this->rodexComposeWnd = 0;
  this->rodexContentsWnd = 0;
  this->guildHelperWnd = 0;
  this->guildTipWnd = 0;
  this->createGuildWnd = 0;
  this->openRoulletteWnd = 0;
  this->roulletteWnd = 0;
  this->hiddenWindows.clear();
  const bool hadNpcMarketWnd = this->paraResultWnd != nullptr;
  this->windowVisibilityState = WINDOW_VISIBILITY_UNINITIALIZED;
  this->miniMapWnd = nullptr;
  this->editCtrlWnd = nullptr;
  this->keyboardCommandRootWnd = nullptr;
  this->captchaRegisterWnd = nullptr;
  this->macroReporterWnd = nullptr;
  this->macroUserInfoWnd = nullptr;
  this->macroDetectorEditWnd = nullptr;
  this->draggedPartyMemberWnd = nullptr;
  this->cashShopWnd = nullptr;
  this->privateAirplaneWnd = nullptr;
  this->loginWnd = nullptr;
  this->tipboxWnd = nullptr;
  this->rpImageWnd2 = nullptr;
  this->partyInvitationToWnd = 0;
  this->barterMarketWnd = nullptr;
  this->barterItemPurchaseWnd = nullptr;
  this->expandedBarterMarketWnd = nullptr;
  this->expandedBarterItemPurchaseWnd = nullptr;
  this->registerPartyWnd = nullptr;
  this->advenPartyBoardWnd = nullptr;
  this->requestJoinPartyWnd = nullptr;
  this->applyForPartyWnd = nullptr;
  this->purchaseMirrorItemWnd = nullptr;
  this->createGuildAlternateWnd = 0;
  this->loginOTPWnd = nullptr;
  this->combinedCardItemCollectionComparisonWnd = 0;
  if (hadNpcMarketWnd) {
    if (CGameMode* mode = g_modeMgr.GetGameMode()) {
      mode->SendMsg(MM_NPC_MARKET_CLOSE, 0, 0, 0, 0);
    }
  }
  const bool hadRoundBoxTooltip = this->roundBoxTooltipWnd != nullptr;
  this->paraResultWnd = nullptr;
  this->makeTargetResultWnd = 0;
  this->prohibitListWnd = nullptr;
  this->spellListWnd = 0;
  if (hadRoundBoxTooltip) {
    this->roundBoxTooltipVisible = 0;
    this->roundBoxTooltipWnd = nullptr;
  }
  this->captchaPreviewWnd = nullptr;
  this->dropDownBoxWnd = nullptr;
  this->waitDBSaveWnd = nullptr;
}

// OFFSET: 0x00A88490
// FUNCTION: fn_17086
UIWindowMgr::UIWindowMgr()
    : modalCloseResponse(0), retainedPersistentWindow(false), changeNameWnd(nullptr), previousMouseX(-1), previousMouseY(-1),
      dropDownBoxWnd(nullptr), waitDBSaveWnd(nullptr) {
  this->ResetWindows();
  this->backgroundSurface = nullptr;
  this->screenWidth = 0;
  this->screenHeight = 0;
  this->chatInputText.assign("", 0);
  this->chatWndStatus = 1;
  this->chatWndHeight = 98;
  this->chatWndX = 0;
  this->chatWndY = 0;
  this->chatWndVisible = 1;
  this->minimapZoom = 1.0f;
  this->minimapMarkersVisible = 1;
  this->minimapColor = 0xAAFFFFFFu;
  this->drawCompass = 1;
  this->unknown_04F8 = 0;
  this->unknown_04F4 = 0;
  this->framesInvalidated = 0;
  this->compactCompositionLayout = g_language == LANGUAGE_JAPANESE;
  this->chatWndStickOn = 1;
  this->onStSubChat = 0;
  this->battleSubChatEnabled = 0;
  this->skillDescriptionVisible = 0;
  if (g_serviceType == ServiceKorea) {
    this->loginGridX = 0;
    this->loginGridY = -25;
  } else {
    this->loginGridX = 0;
    this->loginGridY = 0;
  }
  this->loginSidePanelOffset.x = 0;
  this->loginSidePanelOffset.y = 0;
  this->loginBottomPanelOffset.x = 0;
  this->loginBottomPanelOffset.y = 0;
  this->loginButtonPanelOffset.x = 0;
  this->loginButtonPanelOffset.y = 0;
  this->loginExtraPanelOffset.x = 0;
  this->loginExtraPanelOffset.y = 0;
  this->loginDragRegion = 0;
  this->gradeImageWidth = 203;
  this->gradeImageHeight = 115;
  this->gradeImageX = 0;
  this->gradeImageY = 0;
  this->windowHistory.clear();
  this->lastWindowId = -1;
  this->inputSuggestionsEnabled = 0;
  this->chatModeChanged = 1;
  this->windowVisibilityState = WINDOW_VISIBILITY_UNINITIALIZED;
  this->replayControlWnd = nullptr;
  this->replayRecordControlWnd = nullptr;
  this->replayMessageBoxWnd = nullptr;
  this->InitializeReplayPolicy();
  this->navigationWnd = nullptr;
  this->activeBrowser = nullptr;
  this->sharedBrowser = nullptr;
  this->currentHitUid = 0;
  this->previousHitUid = 0;
  this->roundBoxTooltipVisible = 0;
  this->macroDetectorWnd = nullptr;
  this->draggedPartyMemberWnd = nullptr;
  this->itemStoreWindowCount = 0;
  this->miniPartyWidth = 151;
  this->miniPartyHeight = 37;
}


// OFFSET: 0x00AA9E90
// FUNCTION: fn_17262
void UIWindowMgr::RemoveDraggedPartyMember() {
  UIDragMiniPartyWnd* transient = static_cast<UIDragMiniPartyWnd*>(this->draggedPartyMemberWnd);
  if (transient && transient->member.valid) {
    transient->geometry.state = 1;
    this->RetireWindow(this->draggedPartyMemberWnd);
    this->draggedPartyMemberWnd = nullptr;
  }
}

// OFFSET: 0x00AAB070
// FUNCTION: fn_17277
void UIWindowMgr::RefreshGameSettingOption(int option) {
  if (auto* settings = static_cast<CUIGameSettingsUI*>(this->LookupWindow(WID_GAMESETTINGSUI))) {
    settings->RefreshOption(option);
  }
}

// OFFSET: 0x00AAB090
// FUNCTION: fn_17278
void UIWindowMgr::RefreshGameSettings() {
  if (auto* settings = static_cast<CUIGameSettingsUI*>(this->LookupWindow(WID_GAMESETTINGSUI))) {
    settings->RefreshOptions();
  }
}

// OFFSET: 0x00AAB0B0
// FUNCTION: fn_17279
void UIWindowMgr::RefreshGameSettingHotkeys() {
  if (auto* settings = static_cast<CUIGameSettingsUI*>(this->LookupWindow(WID_GAMESETTINGSUI))) {
    settings->RefreshHotkeyTooltips();
  }
}

// OFFSET: 0x00AAB210
// FUNCTION: fn_49090
void UIWindowMgr::PollBrowsers() {
  PollBrowserWindows(this->browsers);
}

// OFFSET: 0x00A8F780
// FUNCTION: fn_49095
void UIWindowMgr::DestroyBrowsers() {
  for (std::map<HWND, CWebBrowser*>::iterator entry = this->browsers.begin(); entry != this->browsers.end(); ++entry) {
    delete entry->second;
    entry->second = nullptr;
  }
  this->browsers.clear();
  if (this->sharedBrowser) {
    delete this->sharedBrowser;
    this->sharedBrowser = nullptr;
  }
}

// OFFSET: 0x00AA66D0
// FUNCTION: fn_17233
void UIWindowMgr::DestroyAllWindows() {
  if (!this->modalWindows.empty() && this->modalWindows.back()) {
    this->modalCloseResponse = ID_CANCEL;
  }

  if (this->dropDownBoxWnd && this->dropDownBoxWnd->geometry.visible) {
    this->dropDownBoxWnd->Detach();
    this->dropDownBoxWnd->Show(WINDOW_HIDDEN);
  }

  for (std::list<UIWindow*>::iterator it = this->rendered.begin(); it != this->rendered.end(); ++it) {
    if (this->HasModalWindow() && this->persistentWindows.count(*it)) {
      this->retainedPersistentWindow = true;
      continue;
    }
    if (this->HasModalWindow()) {
      auto found = std::find(this->modalWindows.begin(), this->modalWindows.end(), *it);
      if (this->modalWindows.end() != found) {
        continue;
      }
    }
    UIWindow*& window = *it;
    if (this->persistentWindows.count(window)) {
      this->persistentWindows.erase(window);
    }
    window->StoreInfo();
    delete window;
    window = nullptr;
  }

  this->DestroyBrowsers();

  for (auto entry = this->bottomWindows.begin(); entry != this->bottomWindows.end();) {
    delete entry->second;
    entry = this->bottomWindows.erase(entry);
  }
  this->rendered.erase(this->rendered.begin(), this->rendered.end());
  this->retired.erase(this->retired.begin(), this->retired.end());
  this->snapRectangles.erase(this->snapRectangles.begin(), this->snapRectangles.end());
  this->messageBoxes.erase(this->messageBoxes.begin(), this->messageBoxes.end());
  this->ResetWindows();

  std::list<UIWindow*>& excluded = this->snapExcluded;
  for (std::list<UIWindow*>::iterator it = excluded.begin(); it != excluded.end(); ++it) {
    this->Destroy(*it);
    *it = nullptr;
  }
  excluded.clear();
}

bool ContainsValue(const std::deque<UIWindow*>& values, UIWindow* const& value);

// OFFSET: 0x00AA6B80
// FUNCTION: fn_17234
void UIWindowMgr::ClearMapWindows() {
  if (this->HasModalWindow()) {
    this->modalCloseResponse = ID_CANCEL;
  }

  this->SaveVisibleWindowIds();
  if (this->chatWnd) {
    if (this->dropDownBoxWnd && this->dropDownBoxWnd->geometry.visible) {
      this->dropDownBoxWnd->Detach();
      this->dropDownBoxWnd->Show(WINDOW_HIDDEN);
    }

    for (auto entry = this->rendered.begin(); entry != this->rendered.end();) {
      bool unregistered = true;
      for (int index = 0; index < this->retainedWindows.size(); ++index) {
        if (*entry == this->retainedWindows[index]) {
          unregistered = false;
        }
      }
      if (!unregistered) {
        ++entry;
        continue;
      }

      UIWindow*& window = *entry;
      if (this->chatWnd == window || window == this->macroDetectorWnd || window->geometry.id == WID_WHISPERWND) {
        ++entry;
        continue;
      }

      if (window == static_cast<UIWindow*>(this->memorialDunWnd) && g_session.memorialWindowOpen != 0) {
        g_session.memorialWindowX = window->geometry.x;
        g_session.memorialWindowY = window->geometry.y;
      }

      const bool hasModal = !this->modalWindows.empty();
      if ((hasModal ? this->modalWindows.back() : nullptr) && this->persistentWindows.count(window)) {
        this->retainedPersistentWindow = true;
        ++entry;
        continue;
      }
      if ((hasModal ? this->modalWindows.back() : nullptr) && ContainsValue(this->modalWindows, window)) {
        ++entry;
        continue;
      }

      if (this->persistentWindows.count(window)) {
        this->persistentWindows.erase(window);
      }
      window->StoreInfo();
      delete window;
      entry = this->rendered.erase(entry);
    }

    for (auto entry = this->retired.begin(); entry != this->retired.end();) {
      bool unregistered = true;
      for (int index = 0; index < this->retainedWindows.size();) {
        UIWindow* const retained = this->retainedWindows[index];
        ++index;
        if (*entry == retained) {
          unregistered = false;
        }
      }
      if (!unregistered || this->chatWnd == *entry) {
        ++entry;
        continue;
      }

      entry = this->retired.erase(entry);
    }

    for (auto entry = this->snapRectangles.begin(); entry != this->snapRectangles.end();) {
      if (this->chatWnd != entry->first) {
        entry = this->snapRectangles.erase(entry);
      } else {
        ++entry;
      }
    }

    UINewChatWnd* savedChatWnd = nullptr;
    UISubChatHisWnd* savedSubChatHistoryWnd = nullptr;
    UISubChatMiniWnd* savedSubChatMiniWnd = nullptr;
    UISubChatHisWnd* savedSecondSubChatHistoryWnd = nullptr;
    if (this->subChatHistoryWnd) {
      savedSubChatHistoryWnd = this->subChatHistoryWnd;
    }
    if (this->secondSubChatHistoryWnd) {
      savedSecondSubChatHistoryWnd = this->secondSubChatHistoryWnd;
    }
    if (this->subChatMiniWnd) {
      savedSubChatMiniWnd = this->subChatMiniWnd;
    }
    if (this->chatWnd) {
      savedChatWnd = this->chatWnd;
    }

    std::map<int, UIWindow*> savedWindows(this->retainedWindows);
    this->ResetWindows();
    this->chatWnd = savedChatWnd;
    this->subChatHistoryWnd = savedSubChatHistoryWnd;
    this->subChatMiniWnd = savedSubChatMiniWnd;
    this->secondSubChatHistoryWnd = savedSecondSubChatHistoryWnd;
    this->retainedWindows = savedWindows;

    for (auto entry = this->snapExcluded.begin(); entry != this->snapExcluded.end(); ++entry) {
      this->Destroy(*entry);
      *entry = nullptr;
    }
    this->snapExcluded.clear();
  } else {
    this->DestroyAllWindows();
  }
}

// OFFSET: 0x00A89E80
// FUNCTION: fn_49182
ModalWindowStack::~ModalWindowStack() = default;

// OFFSET: 0x00A8A1C0
// FUNCTION: fn_17099
UIWindowMgr::~UIWindowMgr() {
  CMiniPartyWndAreaMgr::GetInstance();
  if (Singleton<CMiniPartyWndAreaMgr>::s_instance) {
    delete Singleton<CMiniPartyWndAreaMgr>::s_instance;
    Singleton<CMiniPartyWndAreaMgr>::s_instance = nullptr;
  }

  this->DestroyAllWindows();
  if (this->backgroundSurface) {
    delete this->backgroundSurface;
    this->backgroundSurface = nullptr;
  }
  this->ClearSavedRectangles();
}

// OFFSET: 0x00A8C690
// FUNCTION: fn_49128
void UIWindowMgr::ClearSavedRectangles() {
  for (auto it = this->savedRectangles.begin(); it != this->savedRectangles.end(); ++it) {
    delete it->second;
  }
  this->savedRectangles.erase(this->savedRectangles.begin(), this->savedRectangles.end());
}

// OFFSET: 0x00A8B0A0
// FUNCTION: fn_17121
void UIWindowMgr::SelectWhisperName(const char* name) {
  if (!name) {
    return;
  }

  int index = 0;
  bool found = false;
  if (!this->chatWnd) {
    return;
  }

  std::vector<std::string>& names = this->chatWnd->m_whisperEdit->history;
  for (std::vector<std::string>::iterator it = names.begin(); it != names.end(); ++it) {
    if (*it == name) {
      found = true;
      break;
    }
    ++index;
  }

  if (!found) {
    names.push_back(std::string(name));
  }

  this->chatWnd->m_whisperEdit->historyIndex = index;
  this->chatWnd->SendMsg(this->chatWnd->m_whisperEdit, UM_COMBOBOX_SELECTED, index, 0, 0, 0);
}

// GLOBAL: gl_25163
const char* g_newWhisperWave = "..\\..\\BGM\\Msg_NewMsg.wav";

// OFFSET: 0x00A8B3D0
// FUNCTION: fn_17123
int UIWindowMgr::ShowWhisperFrom(const char* name, const char* text, int color, std::uint32_t accountId) {
  const int isFriend = g_session.IsFriendName(name) != 0;
  int shown = 0;
  if (
    (g_session.m_autoOpenWhisperWindow != 0 && !static_cast<char>(isFriend)) || (g_session.m_autoOpenFriendWhisperWindow != 0 && static_cast<char>(isFriend))
  ) {
    const char* label = nullptr;
    if (isFriend) {
      label = LookupMessage(MSI_FRIEND);
    } else if (g_session.IsGuildMemberCharacter(accountId)) {
      label = "GuildMember";
    } else if (g_session.HasSimilarFriendName(name)) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ID_WARNING)), 0xFFFF, 0, 0, 0);
    } else if (g_session.HasSimilarGuildMemberName(name)) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_ID_WARNING_GUILD)), 0xFFFF, 0, 0, 0);
    }

    shown = this->SendNotice(
      UIM_MAKE_WHISPER_WINDOW, reinterpret_cast<std::intptr_t>(name), reinterpret_cast<std::intptr_t>(label),
      reinterpret_cast<std::intptr_t>(g_session.GetCharacterCode(accountId).c_str()), 0, 0
    );
    if (shown) {
      if (ResourceMgr::Instance().Exists(g_newWhisperWave)) {
        g_soundMgr->PlayWave(g_newWhisperWave, 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      } else if (g_session.m_whisperOpenSound != 0) {
        g_soundMgr->PlayWave("버튼소리.wav", 0.0f, 0.0f, 0.0f, 250, 40, 1.0f, 0);
      }
    }
  }

  if (std::strcmp(name, g_session.DecodePlayerName()) == 0) {
    return 0;
  }

  if (g_session.m_autoOpenWhisperWindow != 0 && shown) {
    g_windowMgr.AddWhisperName(name);
  }

  if (const auto entry = this->whisperWindows.find(name); entry != this->whisperWindows.end()) {
    UIWindow* window = entry->second;
    window->SendMsg(nullptr, UM_ADDCHAT, reinterpret_cast<std::intptr_t>(text), color, 2, 0);
    [&](UIWindowMgr& mgr, UIWindow* window) {
      if (!window || (mgr.roMapWnd != nullptr && mgr.navigationWnd != window)) {
        return;
      }

      if (mgr.LookupWindow(WID_NEWMAKECHARWND) || mgr.LookupWindow(WID_MAKECHARWND) || mgr.LookupWindow(WID_SECONDPASSWORDINPUTWND) || mgr.LookupWindow(WID_SECONDPASSWORDEDITWND)) {
        return;
      }

      const int id = window->geometry.id;
      int companion = -1;

      if (id == WID_ITEMCOLLECTIONWND) {
        companion = 234;
      }
      if (id == WID_COMBINEDCARDITEMCOLLECTIONWND) {
        companion = 250;
      }

      if (companion != -1) {
        for (auto it = mgr.rendered.begin(); it != mgr.rendered.end(); ++it) {
          if ((*it)->geometry.id == companion) {
            [&](UIWindowMgr& mgr, std::list<UIWindow*>::iterator entry) {

              UIWindow* window = *entry;

              mgr.rendered.erase(entry);

              mgr.rendered.push_back(window);

            }(mgr, it);
            break;
          }
        }
      }

      const auto end = mgr.rendered.end();
      const auto entry = std::find(mgr.rendered.begin(), end, window);

      if (entry != end) {
        mgr.rendered.erase(entry);
        mgr.rendered.push_back(window);
      }
    }(*this, window);
    return 1;
  }
  return 0;
}

// OFFSET: 0x00A919E0
// FUNCTION: fn_51978
UIWindow* UIWindowMgr::FindWhisperWindow(const char* name) {
  const auto found = this->whisperWindows.find(name);
  return found != this->whisperWindows.end() ? found->second : nullptr;
}

// OFFSET: 0x00A8B240
// FUNCTION: fn_17122
void UIWindowMgr::AddWhisperName(const char* name) {
  if (!this->chatWnd) {
    return;
  }

  std::vector<std::string>& names = this->chatWnd->m_whisperEdit->history;
  for (std::vector<std::string>::iterator it = names.begin(); it != names.end(); ++it) {
    if (*it == name) {
      return;
    }
  }

  names.push_back(std::string(name));
  const unsigned count = names.size();
  UIWhisperEditCtrl* whisper = this->chatWnd->m_whisperEdit;
  if (static_cast<unsigned>(whisper->historyIndex) >= count - 1) {
    whisper->historyIndex = count;
  }
}

// OFFSET: 0x00A8BB20
// FUNCTION: fn_17127
void UIWindowMgr::RefreshFrameSkins() {
  for (UIWindow* window : this->rendered) {
    auto& entries = CUIRegisterMgr::GetInstance()->entries;
    const int id = window->geometry.id;
    if (entries.end() != entries.find(id)) {
      static_cast<CUIFrameWnd*>(window)->RefreshSkinColors();
    }
  }
}

// OFFSET: 0x00A8B840
// FUNCTION: fn_17124
void UIWindowMgr::RegisterWhisperWindow(std::string name, UIWindow* window) {
  if (const auto entry = this->whisperWindows.find(name); entry == this->whisperWindows.end()) {
    this->whisperWindows[name] = window;
  }
}

// OFFSET: 0x00AA9B00
// FUNCTION: fn_17254
void UIWindowMgr::SendNpcMarketClose() {
  if (CGameMode* mode = g_modeMgr.GetGameMode()) {
    mode->SendMsg(MM_NPC_MARKET_CLOSE, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00A8AD60
// FUNCTION: fn_17116
void UIWindowMgr::ShowDraggedPartyMember(UIWindow* window) {
  if (this->draggedPartyMemberWnd) {
    this->RetireWindow(this->draggedPartyMemberWnd);
  }

  this->draggedPartyMemberWnd = window;
  window->geometry.targetAlpha = 128;
  window->geometry.alphaStart = timeGetTime();
  window = this->draggedPartyMemberWnd;
  this->rendered.push_back(window);
}

// OFFSET: 0x00A8ADB0
// FUNCTION: fn_17117
void UIWindowMgr::RequestAddFriend(const char* name) {
  AddFriendPacket packet;
  packet.id = ID_CZ_ADD_FRIENDS;
  std::memcpy(packet.name, name, sizeof(packet.name));
  GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
}

// OFFSET: 0x00A8AE20
// FUNCTION: fn_17118
void UIWindowMgr::AddBottomWindow(int id, UIFrameWnd* window) {
  this->bottomWindows.insert({id, window});
}

// OFFSET: 0x00A8B9F0
// FUNCTION: fn_17126
void UIWindowMgr::AddRenderedAtBack(UIWindow* window) {
  this->rendered.push_front(window);
}

// OFFSET: 0x00A8BA10
// FUNCTION: fn_51980
void UIWindowMgr::BroadcastMsg(
  UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4
) {
  for (UIWindow* window : this->rendered) {
    window->PropagateMsg(sender, message, argument1, argument2, argument3, argument4);
  }
}

// OFFSET: 0x00A8C2E0
// FUNCTION: fn_51985
void UIWindowMgr::ClearBackgroundSurface(int) {
  if (this->backgroundSurface) {
    delete this->backgroundSurface;
    this->backgroundSurface = nullptr;
  }
}

// OFFSET: 0x00A8CD20
// FUNCTION: fn_51986
void UIWindowMgr::BroadcastDelete() {
  for (auto it = this->rendered.begin(); it != this->rendered.end(); ++it) {
    if ((*it)->IsFrameWnd()) {
      (*it)->SendMsg(nullptr, UM_DELETE, 0, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00A8BFF0
// FUNCTION: fn_52199
bool UIWindowMgr::CancelWindow(WindowId id) {
  UIWindow* window = g_windowMgr.LookupWindow(id);
  if (!window) {
    return false;
  }

  switch (id) {
  case WID_ITEMSHOPWND:
  case WID_ITEMPURCHASEWND:
  case WID_ITEMSELLWND:
  case WID_CHOOSESELLBUYWND:
  case WID_MERCHANTSHOPMAKEWND:
  case WID_MERCHANTITEMPURCHASEWND:
  case WID_ITEMSELLWND2:
  case WID_MERCHANTSHOPMAKEWND_MODE_1:
  case WID_MERCHANTITEMPURCHASEWND_MODE_1:
    if (g_replayAnimationScaling == 0) {
      window->SendMsg(nullptr, UM_COMMAND, ID_CANCEL, 0, 0, 0);
    }
    return true;
  case WID_BATTLEMSGOPTIONWND:
  case WID_SEARCH_STORE_INFO:
  case WID_NCASHWND:
  case WID_NAVIGATIONV4WND:
  case WID_STYLINGSHOPWND:
  case WID_REQUESTJOINPARTYWND:
    window->SendMsg(nullptr, UM_COMMAND, ID_CLOSE, 0, 0, 0);
    return true;
  case WID_BALLOONOPENBTN:
  case WID_WAITDBSAVEWND:
    return true;
  }
  return false;
}

// OFFSET: 0x00A8C1C0
// FUNCTION: fn_52202
bool UIWindowMgr::HasBrowserCursor() {
  const auto end = this->browsers.end();
  for (auto it = this->browsers.begin(); it != end; ++it) {
    if (it->second && it->second->cursorState != 0) {
      return true;
    }
  }
  return false;
}

// OFFSET: 0x00A96DE0
// FUNCTION: fn_52206
bool UIWindowMgr::EndFocusedChatTabRename() {
  if (!this->chatWnd || !this->focusWindow) {
    return false;
  }

  UIWindow* parent = this->focusWindow->parent;
  if (!parent || this->focusWindow->geometry.x == -100) {
    return false;
  }

  const auto isRetained = [this](const UIWindow* window) {
    for (auto it = this->retainedWindows.begin(); it != this->retainedWindows.end(); ++it) {
      if (it->second == window) {
        return true;
      }
    }
    return false;
  };
  if (parent == this->chatWnd->m_tabControl || isRetained(parent)) {
    parent->SendMsg(this->focusWindow, UM_DEFPUSH, 1, 0, 0, 0);
    return true;
  }
  return false;
}


// OFFSET: 0x00A8C310
// FUNCTION: fn_17131
void UIWindowMgr::DestroyPersistentWindows() {
  while (!this->modalWindows.empty()) {
    UIWindow* window = this->modalWindows.back();
    this->persistentWindows.erase(window);
    delete window;
    this->modalWindows.pop_back();
  }

  for (UIWindow* window : this->persistentWindows) {
    delete window;
  }
  this->persistentWindows.clear();
}

// OFFSET: 0x00A8CD70
// FUNCTION: fn_17140
void UIWindowMgr::RemoveSnapRectangle(UIWindow* window) {
  if (g_serviceOptions.Get(TT_WINDOW_SNAP_ON_OFF)) {
    if (const auto entry = this->snapRectangles.find(window); entry != this->snapRectangles.end()) {
      this->snapRectangles.erase(entry);
    }
  }
}

// OFFSET: 0x00A8CDE0
// FUNCTION: fn_17141
void UIWindowMgr::CloseSubChatWindow(int id) {
  if (const auto entry = this->retainedWindows.find(id); entry != this->retainedWindows.end()) {
    this->RetireWindow(entry->second);
    this->retainedWindows.erase(entry);
  }
}

// OFFSET: 0x00A8CE50
// FUNCTION: fn_17142
void UIWindowMgr::UnregisterWhisperWindow(std::string name) {
  if (const auto entry = this->whisperWindows.find(name); entry != this->whisperWindows.end()) {
    this->whisperWindows.erase(entry);
  }
}

// OFFSET: 0x00AAD8E0
// FUNCTION: fn_17285
void UIWindowMgr::WriteWhisperChatToFile(const char* name) {
  if (const auto entry = this->whisperWindows.find(name); entry != this->whisperWindows.end()) {
    this->whisperWindows[name]->SendMsg(nullptr, UM_MENU_SELECTED, 0, 0, 0, 0);
  }
}

// OFFSET: 0x00AAA280
// FUNCTION: fn_17267
void UIWindowMgr::SetMerchantShopTitlesVisible(unsigned char show) {
  for (auto it = this->rendered.begin(); this->rendered.end() != it; ++it) {
    if ((*it)->geometry.id == WID_MERCHANTSHOPTITLE) {
      (*it)->Show(show);
    }
  }
}

// OFFSET: 0x00AAA2D0
// FUNCTION: fn_17268
void UIWindowMgr::ShowWindowsWithId(int id, unsigned char show) {
  std::for_each(this->rendered.begin(), this->rendered.end(), [&](UIWindow* window) {
    if (id == window->geometry.id) {
      window->Show(show);
    }
  });
}

// OFFSET: 0x00AA80A0
// FUNCTION: fn_17240
void UIWindowMgr::DrawCenteredBackground() {
  this->framesInvalidated = 0;
  if (this->backgroundSurface) {
    int x = (GetRenderSystemHolder()->Width() - this->screenWidth) / 2;
    int height = this->screenHeight;
    int y = (GetRenderSystemHolder()->Height() - height) / 2;
    this->backgroundSurface->Stretch(x, y, this->screenWidth, height);
  }
}

// OFFSET: 0x00AA8980
// FUNCTION: fn_17245
void UIWindowMgr::ApplyReplayOptions(const ReplayOptions& options) {
  this->equipWndInfo.visible = 0;
  this->statusWndInfo.visible = 0;
  this->questWndVisible = 0;
  this->itemWndInfo.visible = 0;
  this->messengerGroupWndInfo.visible = 0;
  this->skillListWndVisible = 0;
  this->optionWndInfo.visible = 0;
  this->shortenItemWndInfo.visible = 0;
  this->m_normalItemSlotWindow.show = options.showItemSlots;
  this->chatWndVisible = options.recordRestricted;
}

// OFFSET: 0x00AA8B20
// FUNCTION: fn_17247
int UIWindowMgr::LoadReplaySettings(const std::vector<unsigned char>& data) {
  if (data.empty()) {
    return -1;
  }

  ReplayTaggedRecordHeader header;
  header.Read(data.data());
  unsigned offset = 6;
  if (REPLAY_CHUNK_SETTINGS_BEGIN != header.id) {
    offset = static_cast<unsigned>(-1);
  } else {
    while (data.size() > offset) {
      header.Read(data.data() + offset);
      offset += 6;
      switch (header.id) {
      case REPLAY_CHUNK_SETTINGS_END:
        return static_cast<int>(offset);
      case REPLAY_CHUNK_SETTINGS_DRAG_ALL_ITEMS:
        std::memcpy(&this->dragAllItems, data.data() + offset, header.bytes);
        offset += header.bytes;
        break;
      default:
        offset += header.bytes;
        break;
      }
    }
  }
  return static_cast<int>(offset);
}

// OFFSET: 0x00AA8C30
// FUNCTION: fn_17248
int UIWindowMgr::LoadReplayReserved(const std::vector<unsigned char>& data) {
  if (data.empty()) {
    return -1;
  }

  ReplayTaggedRecordHeader header;
  header.Read(data.data());
  unsigned offset = 6;
  if (REPLAY_CHUNK_RESERVED_BEGIN != header.id) {
    offset = static_cast<unsigned>(-1);
  } else {
    while (data.size() > offset) {
      header.Read(data.data() + offset);
      offset += 6;
      if (header.id == REPLAY_CHUNK_RESERVED_END) {
        break;
      }
      offset += header.bytes;
    }
  }
  return static_cast<int>(offset);
}

// OFFSET: 0x00AA55C0
// FUNCTION: fn_17223
bool UIWindowMgr::ProcessKeyDown(int key, int keyData, int pressed) {
  this->imeInputActive = 1;
  if (g_modeMgr.GetGameMode() != nullptr) {
    if (this->LookupWindow(WID_HOTKEYWND) != nullptr) {
      this->imeInputActive = 0;
    } else if (!this->inputSuggestionsEnabled) {
      UIWindow* hover = this->focusWindow;
      UIWindow* parent = hover ? hover->parent : nullptr;
      if (!hover || !parent || parent == this->chatWnd || !parent->geometry.visible) {
        this->imeInputActive = 0;
      }
    }

    int action = this->TranslateHotkey(key, keyData);
    if (this->hotkeyWnd != nullptr) {
      this->hotkeyWnd->AssignSelectedHotkey(action);
      return false;
    }

    bool hoverOnButton = false;
    if (this->inputSuggestionsEnabled) {
      const UIWindow* window = this->chatWnd;
      if (window) {
        const UINewChatWnd* const chat = static_cast<const UINewChatWnd*>(window);
        if (this->focusWindow == chat->m_chatEdit || this->focusWindow == chat->m_whisperEdit) {
          hoverOnButton = true;
        }
      }
    }
    if (!hoverOnButton) {
      UIWindow* hover = this->focusWindow;
      if (hover) {
        UIWindow* parent = hover->parent;
        if (parent && parent != this->chatWnd && parent->geometry.visible) {
          hoverOnButton = true;
        }
      }
    }

    bool forward = false;
    if (hoverOnButton) {
      if (this->modifierKey == 0) {
        switch (this->keyCode) {
        case VK_TAB:
        case VK_RETURN:
        case VK_SHIFT:
        case VK_CONTROL:
        case VK_MENU:
        case VK_CAPITAL:
        case VK_INSERT:
        case VK_F1:
        case VK_F2:
        case VK_F3:
        case VK_F4:
        case VK_F5:
        case VK_F6:
        case VK_F7:
        case VK_F8:
        case VK_F9:
        case VK_F10:
        case VK_F11:
        case VK_F12:
          break;
        default:
          forward = true;
          break;
        }
      } else if (this->modifierKey == VK_SHIFT) {
        forward = true;
      } else if (this->modifierKey == VK_CONTROL) {
        switch (this->keyCode) {
        case 'A':
        case 'C':
        case 'V':
        case 'X':
          forward = true;
          break;
        }
      }
    }

    if (!forward && pressed != 0) {
      if (g_session.automaticSkillHotkey != key) {
        g_session.m_automaticSkills.DisableAll();
      }
      g_session.m_currentHotkey = key;

      if ((key == VK_RETURN || key == VK_SPACE) && this->ProcessEnterKey()) {
        return true;
      }
      if (this->ProcessShortcutKey(action)) {
        if (this->IsFocusOutsideChat() || this->IsFocusOnChatEdit()) {
          this->imeInputActive = 0;
        }
        return true;
      }
    }
  }

  return this->ProcessFixedKey(key, pressed);
}

// OFFSET: 0x00A8C2B0
// FUNCTION: fn_51780
void UIWindowMgr::ResetWindowStates() {
  for (std::list<UIWindow*>::iterator it = this->rendered.begin(); it != this->rendered.end(); ++it) {
    (*it)->ResetStates();
  }
}

// OFFSET: 0x00AA55A0
// FUNCTION: fn_51781
void UIWindowMgr::SendEmotion(int index) {
  if (g_modeMgr.currentMode) {
    this->SendEmotionHotkey(index);
  }
}

// OFFSET: 0x00AA57E0
// FUNCTION: fn_17224
void UIWindowMgr::SendEmotionHotkey(int index) {
  char text[256];
  const std::vector<std::string>* emotions = &g_session.m_emotionHotkeys;
  std::strcpy(text, (*emotions)[index].c_str());

  if (UIBasicInfoWnd* basicInfoWnd = g_windowMgr.basicInfoWnd) {
    const bool linked = basicInfoWnd->HasTextLinks(std::string(text));
    if (linked) {
      g_windowMgr.Confirm(LookupMessage(MSI_HAVE_ITEMTAG), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      return;
    }
  }

  CMode* mode = g_modeMgr.currentMode;
  if (text[0] != '/') {
    g_windowMgr.SetChatInputText(text);
    if (g_session.m_chatTarget == 2) {
      if (g_guildInfo.m_guildId != 0) {
        mode->SendMsg(MM_CHAT_GUILD, 0, 0, 0, 0);
        return;
      }
    } else {
      if (g_session.m_chatTarget == 1 && g_session.PartyCount() != 0) {
        mode->SendMsg(MM_CHAT_PARTY, 0, 0, 0, 0);
        return;
      }
      if (g_session.m_chatTarget == 3 && g_clanInfo->m_hasClan) {
        mode->SendMsg(MM_CHAT_CLAN, 0, 0, 0, 0);
        return;
      }
    }
    mode->SendMsg(MM_CHATMSG, 0, 0, 0, 0);
  } else if (g_session.ProcessEmotionShortcut(text) == 0) {
    std::string parts[3];
    int talkType;
    const int offset = g_session.GetTalkType(text, &talkType, parts);
    if (offset != -1) {
      g_windowMgr.SetChatInputText(text + offset);
    }
    g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, talkType, reinterpret_cast<int>(parts), 0, 0);
  }
}

// OFFSET: 0x00AA5B00
// FUNCTION: fn_17225
void UIWindowMgr::CycleWindowVisibility(int) {
  for (std::list<UIWindow*>::iterator it = this->hiddenWindows.begin(); it != this->hiddenWindows.end();) {
    if (this->rendered.end() == std::find(this->rendered.begin(), this->rendered.end(), *it)) {
      it = this->hiddenWindows.erase(it);
    } else {
      ++it;
    }
  }

  const int state = this->windowVisibilityState;
  if (state == WINDOW_VISIBILITY_UNINITIALIZED) {
    if (this->basicInfoWnd) {
      this->basicInfoWnd->SendMsg(nullptr, UM_COMMAND, BASICINFO_BUTTON_CLOSE_ALL, 0, 0, 0);
    }
    if (this->hiddenWindows.size() == 0) {
      for (std::list<UIWindow*>::iterator it = this->rendered.begin(); it != this->rendered.end(); ++it) {
        if ((*it)->geometry.visible) {
          this->hiddenWindows.push_back(*it);
        }
      }
    }
    this->windowVisibilityState = WINDOW_VISIBILITY_SHOWN;
  } else if (state == WINDOW_VISIBILITY_SHOWN) {
    bool closed = false;
    for (std::list<UIWindow*>::iterator it = this->rendered.begin(); it != this->rendered.end(); ++it) {
      UIWindow* window = *it;
      if (window->geometry.visible) {
        const int id = window->geometry.id;
        if (this->IsExcludedFromWindowHistory(id)) {
          if (this->hiddenWindows.end() == std::find(this->hiddenWindows.begin(), this->hiddenWindows.end(), window)) {
            this->hiddenWindows.push_back(*it);
          }
        } else {
          this->CloseWindow(id);
          closed = true;
        }
      }
    }
    if (closed) {
      if (this->basicInfoWnd) {
        this->basicInfoWnd->SendMsg(nullptr, UM_COMMAND, BASICINFO_BUTTON_CLOSE_ALL, 0, 0, 0);
      }
      return;
    }

    for (std::list<UIWindow*>::iterator it = this->rendered.begin(); it != this->rendered.end(); ++it) {
      UIWindow* window = *it;
      if (window != g_modeMgr.GetGameMode()->EnsureBroadcastBalloon()) {
        window->Show(WINDOW_HIDDEN);
      }
    }
    this->CloseWindow(WID_MINIMAPZOOMWND);
    CPlayer* player = g_modeMgr.GetGameMode()->scene->player;
    if (player) {
      player->SendMsg(nullptr, AM_DELETE_EFFECT, EF_STATUS_STATE, 0, 0, 0, 0, 0);
      player->skillEffect = 0;
    }
    this->windowVisibilityState = WINDOW_VISIBILITY_HIDDEN;
  } else if (state == WINDOW_VISIBILITY_HIDDEN) {
    bool closed = false;
    for (std::list<UIWindow*>::iterator it = this->rendered.begin(); it != this->rendered.end(); ++it) {
      if (*it != g_modeMgr.GetGameMode()->EnsureBroadcastBalloon() &&
          *it != g_modeMgr.GetGameMode()->achievementBalloon && (*it)->geometry.visible) {
        UIWindow* window = *it;
        if (this->hiddenWindows.end() != std::find(this->hiddenWindows.begin(), this->hiddenWindows.end(), window)) {
          window->Show(WINDOW_HIDDEN);
        } else {
          this->CloseWindow(window->geometry.id);
        }
        closed = true;
      }
    }
    if (closed) {
      this->ShowMerchantShopTitles(0);
      if (this->basicInfoWnd) {
        this->basicInfoWnd->SendMsg(nullptr, UM_COMMAND, BASICINFO_BUTTON_CLOSE_ALL, 0, 0, 0);
      }
      return;
    }

    for (std::list<UIWindow*>::iterator it = this->hiddenWindows.begin(); it != this->hiddenWindows.end(); ++it) {
      (*it)->Show(WINDOW_VISIBLE);
    }
    for (std::list<UIWindow*>::iterator it = this->rendered.begin(); it != this->rendered.end(); ++it) {
      if ((*it)->geometry.id == WID_MERCHANTSHOPTITLE) {
        if (!g_serviceOptions.Get(TT_SHOW_MERCHANT_SHOP_ON_OFF)) {
          (*it)->Show(WINDOW_HIDDEN);
        } else {
          (*it)->Show(WINDOW_VISIBLE);
        }
      }
    }
    CGameMode* mode = g_modeMgr.GetGameMode();
    if (mode && mode->canRotateView == 1) {
      this->EnsureWindow(WID_MINIMAPZOOMWND);
    }
    g_modeMgr.GetGameMode()->scene->player->RelaunchStatusStateEffect();
    this->windowVisibilityState = WINDOW_VISIBILITY_SHOWN;
  }
}

// OFFSET: 0x00AA8D10
// FUNCTION: fn_17249
int UIWindowMgr::LoadReplayWindows(const std::vector<unsigned char>& data) {
  if (data.empty()) {
    return -1;
  }

  ReplayTaggedRecordHeader header;
  std::vector<char> payload;
  header.Read(data.data());
  unsigned offset = 6;
  if (REPLAY_CHUNK_WINDOWS_BEGIN != header.id) {
    offset = static_cast<unsigned>(-1);
  } else {
    while (data.size() > offset) {
      header.Read(data.data() + offset);
      offset += 6;
      if (REPLAY_CHUNK_WINDOWS_END == header.id) {
        break;
      }
      if (static_cast<unsigned short>(header.id - REPLAY_CHUNK_WINDOW_BASE) <= 399) {
        UIWindow* window = this->EnsureWindow(header.id - REPLAY_CHUNK_WINDOW_BASE);
        if (window && header.bytes > 0) {
          payload.resize(header.bytes, 0);
          std::memcpy(payload.data(), data.data() + offset, header.bytes);
          offset += header.bytes;
          window->SendMsg(nullptr, UM_REPLAY_FRAMED_DATA, reinterpret_cast<std::intptr_t>(payload.data()), payload.size(), 0, 0);
        }
      }
    }
  }
  return static_cast<int>(offset);
}

// INLINED
static void SetWhisperCode(UIWhisperWnd* window, const char* code) {
  window->m_code = std::string(code);
}

// OFFSET: 0x00AA9100
// FUNCTION: fn_17253
int UIWindowMgr::SendNotice(int selector, std::intptr_t a, std::intptr_t b, std::intptr_t c, std::intptr_t d, std::intptr_t e) {
  const char* text = reinterpret_cast<const char*>(a);
  switch (selector) {
  case UIM_RESOLVE_PLAYER_TAGS:
    for (auto it = this->whisperWindows.begin(); it != this->whisperWindows.end(); ++it) {
      it->second->SendMsg(nullptr, UM_RESOLVE_PLAYER_TAGS, a, 0, 0, 0);
    }
    break;
  case UIM_MAKE_WHISPER_WINDOW: {
    std::string name(text);
    const auto existing = this->whisperWindows.find(name);
    if (existing == this->whisperWindows.end()) {
      UIWhisperWnd* window = new UIWhisperWnd();
      window->CreateWithSize(280, 120);
      UIWindow* const added = window;
      this->rendered.push_back(added);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->m_whisperPlacement), 0, 0, 0);
      window->Show(WINDOW_VISIBLE);
      window->m_target = name;
      window->SetId(WID_WHISPERWND);
      if (b == 0) {
        window->m_name = name;
      } else {
        window->m_name = name + "  (" + reinterpret_cast<const char*>(b) + ")  *^_^*";
      }
      if (c != 0) {
        SetWhisperCode(window, reinterpret_cast<const char*>(c));
      }
      const int count = static_cast<int>(this->whisperWindows.size());
      if (count != 0) {
        const int x = this->m_whisperPlacement.x + count * 17;
        const int y = this->m_whisperPlacement.y + count * 17;
        const int width = this->m_whisperPlacement.width;
        const int height = this->m_whisperPlacement.height;
        if (x > 0 && x + width < g_renderer->viewport.width - 17 && y > 0 && y + height < g_renderer->viewport.height - 17) {
          window->Move(this->m_whisperPlacement.x + count * 17, this->m_whisperPlacement.y + count * 17);
        } else if (b == 0) {
          const int offsetX = count * 17;
          const int offsetY = count * 17;
          if (offsetX > 0 && offsetX + width < g_renderer->viewport.width - 17 && offsetY > 0 && offsetY + height < g_renderer->viewport.height - 17) {
            window->Move(offsetX, offsetY);
          }
        } else {
          const int offsetX = count * 17;
          const int offsetY = count * 17;
          if (offsetX > 0 && offsetX + width < g_renderer->viewport.width - 17 && offsetY > 0 && offsetY + height < g_renderer->viewport.height - 17) {
            window->Move(offsetX, offsetY);
          }
        }
      }
      this->RegisterWhisperWindow(name, window);
      this->AddWhisperName(name.c_str());
      return 1;
    }
    break;
  }
  case UIM_SAVE_CHAT_TO_FILE_FROM_CHATROOM:
    if (this->chatRoomWnd != nullptr) {
      this->chatRoomWnd->WriteChatToFile();
    }
    break;
  case UIM_SAVE_CHAT_TO_FILE:
    if (this->chatWnd != nullptr) {
      this->chatWnd->SaveChatLogs();
    }
    break;
  case UIM_PUSH_INTO_CHATROOM:
    if (this->chatRoomWnd != nullptr) {
      this->chatRoomWnd->SendMsg(nullptr, UM_ADDCHAT, a, b, 0, 0);
    }
    break;
  case UIM_PUSHINTOCHATHISTORY:
  case UIM_PUSHINTOCHATHISTORY2: {
    if (g_replayAnimationScaling != 0 && Replay::Instance().header.options.Get(ReplayRecordOption::Chatting) == 0) {
      break;
    }
    if (this->chatWnd != nullptr) {
      const std::intptr_t color = b == 0 ? 0xFFFFFF : b;
      if (std::strcmp(text, "No Msg") != 0 && std::strcmp(text, "NO MSG") != 0) {
        if (selector == UIM_PUSHINTOCHATHISTORY2) {
          this->chatWnd->SendMsg(nullptr, UM_ADDCHAT2, a, color, c, d);
        } else {
          this->chatWnd->SendMsg(nullptr, UM_ADDCHAT, a, color, c, d);
        }
      }
    } else {
      const std::intptr_t color = b == 0 ? 0xFFFFFF : b;
      std::vector<std::string> lines;
      WrapPlainText(text, lines, 94);
      for (unsigned int index = 0; index < lines.size(); ++index) {
        WindowTextEntry entry;
        entry.text = lines[index];
        entry.color = static_cast<std::uint32_t>(color);
        this->pendingNoticeLines.push_back(entry);
      }
    }
    break;
  }
  case UIM_LOADINGPERCENT:
    if (this->loadingWnd != nullptr) {
      this->loadingWnd->SendMsg(nullptr, UM_LOADINGPERCENT, a, 0, 0, 0);
    }
    break;
  case UIM_OPENCHATWND:
    this->ShowWindowById(WID_CHATWND, 1);
    if (this->chatWnd != nullptr) {
      this->chatWnd->SendMsg(nullptr, UM_OPENCHATWND, 0, 0, 0, 0);
    }
    break;
  case UIM_CHANGECHATWNDSTATUS:
    if (this->chatWnd != nullptr) {
      this->chatWnd->SendMsg(nullptr, UM_CHANGESTATUS, a, 0, 0, 0);
    }
    break;
  case UIM_IME_OPENCANDIDATE:
  case UIM_IME_CHANGECANDIDATE:
    this->EnsureWindow(WID_CANDIDATEWND)->SendMsg(nullptr, UM_IME_SET_CANDIDATE, a, b, 0, 0);
    break;
  case UIM_IME_CLOSECANDIDATE:
    this->CloseWindow(WID_CANDIDATEWND);
    break;
  }
  return 0;
}


// OFFSET: 0x00AB1120
// FUNCTION: fn_17332
bool UIWindowMgr::IsFocusOnChatEdit() {
  const UIWindow* window = this->chatWnd;
  if (window) {
    const UINewChatWnd* const chat = static_cast<const UINewChatWnd*>(window);
    if (this->focusWindow == chat->m_chatEdit || this->focusWindow == chat->m_whisperEdit) {
      return true;
    }
  }
  return false;
}

// OFFSET: 0x00A8BC00
// FUNCTION: fn_17128
int UIWindowMgr::TranslateHotkey(int key, int keyData) {
  if (!this->modalWindows.empty() && this->modalWindows.back() && this->hotkeyWnd) {
    return HOTKEY_ASSIGN_IGNORE;
  }

  if (key == VK_PROCESSKEY && keyData == KEYDOWN_Q) {
    this->keyCode = 'Q';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_W) {
    this->keyCode = 'W';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_E) {
    this->keyCode = 'E';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_R) {
    this->keyCode = 'R';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_T) {
    this->keyCode = 'T';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_Y) {
    this->keyCode = 'Y';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_U) {
    this->keyCode = 'U';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_I) {
    this->keyCode = 'I';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_O) {
    this->keyCode = 'O';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_P) {
    this->keyCode = 'P';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_A) {
    this->keyCode = 'A';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_S) {
    this->keyCode = 'S';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_D) {
    this->keyCode = 'D';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_F) {
    this->keyCode = 'F';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_G) {
    this->keyCode = 'G';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_H) {
    this->keyCode = 'H';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_J) {
    this->keyCode = 'J';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_K) {
    this->keyCode = 'K';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_L) {
    this->keyCode = 'L';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_Z) {
    this->keyCode = 'Z';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_X) {
    this->keyCode = 'X';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_C) {
    this->keyCode = 'C';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_V) {
    this->keyCode = 'V';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_B) {
    this->keyCode = 'B';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_N) {
    this->keyCode = 'N';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_M) {
    this->keyCode = 'M';
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_COMMA) {
    this->keyCode = VK_OEM_COMMA;
  } else if (key == VK_PROCESSKEY && keyData == KEYDOWN_PERIOD) {
    this->keyCode = VK_OEM_PERIOD;
  } else {
    this->keyCode = key;
  }
  int& primary = this->keyCode;
  const int& pressed = this->keyCode;
  this->modifierKey = 0;
  if (key == VK_ESCAPE) {
    return HOTKEY_ASSIGN_ACCEPT;
  }

  if (HIBYTE(GetAsyncKeyState(VK_MENU)) && primary != VK_MENU) {
    this->modifierKey = VK_MENU;
  } else if (HIBYTE(GetAsyncKeyState(VK_SHIFT)) && primary != VK_SHIFT) {
    this->modifierKey = VK_SHIFT;
  } else if (HIBYTE(GetAsyncKeyState(VK_CONTROL)) && primary != VK_CONTROL) {
    this->modifierKey = VK_CONTROL;
  } else if (HIBYTE(GetAsyncKeyState(VK_TAB)) && primary != VK_TAB) {
    this->modifierKey = VK_TAB;
  }

  int& modifier = this->modifierKey;
  if (modifier == 0) {
    if (pressed == VK_TAB || pressed == VK_MENU || pressed == VK_CONTROL || pressed == VK_SHIFT) {
      return HOTKEY_ASSIGN_INCOMPLETE;
    }
    return HOTKEY_ASSIGN_CHECK_CONFLICT;
  }

  if (pressed == VK_TAB) {
    if (modifier == VK_CONTROL) {
      return HOTKEY_ASSIGN_CHECK_CONFLICT;
    }
    return HOTKEY_ASSIGN_INVALID;
  }
  auto invalid = [&] {
    return (pressed == VK_MENU && modifier == VK_TAB) || (pressed == VK_SHIFT && modifier == VK_TAB);
  };
  if (invalid()) {
    return HOTKEY_ASSIGN_INVALID;
  }
  if ((pressed == VK_MENU && (modifier == VK_CONTROL || modifier == VK_SHIFT)) ||
      (pressed == VK_CONTROL && (modifier == VK_TAB || modifier == VK_SHIFT))) {
    std::swap(primary, modifier);
  }
  return HOTKEY_ASSIGN_CHECK_CONFLICT;
}

// OFFSET: 0x00A8C4B0
// FUNCTION: fn_17132
void UIWindowMgr::CloseMiniPartyWindow(int id) {
  g_session.EraseMiniPartyRecord(id);
  this->closedMiniPartyIds.emplace_back(id);
  g_session.RefreshPartyWindows();
}

// OFFSET: 0x00A8C750
// FUNCTION: fn_17133
bool UIWindowMgr::CloseDropDown() {
  if (!this->dropDownBoxWnd || this->dropDownBoxWnd->geometry.visible == 0) {
    return false;
  }

  this->dropDownBoxWnd->Detach();
  this->dropDownBoxWnd->Show(WINDOW_HIDDEN);
  return true;
}

// OFFSET: 0x00A8C780
// FUNCTION: fn_17134
void UIWindowMgr::CloseWaitDBSaveWindow() {
  this->CloseWindow(WID_WAITDBSAVEWND);
}

// OFFSET: 0x00A8CA20
// FUNCTION: fn_17139
bool UIWindowMgr::ProcessEnterKey() {
  if (g_replayAnimationScaling != 0) {
    return false;
  }

  bool handled = true;
  if (!this->modalWindows.empty() && this->modalWindows.back() != nullptr) {
    this->TopModalWindow()->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
  } else if (this->quitWnd != nullptr) {
    this->quitWnd->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
  } else if (this->npcEditDialogWnd != nullptr) {
    if (Replay::Instance().state == REPLAY_STATE_RECORDING) {
      this->npcEditDialogWnd->RecordEditTexts();
    }
    this->npcEditDialogWnd->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
  } else if (this->npcTextEditDialogWnd != nullptr) {
    if (Replay::Instance().state == REPLAY_STATE_RECORDING) {
      this->npcTextEditDialogWnd->RecordEditTexts();
    }
    this->npcTextEditDialogWnd->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
  } else if (this->choose3Wnd != nullptr) {
    this->choose3Wnd->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
  } else if (this->sayDialogWnd != nullptr) {
    this->sayDialogWnd->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
  } else if (this->sayDialogOverlayWnd != nullptr) {
    this->sayDialogOverlayWnd->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
  } else if (this->comboBoxWnd != nullptr) {
    this->comboBoxWnd->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
  } else if (this->comboBoxIDWnd != nullptr) {
    this->comboBoxIDWnd->SendMsg(nullptr, UM_DOWNPUSH, 0, 0, 0, 0);
  } else if (this->chooseWarpWnd != nullptr) {
    this->chooseWarpWnd->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
  } else if (this->makeTargetListWnd != nullptr) {
    this->makeTargetListWnd->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
  } else if (this->makeTargetProcessWnd != nullptr) {
    this->makeTargetProcessWnd->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
  } else if (this->partySettingWnd != nullptr) {
    this->partySettingWnd->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
  } else if (this->focusWindow != nullptr) {
    if (this->chatWnd != nullptr && this->focusWindow->parent == this->chatWnd) {
      if (this->chatWnd->SuggestionsVisible() &&
          this->chatWnd->m_suggestions != nullptr) {
        this->chatWnd->m_suggestions->SendMsg(nullptr, UM_CASH_EMOTION_KEY, 0xD, 0, 0, 0);
        return handled;
      }
      handled = false;
    }
    if (Replay::Instance().state == REPLAY_STATE_RECORDING && handled) {
      this->focusWindow->Root()->RecordEditTexts();
    }
    if (g_windowMgr.chatModeChanged == 0) {
      handled = true;
    }
    if (handled) {
      this->focusWindow->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
    }
  } else if (this->newSelectCharWnd != nullptr) {
    this->newSelectCharWnd->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
  } else if (this->chatWnd != nullptr && g_windowMgr.inputSuggestionsEnabled == 1) {
    handled = false;
    this->chatWnd->RecordEditTexts();
    this->chatWnd->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
  } else {
    handled = false;
    for (auto it = this->rendered.begin(); it != this->rendered.end(); ++it) {
      if (!(*it)->IsFrameWnd()) {
        continue;
      }
      if (g_replayAnimationScaling == 0) {
        (*it)->Root()->RecordEditTexts();
      }
      (*it)->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
    }
  }
  return handled;
}

// OFFSET: 0x00A97580
// FUNCTION: fn_17205
UIWindow* UIWindowMgr::OpenSubChatWindow(int id, int x, int y, int width, int height) {
  if (x == -1 && y == -1) {
    x = (id + 10) * 10;
    y = (id + 5) * 20;
  }
  if (width == 0 || width > g_renderer->viewport.width) {
    width = 300;
  }
  if (height == 0 || height > g_renderer->viewport.height) {
    height = 95;
  }
  const int posX = x > g_renderer->viewport.width ? g_renderer->viewport.width - width : x;
  const int posY = y > g_renderer->viewport.height ? 100 : y;

  UIWindow* window = this->retainedWindows[id];
  if (window == nullptr) {
    UISubChatHisWnd* created = new UISubChatHisWnd();
    created->m_index = id;
    created->CreateWithSize(width, height);
    created->Move(posX, posY);
    UIWindow* added = created;
    this->rendered.push_back(added);
    this->retainedWindows[id] = created;
    window = created;
  }
  window->Show(WINDOW_VISIBLE);
  return window;
}

// OFFSET: 0x00A47A40
// FUNCTION: fn_45514
void CancelMacroReportWindow() {
  g_windowMgr.CloseWindow(WID_MACROREPORT);
}

// OFFSET: 0x00A47C20
// FUNCTION: fn_45513
void CloseMacroReportWindow() {
  g_windowMgr.CloseWindow(WID_MACROREPORT);
}

// OFFSET: 0x00A05280
// FUNCTION: fn_45510
void CloseEnchantWindow() {
  g_windowMgr.CloseWindow(WID_ENCHANTUI);
}

// OFFSET: 0x00AA76F0
// FUNCTION: fn_17239
void UIWindowMgr::DrawLoginBackground() {
  const short quarter = static_cast<short>(g_renderer->viewport.width / 4);
  const short third = static_cast<short>(g_renderer->viewport.height / 3);
  char name[256];

  if (CTexture* grade = g_texMgr.Load("유저인터페이스\\T_GameGrade.tga", 0, false, true, false)) {
    this->gradeImageWidth = grade->Width();
    this->gradeImageHeight = grade->Height();
  }

  if (this->gradeImageX == 0) {
    this->gradeImageX = g_renderer->viewport.width - this->gradeImageWidth - 10;
  }

  if (this->gradeImageY == 0) {
    this->gradeImageY = 10;
  }

  if (g_mouse.buttons[0] == MOUSE_BUTTON_PRESSED) {
    if (!this->inputWindow) {
      this->loginDragRegion = 0;
      if (g_mouse.x > this->gradeImageX && g_mouse.x < this->gradeImageWidth + this->gradeImageX &&
          g_mouse.y > this->gradeImageY && g_mouse.y < this->gradeImageHeight + this->gradeImageY) {
        this->loginDragRegion = 3;
      }

      if (static_cast<float>(g_mouse.x) > static_cast<float>(quarter) * 3.3f + this->loginButtonPanelOffset.x &&
          static_cast<float>(g_mouse.x) < static_cast<float>(quarter) * 3.9f + this->loginButtonPanelOffset.x &&
          static_cast<float>(g_mouse.y) > static_cast<float>(third) * 2.4f + this->loginButtonPanelOffset.y &&
          static_cast<float>(g_mouse.y) < static_cast<float>(third) * 2.8f + this->loginButtonPanelOffset.y) {
        this->loginDragRegion = 2;
      }

      if (static_cast<float>(g_mouse.x) > static_cast<float>(quarter) * 0.1f + this->loginGridX &&
          static_cast<float>(g_mouse.x) < static_cast<float>(quarter) * 1.8f + this->loginGridX &&
          static_cast<float>(g_mouse.y) > static_cast<float>(third) * 0.3f + this->loginGridY &&
          static_cast<float>(g_mouse.y) < static_cast<float>(third) * 1.2f + this->loginGridY) {
        this->loginDragRegion = 1;
      }

      if (g_serviceType != ServiceKorea && g_startupSecondPhase > 0 &&
          static_cast<float>(g_mouse.x) > static_cast<float>(quarter) * 2.2f + this->loginSidePanelOffset.x &&
          static_cast<float>(g_mouse.x) < static_cast<float>(quarter) * 3.5f + this->loginSidePanelOffset.x &&
          g_mouse.y > this->loginSidePanelOffset.y && g_mouse.y < this->loginSidePanelOffset.y + third * 3) {
        this->loginDragRegion = 5;
      }

      if (static_cast<float>(g_mouse.y) > static_cast<float>(third) * 2.7f + this->loginBottomPanelOffset.x &&
          static_cast<float>(g_mouse.y) < static_cast<float>(third) * 3.0f + this->loginBottomPanelOffset.x) {
        this->loginDragRegion = 4;
      }
    }
  }

  if (g_mouse.buttons[0] == MOUSE_BUTTON_HELD && !this->inputWindow) {
    if (this->loginDragRegion == 1) {
      this->loginGridX += static_cast<short>(g_mouse.deltaX);
      this->loginGridY += static_cast<short>(g_mouse.deltaY);
    } else if (this->loginDragRegion == 2) {
      this->loginButtonPanelOffset.x += static_cast<short>(g_mouse.deltaX);
      this->loginButtonPanelOffset.y += static_cast<short>(g_mouse.deltaY);
    } else if (this->loginDragRegion == 3) {
      this->gradeImageX += g_mouse.deltaX;
      this->gradeImageY += g_mouse.deltaY;
    } else if (this->loginDragRegion == 6) {
      this->loginExtraPanelOffset.x += static_cast<short>(g_mouse.deltaX);
      this->loginExtraPanelOffset.y += static_cast<short>(g_mouse.deltaY);
    } else if (this->loginDragRegion == 4) {
      if (this->loginBottomPanelOffset.x + g_mouse.deltaY >= 0) {
        this->loginBottomPanelOffset.x += static_cast<short>(g_mouse.deltaY);
      }
    } else if (this->loginDragRegion == 5) {
      if (g_serviceType == ServiceKorea) {
        if (this->loginSidePanelOffset.x + g_mouse.deltaX >= 0) {
          this->loginSidePanelOffset.x += static_cast<short>(g_mouse.deltaX);
        }
      } else {
        this->loginSidePanelOffset.x += static_cast<short>(g_mouse.deltaX);
      }
    }
  }

  RECT rect = {0, 0, g_renderer->viewport.width, g_renderer->viewport.height};
  const UnitTextureRegion region;
  if (CTexture* login = g_texMgr.Load("유저인터페이스\\t_login.jpg", 0, false, true, false)) {
    g_modeMgr.GetGameMode()->DrawTexture(rect, 0, 0.0999f, 0xFFFFFFFF, login, region);
  }

  char tape = 0;
  for (int x = 0; x < quarter * 4;) {
    ++tape;
    rect.left = x;
    rect.top = static_cast<int>(this->loginBottomPanelOffset.x + static_cast<float>(third) * 2.5f);
    x += quarter;
    rect.right = x;
    rect.bottom = static_cast<int>(this->loginBottomPanelOffset.x + static_cast<float>(third) * 3.0f);
    this->loginBottomPanelOffset.y = static_cast<short>(rect.top);
    std::sprintf(name, "유저인터페이스\\T_테입%d.tga", tape);
    g_modeMgr.GetGameMode()->DrawTexture(rect, 0, 0.0999f, 0xFFFFFFFF, g_texMgr.Load(name, 0, false, true, false), region);
  }

  rect.left = this->gradeImageX;
  rect.top = this->gradeImageY;
  rect.right = this->gradeImageWidth + this->gradeImageX;
  rect.bottom = this->gradeImageHeight + this->gradeImageY;
  g_modeMgr.GetGameMode()->DrawTexture(rect, 0, 0.0999f, 0xFFFFFFFF, g_texMgr.Load("유저인터페이스\\T_GameGrade.tga", 0, false, true, false), region);

  rect.left = static_cast<int>(this->loginButtonPanelOffset.x + static_cast<float>(quarter) * 3.1f);
  rect.top = static_cast<int>(this->loginButtonPanelOffset.y + static_cast<float>(third) * 2.4f);
  rect.right = quarter + rect.left;
  const float half = static_cast<float>(third) * 0.5f;
  rect.bottom = static_cast<int>(static_cast<float>(rect.top) + half);
  g_modeMgr.GetGameMode()->DrawTexture(rect, 0, 0.0999f, 0xFFFFFFFF, g_texMgr.Load("유저인터페이스\\T_중력성인.tga", 0, false, true, false), region);

  int column = this->loginGridX;
  if (column < this->loginGridX + quarter * 2) {
    char row = -2;
    do {
      ++row;
      const short& gridY = this->loginGridY;
      int y = static_cast<int>(gridY + static_cast<float>(third) * 0.1f);
      float top = static_cast<float>(y);
      if (gridY + (static_cast<float>(third) + static_cast<float>(third)) > top) {
        const int left = static_cast<int>(static_cast<float>(quarter) * 0.05f + column);
        char index = row;
        do {
          index += 2;
          rect.left = left;
          rect.top = y;
          rect.right = quarter + left;
          if (index <= 2) {
            rect.bottom = rect.top + third;
            y += third;
          } else {
            rect.bottom = static_cast<int>(top + half);
            y += third;
          }
          std::sprintf(name, "유저인터페이스\\T_R%d.tga", index);
          g_modeMgr.GetGameMode()->DrawTexture(rect, 0, 0.0999f, 0xFFFFFFFF, g_texMgr.Load(name, 0, false, true, false), region);
          top = static_cast<float>(y);
        } while (this->loginGridY + (static_cast<float>(third) + static_cast<float>(third)) > top);
      }
      column += quarter;
    } while (column < this->loginGridX + quarter * 2);
  }
}

// OFFSET: 0x00AA2DB0
// FUNCTION: fn_17220
bool UIWindowMgr::ProcessFixedKey(int action, int pressed) {
  switch (action) {
  case VK_MENU:
    if (this->modifierKey == 0) {
      if (UIWindow* window = this->LookupWindow(WID_ROMAPWND)) {
        window->SendMsg(nullptr, UM_COMMAND, ID_MAP, 0, 0, 0);
        break;
      }
    }
    break;

  case VK_ESCAPE: {
    if (!pressed) {
      break;
    }

    if (this->autoMessageWnd != 0) {
      g_session.m_autoReplyEnabled = false;
    }

    const auto hoverHistoryCheck = [this]() {
      const auto it = this->windowHistory.begin();
      return it != this->windowHistory.end() && *it == 1;
    };
    if ((this->IsFocusOnChatEdit() || hoverHistoryCheck()) && this->inputSuggestionsEnabled != 0 &&
        this->chatModeChanged != 0) {
      UINewChatWnd* suggestions = this->chatWnd;
      if (suggestions && suggestions->SuggestionsVisible()) {
        suggestions->ShowSuggestions(0);
        break;
      }

      this->inputSuggestionsEnabled = 0;
      this->chatWnd->ApplyInputLayout();
      break;
    }

    if (this->chatWnd && this->focusWindow) {
      UIWindow* parent = this->focusWindow->parent;
      if (parent && this->focusWindow->geometry.x != -100) {
        const auto isRetained = [this](const UIWindow* window) {
          for (auto it = this->retainedWindows.begin(); it != this->retainedWindows.end(); ++it) {
            if (it->second == window) {
              return true;
            }
          }
          return false;
        };
        if (parent == this->chatWnd->m_tabControl || isRetained(parent)) {
          parent->SendMsg(this->focusWindow, UM_DEFPUSH, 1, 0, 0, 0);
          break;
        }
      }
    }

    if (this->HasModalWindow()) {
      this->modalResponse = ID_NO;
      break;
    }

    const auto historyIt = this->windowHistory.begin();
    const int id = historyIt != this->windowHistory.end() ? *historyIt : -1;
    const int replaying = g_replayAnimationScaling;
    if (replaying != 0 && (static_cast<unsigned int>(id) > 10040 || this->policy[id].actions[3] == 0)) {
      break;
    }

    bool handled = false;
    if (UIWindow* window = g_windowMgr.LookupWindow(static_cast<WindowId>(id))) {
      switch (id) {
      case WID_BATTLEMSGOPTIONWND:
      case WID_SEARCH_STORE_INFO:
      case WID_NCASHWND:
      case WID_NAVIGATIONV4WND:
        window->SendMsg(nullptr, UM_COMMAND, ID_CLOSE, 0, 0, 0);
        handled = true;
        break;
      case WID_ITEMSHOPWND:
      case WID_ITEMPURCHASEWND:
      case WID_ITEMSELLWND:
      case WID_CHOOSESELLBUYWND:
      case WID_MERCHANTSHOPMAKEWND:
      case WID_MERCHANTITEMPURCHASEWND:
      case WID_ITEMSELLWND2:
      case WID_MERCHANTSHOPMAKEWND_MODE_1:
      case WID_MERCHANTITEMPURCHASEWND_MODE_1:
        if (replaying == 0) {
          window->SendMsg(nullptr, UM_COMMAND, ID_CANCEL, replaying, replaying, replaying);
        }
        handled = true;
        break;
      case WID_STYLINGSHOPWND:
      case WID_REQUESTJOINPARTYWND:
        window->SendMsg(nullptr, UM_COMMAND, ID_CLOSE, 0, 0, 0);
        handled = true;
        break;
      case WID_BALLOONOPENBTN:
      case WID_WAITDBSAVEWND:
        handled = true;
        break;
      }
    }
    if (handled) {
      break;
    }

    if (id == -1) {
      if (g_navigationManager.viewMode == NAVIGATION_VIEW_ROUTE) {
        if (g_windowMgr.Confirm(LookupMessage(MSI_NAVIGATION_GOEXIT), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0) == ID_YES) {
          g_navigationManager.displayMode = NAVIGATION_DISPLAY_SEARCH;
          g_navigationManager.expandedMap = false;
          g_navigationManager.Reset(true);
          g_worldViewMgr.ClearMarks();
          g_worldViewMgr.ClearSearchResults();
          g_worldViewMgr.ResetSelection();
          g_windowMgr.CloseWindow(WID_NAVIGATIONRUIDEWND);
        }
        break;
      }
    } else if (this->CloseWindow(id) == true) {
      break;
    }

    if (g_modalImmediate != 0 || g_modeMgr.running == 0) {
      break;
    }

    if (this->LookupWindow(WID_SAYDIALOGWND) || this->LookupWindow(WID_SAYDIALOGWND_OVERLAY)) {
      break;
    }

    if (g_modeMgr.GetGameMode()) {
      if (g_replayAnimationScaling != 0) {
        break;
      }

      UIWindow* window = this->LookupWindow(WID_WAITDBSAVEWND);
      if (this->CloseWindow(WID_ESCOPTIONWND) || window) {
        break;
      }

      this->EnsureWindow(WID_ESCOPTIONWND);
      break;
    }

    if (this->LookupWindow(WID_NEWSELECTCHARWND) && g_session.m_loginModeFlag == 1) {
      if (g_windowMgr.Confirm(LookupMessage(MSI_DO_YOU_WANT_TO_BACK_LOGINWND), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0) == ID_YES) {
        g_modeMgr.currentMode->SendMsg(LMM_GOTO_LOGIN, 0, 0, 0, 0);
      }
      break;
    }

    if (this->Confirm(LookupMessage(MSI_DO_YOU_REALLY_WANT_TO_QUIT), MESSAGE_BOX_YES_NO, true, false, 0, "메시지", 280, 120, 0) == ID_YES) {
      GetRagConnection().Close();
      g_modeMgr.currentMode->SendMsg(MM_QUIT, 0, 0, 0, 0);
    }
    break;
  }

  case VK_TAB:
    if (HIBYTE(GetAsyncKeyState(VK_CONTROL))) {
      break;
    }

    if (this->modifierKey == 0) {
      if (UIWindow* window = this->LookupWindow(WID_ROMAPWND)) {
        window->SendMsg(nullptr, UM_COMMAND, ID_STATUS, 0, 0, 0);
        break;
      }

      if (UIWindow* window = this->LookupWindow(WID_SKILLLISTWND)) {
        window->SendMsg(nullptr, UM_COMMAND, ID_PLUS, 0, 0, 0);
        break;
      }
    }

    if (this->focusWindow) {
      if (GetAsyncKeyState(VK_SHIFT)) {
        if (this->focusWindow && this->focusWindow->parent->PreviousFocusable(this->focusWindow) == nullptr) {
          this->FocusLast();
        } else {
          this->FocusPrevious();
        }
      } else if (this->focusWindow && this->focusWindow->parent->NextFocusable(this->focusWindow) == nullptr) {
        this->FocusFirst();
      } else {
        this->FocusNext();
      }
      break;
    }

    this->FocusFirstEdit();
    break;

  case VK_RETURN:
    if (pressed) {
      this->ProcessEnterKey();
    }
    break;

  case VK_PRIOR:
    if (this->keyboardCommandRootWnd) {
      this->keyboardCommandRootWnd->BroadcastPageUp();
      break;
    }
    break;

  case VK_NEXT:
    if (this->keyboardCommandRootWnd) {
      this->keyboardCommandRootWnd->BroadcastPageDown();
      break;
    }
    break;

  case VK_UP:
    this->SendUpPush();
    break;

  case VK_DOWN:
    this->SendDownPush();
    break;

  case VK_LEFT:
    this->SendLeftPush();
    break;

  case VK_RIGHT:
    this->SendRightPush();
    break;

  case VK_SNAPSHOT:
  case VK_SCROLL:
    if (pressed) {
      g_modeMgr.currentMode->SendMsg(MM_SCREENSHOT, 0, 0, 0, 0);
      break;
    }
    break;

  case 'F':
    if (HIBYTE(GetAsyncKeyState(VK_CONTROL)) && this->keyboardCommandRootWnd) {
      this->keyboardCommandRootWnd->SendMsg(nullptr, UM_FINDPUSH, 0, 0, 0, 0);
      break;
    }
    break;

  case VK_HOME:
    if (this->keyboardCommandRootWnd) {
      this->keyboardCommandRootWnd->SendMsg(nullptr, UM_HOMEPUSH, 0, 0, 0, 0);
      break;
    }
    break;

  case VK_END:
    if (this->keyboardCommandRootWnd) {
      this->keyboardCommandRootWnd->SendMsg(nullptr, UM_ENDPUSH, 0, 0, 0, 0);
    }
    break;
  }

  return false;
}

// OFFSET: 0x00AA8FD0
// FUNCTION: fn_49135
void UIWindowMgr::SaveWindowRectangle(int id) {
  UIWindow* window = this->LookupWindow(static_cast<WindowId>(id));
  if (window) {
    auto& savedRectangles = this->savedRectangles;
    if (savedRectangles.find(id) != savedRectangles.end()) {
      savedRectangles[id]->x = window->geometry.x;
      savedRectangles[id]->y = window->geometry.y;
      savedRectangles[id]->width = window->geometry.width;
      savedRectangles[id]->height = window->geometry.height;
    } else {
      savedRectangles[id] = new SavedWindowRectangle(window->geometry.x, window->geometry.y, window->geometry.width, window->geometry.height);
    }
  }
}

// OFFSET: 0x00AA89F0
// FUNCTION: fn_49136
void UIWindowMgr::RecordCloseWindow(int id) {
  if (Replay::Instance().state == REPLAY_STATE_RECORDING && Replay::Instance().header.options.Get(ReplayRecordOption::Item) &&
      Replay::Instance().header.options.Get(ReplayRecordOption::BasicInfo) && Replay::Instance().header.options.Get(ReplayRecordOption::Status)) {
    switch (id) {
    case WID_TIPBOXWND:
    case WID_RENEWQUESTWND:
    case WID_RENEWDETAILQUESTINFOWND: {
#pragma pack(push, 1)
        struct WindowClosePacket {
          std::uint32_t marker;
          std::uint16_t bytes;
          std::int32_t windowId;
        };
#pragma pack(pop)
        static_assert(sizeof(WindowClosePacket) == 10);
        WindowClosePacket packet{ReplayUiRecordHeader(REPLAY_UI_CLOSE_WINDOW), 10, id};

        Replay::Instance().Record(packet.bytes, &packet, REPLAY_PACKET_TIME_CURRENT, 0);
        break;
      }
    }
  }
}

// OFFSET: 0x00A8CF20
// FUNCTION: fn_17143
bool UIWindowMgr::CloseWindow(int id) {
  const WindowId windowId = static_cast<WindowId>(id);
  this->SaveWindowRectangle(id);

  bool closed = false;
  g_modeMgr.GetGameMode();
  if (this->HasModalWindow()) {
    return false;
  }

  if (this->LookupWindow(windowId) == this->keyboardCommandRootWnd) {
    this->keyboardCommandRootWnd = nullptr;
  }

  this->RecordCloseWindow(id);

  switch (id) {
  case WID_CHATWND:
    this->CloseWindow(WID_COMBOBOXWND);
    if (this->chatWnd) {
      this->RetireWindow(this->chatWnd);
      this->chatWnd = nullptr;
      closed = true;
      this->chatWndVisible = 0;
    }
    break;
  case WID_BASICINFOWND:
    if (this->basicInfoWnd) {
      this->RetireWindow(this->basicInfoWnd);
      this->basicInfoWnd = nullptr;
      closed = true;
    }
    break;
  case WID_ITEMWND:
    if (this->itemWnd) {
      this->itemWnd->ClearNewItemMarks(0);
      this->RetireWindow(this->itemWnd);
      this->itemWnd = nullptr;
      closed = true;
      this->itemWndInfo.visible = 0;
    }
    break;
  case WID_RUNESYSTEMWND:
    if (UIWindow* found = this->LookupWindow(windowId)) {
      this->CloseWindow(WID_RUNESYSTEM_DECOMRESULTWND);
      this->RetireWindow(found);
      closed = true;
    }
    break;
  case WID_QUESTDISPLAY:
    if (this->questDisplayWnd) {
      this->RetireWindow(this->questDisplayWnd);
      this->questDisplayWnd = nullptr;
      closed = true;
    }
    break;
  case WID_EQUIPWND:
    if (this->equipWnd) {
      this->RetireWindow(this->equipWnd);
      this->equipWnd = nullptr;
      closed = true;
      this->equipWndInfo.visible = 0;
      g_session.newTitleIds.clear();
    }
    break;
  case WID_NCASHWND:
    if (this->nCashWnd) {
      this->RetireWindow(this->nCashWnd);
      this->nCashWnd = nullptr;
      closed = true;
    }
    break;
  case WID_STATUSWND:
    if (this->statusWnd) {
      this->RetireWindow(this->statusWnd);
      this->statusWnd = nullptr;
      closed = true;
      this->statusWndInfo.visible = 0;
    }
    break;
  case WID_ITEMDROPCNTWND:
    if (this->itemDropCntWnd) {
      this->RetireWindow(this->itemDropCntWnd);
      this->itemDropCntWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SAYDIALOGWND_OVERLAY:
    if (this->sayDialogOverlayWnd) {
      this->RetireWindow(this->sayDialogOverlayWnd);
      this->sayDialogOverlayWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SAYDIALOGWND:
    if (this->sayDialogWnd) {
      this->RetireWindow(this->sayDialogWnd);
      this->sayDialogWnd = nullptr;
      closed = true;
    }
    break;
  case WID_CHATROOMWND:
    if (this->chatRoomWnd) {
      this->RetireWindow(this->chatRoomWnd);
      this->chatRoomWnd = nullptr;
      closed = true;
    }
    break;
  case WID_CHOOSEWARPWND:
    if (this->chooseWarpWnd) {
      this->RetireWindow(this->chooseWarpWnd);
      this->chooseWarpWnd = nullptr;
      closed = true;
    }
    break;
  case WID_CHOOSEWND:
    if (this->choose3Wnd) {
      this->RetireWindow(this->choose3Wnd);
      this->choose3Wnd = nullptr;
      closed = true;
    }
    break;
  case WID_ITEMCOMPOSITIONWND:
    if (this->itemCompositionWnd) {
      this->RetireWindow(this->itemCompositionWnd);
      this->itemCompositionWnd = nullptr;
      closed = true;
    }
    break;
  case WID_ITEMIDENTIFYWND:
    if (this->itemIdentifyWnd) {
      this->RetireWindow(this->itemIdentifyWnd);
      this->itemIdentifyWnd = nullptr;
      closed = true;
    }
    break;
  case WID_COMBOBOXWND:
    if (this->comboBoxWnd) {
      this->RetireWindow(this->comboBoxWnd);
      this->comboBoxWnd = nullptr;
      closed = true;
    }
    break;
  case WID_COMBOBOXIDWND:
    if (this->comboBoxIDWnd) {
      this->RetireWindow(this->comboBoxIDWnd);
      this->comboBoxIDWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MENUWND:
    if (this->menuWnd) {
      this->RetireWindow(this->menuWnd);
      this->menuWnd = nullptr;
      closed = true;
    }
    break;
  case WID_CHATROOMCHANGEWND:
    if (this->chatRoomChangeWnd) {
      this->RetireWindow(this->chatRoomChangeWnd);
      this->chatRoomChangeWnd = nullptr;
      closed = true;
    }
    break;
  case WID_CHATROOMMAKEWND:
    if (this->chatRoomMakeWnd) {
      this->RetireWindow(this->chatRoomMakeWnd);
      this->chatRoomMakeWnd = nullptr;
      closed = true;
    }
    break;
  case WID_CHOOSESELLBUYWND:
    if (this->chooseSellBuyWnd) {
      g_modeMgr.currentMode->SendMsg(MM_NPC_TRADE_QUIT, 0, 0, 0, 0);
      this->RetireWindow(this->chooseSellBuyWnd);
      this->chooseSellBuyWnd = nullptr;
      closed = true;
    }
    break;
  case WID_ITEMSELLWND:
    if (this->itemSellWnd) {
      g_modeMgr.currentMode->SendMsg(MM_NPC_TRADE_QUIT, 0, 0, 0, 0);
      this->RetireWindow(this->itemSellWnd);
      this->itemSellWnd = nullptr;
      closed = true;
    }
    break;
  case WID_ITEMSELLWND2:
    if (this->itemSellWnd2) {
      this->RetireWindow(this->itemSellWnd2);
      this->itemSellWnd2 = nullptr;
      closed = true;
    }
    break;
  case WID_MERCHANTITEMPURCHASEWND:
    if (this->merchantItemPurchaseWnd) {
      this->RetireWindow(this->merchantItemPurchaseWnd);
      this->merchantItemPurchaseWnd = nullptr;
      closed = true;
    }
    break;
  case WID_ITEMPURCHASEWND:
    if (this->itemPurchaseWnd) {
      g_modeMgr.currentMode->SendMsg(MM_NPC_TRADE_QUIT, 0, 0, 0, 0);
      this->RetireWindow(this->itemPurchaseWnd);
      this->itemPurchaseWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MERCHANTITEMMYSHOPWND:
    if (this->merchantItemMyShopWnd) {
      this->RetireWindow(this->merchantItemMyShopWnd);
      this->merchantItemMyShopWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MERCHANTITEMSHOPWND:
    if (this->merchantItemShopWnd) {
      this->RetireWindow(this->merchantItemShopWnd);
      this->merchantItemShopWnd = nullptr;
      closed = true;
    }
    break;
  case WID_ITEMSHOPWND:
    if (this->itemShopWnd) {
      this->RetireWindow(this->itemShopWnd);
      this->itemShopWnd = nullptr;
      closed = true;
    }
    break;
  case WID_ITEMSHOPWND2:
    if (this->itemShopWnd2) {
      this->RetireWindow(this->itemShopWnd2);
      this->itemShopWnd2 = nullptr;
      closed = true;
    }
    break;
  case WID_PARAITEMSHOPWND:
    if (this->paraItemShopWnd) {
      this->RetireWindow(this->paraItemShopWnd);
      this->paraItemShopWnd = nullptr;
      closed = true;
    }
    break;
  case WID_PARAITEMPURCHASEWND:
    if (this->paraItemPurchaseWnd) {
      this->SendNpcMarketClose();
      this->RetireWindow(this->paraItemPurchaseWnd);
      this->paraItemPurchaseWnd = nullptr;
      closed = true;
    }
    break;
  case WID_PARARESULTWND:
    if (this->paraResultWnd) {
      this->SendNpcMarketClose();
      this->RetireWindow(this->paraResultWnd);
      this->paraResultWnd = nullptr;
      closed = true;
    }
    break;
  case WID_BARTERMARKETWND:
    if (this->barterMarketWnd) {
      this->RetireWindow(this->barterMarketWnd);
      this->barterMarketWnd = nullptr;
      closed = true;
    }
    break;
  case WID_BARTERITEMPURCHASEWND:
    if (this->barterItemPurchaseWnd) {
      if (g_modeMgr.currentMode) {
        g_modeMgr.currentMode->SendMsg(MM_NPC_BARTER_MARKET_CLOSE, 0, 0, 0, 0);
      }
      this->RetireWindow(this->barterItemPurchaseWnd);
      this->barterItemPurchaseWnd = nullptr;
      closed = true;
    }
    break;
  case WID_EXPANDEDBARTERMARKETWND:
    if (this->expandedBarterMarketWnd) {
      this->RetireWindow(this->expandedBarterMarketWnd);
      closed = true;
      this->expandedBarterMarketWnd = nullptr;
      if (this->expandedBarterItemPurchaseWnd) {
        this->CloseWindow(WID_EXPANDEDBARTERITEMPURCHASEWND);
      }
    }
    break;
  case WID_EXPANDEDBARTERITEMPURCHASEWND:
    if (this->expandedBarterItemPurchaseWnd) {
      if (g_modeMgr.currentMode) {
        g_modeMgr.currentMode->SendMsg(MM_NPC_EXPANDED_BARTER_MARKET_CLOSE, 0, 0, 0, 0);
      }
      this->RetireWindow(this->expandedBarterItemPurchaseWnd);
      closed = true;
      this->expandedBarterItemPurchaseWnd = nullptr;
      if (this->expandedBarterMarketWnd) {
        this->CloseWindow(WID_EXPANDEDBARTERMARKETWND);
      }
    }
    break;
  case WID_NOTIFYJOBLEVELUPWND:
    if (this->notifyJobLevelUpWnd) {
      this->RetireWindow(this->notifyJobLevelUpWnd);
      this->notifyJobLevelUpWnd = nullptr;
      closed = true;
    }
    break;
  case WID_NOTIFYLEVELUPWND:
    if (this->notifyLevelUpWnd) {
      this->RetireWindow(this->notifyLevelUpWnd);
      this->notifyLevelUpWnd = nullptr;
      closed = true;
    }
    break;
  case WID_NOTIFYQUESTWND:
    if (this->notifyQuestWnd) {
      this->RetireWindow(this->notifyQuestWnd);
      this->notifyQuestWnd = nullptr;
      closed = true;
    }
    break;
  case WID_NCASH_CALLWND:
    if (this->nCashCallWnd) {
      this->RetireWindow(this->nCashCallWnd);
      this->nCashCallWnd = nullptr;
      closed = true;
    }
    break;
  case WID_CARDITEMILLUSTWND:
    if (this->cardItemIllustWnd) {
      this->RetireWindow(this->cardItemIllustWnd);
      this->cardItemIllustWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MONSTERDISPLAYWND:
    if (this->monsterDisplayWnd) {
      this->RetireWindow(this->monsterDisplayWnd);
      this->monsterDisplayWnd = nullptr;
      closed = true;
    }
    break;
  case WID_RESTARTWND:
    if (this->restartWnd) {
      this->RetireWindow(this->restartWnd);
      this->restartWnd = nullptr;
      closed = true;
    }
    break;
  case WID_QUITWND:
    if (this->quitWnd) {
      this->RetireWindow(this->quitWnd);
      this->quitWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SKILLDESCRIBEWND:
    if (this->skillDescribeWnd) {
      this->RetireWindow(this->skillDescribeWnd);
      this->skillDescribeWnd = nullptr;
      closed = true;
      this->skillDescriptionVisible = 0;
    }
    break;
  case WID_ITEMPARAMCHANGEDISPLAYWND:
    if (this->itemParamChangeDisplayWnd) {
      this->RetireWindow(this->itemParamChangeDisplayWnd);
      this->itemParamChangeDisplayWnd = nullptr;
      closed = true;
    }
    break;
  case WID_COMBINEDCARDITEMCOLLECTIONWND:
    if (this->combinedCardItemCollectionWnd) {
      this->RetireWindow(this->combinedCardItemCollectionWnd);
      this->combinedCardItemCollectionWnd = nullptr;
      closed = true;
    }
    break;
  case WID_ITEMCOLLECTIONWND:
    if (this->itemCollectionWnd) {
      this->RetireWindow(this->itemCollectionWnd);
      closed = true;
      this->itemCollectionWnd = nullptr;
      if (this->itemCollectionComparisonWnd) {
        this->CloseWindow(WID_ITEMCOLLECTION_COMPARISONWND);
      }
    }
    break;
  case WID_ITEMCOLLECTION_COMPARISONWND:
    if (this->itemCollectionComparisonWnd) {
      this->RetireWindow(this->itemCollectionComparisonWnd);
      closed = true;
      this->itemCollectionComparisonWnd = nullptr;
      if (this->itemCollectionWnd) {
        this->CloseWindow(WID_ITEMCOLLECTIONWND);
      }
    }
    break;
  case WID_COMBINEDCARDITEMCOLLECTION_COMPARISONWND:
    if (this->combinedCardItemCollectionComparisonWnd) {
      this->RetireWindow(this->combinedCardItemCollectionComparisonWnd);
      this->combinedCardItemCollectionComparisonWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MINIMAPZOOMWND:
    if (this->minimapZoomWnd) {
      this->RetireWindow(this->minimapZoomWnd);
      this->minimapZoomWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SKILLLISTWND:
    if (g_windowMgr.LookupWindow(WID_SKILLDELAYINFO)) {
      this->CloseWindow(WID_SKILLDELAYINFO);
    }
    this->CloseWindow(WID_SKILLDESCRIBEWND);
    if (this->skillListWnd) {
      this->RetireWindow(this->skillListWnd);
      this->skillListWnd = nullptr;
      closed = true;
      this->skillListWndVisible = 0;
    }
    break;
  case WID_ITEMSTOREWND:
    if (this->itemStoreWnd) {
      this->RetireWindow(this->itemStoreWnd);
      this->itemStoreWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MESSENGERWND:
    if (this->messengerGroupWnd) {
      this->messengerGroupWnd->StoreInfo();
    }
    {
      int groupClosed = 0;
      if (this->CloseWindow(WID_MESSENGERGROUPWND)) {
        groupClosed = 1;
      }
      closed = groupClosed;
    }
    g_windowMgr.DiscardDraggedPartyMember();
    break;
  case WID_MESSENGERGROUPWND:
    if (this->messengerGroupWnd) {
      this->RetireWindow(this->messengerGroupWnd);
      this->messengerGroupWnd = nullptr;
      this->messengerGroupWndInfo.visible = 0;
      g_windowMgr.CloseWindow(WID_PARTYSETTINGWND_PARTYCOUNT);
      g_windowMgr.CloseWindow(WID_FRIENDOPTIONWND);
      g_windowMgr.DiscardDraggedPartyMember();
      closed = true;
    }
    break;
  case WID_MERCHANTSHOPMAKEWND:
    this->CloseWindow(WID_MERCHANTMIRRORITEMWND);
    if (this->merchantShopMakeWnd) {
      this->RetireWindow(this->merchantShopMakeWnd);
      this->merchantShopMakeWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MERCHANTMIRRORITEMWND:
    if (this->merchantMirrorItemWnd) {
      this->RetireWindow(this->merchantMirrorItemWnd);
      this->merchantMirrorItemWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MERCHANTITEMWND:
    if (this->merchantItemWnd) {
      this->RetireWindow(this->merchantItemWnd);
      this->merchantItemWnd = nullptr;
      closed = true;
      this->merchantItemWndVisible = 0;
    }
    break;
  case WID_CANDIDATEWND:
    if (this->candidateWnd) {
      this->RetireWindow(this->candidateWnd);
      this->candidateWnd = nullptr;
      closed = true;
    }
    break;
  case WID_COMPOSITIONWND:
    if (this->compositionWnd) {
      this->RetireWindow(this->compositionWnd);
      this->compositionWnd = nullptr;
      closed = true;
    }
    break;
  case WID_NOTIFYITEMOBTAINWND:
    if (this->notifyItemObtainWnd) {
      this->RetireWindow(this->notifyItemObtainWnd);
      this->notifyItemObtainWnd = nullptr;
      closed = true;
    }
    break;
  case WID_NPCEDITDIALOGWND:
    if (this->npcEditDialogWnd) {
      this->RetireWindow(this->npcEditDialogWnd);
      this->npcEditDialogWnd = nullptr;
      closed = true;
    }
    break;
  case WID_NPCTEXTEDITDIALOGWND:
    if (this->npcTextEditDialogWnd) {
      this->RetireWindow(this->npcTextEditDialogWnd);
      this->npcTextEditDialogWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SKILLNAMECHANGEWND:
    if (this->skillNameChangeWnd) {
      this->RetireWindow(this->skillNameChangeWnd);
      this->skillNameChangeWnd = nullptr;
      closed = true;
    }
    break;
  case WID_GUILDHELPERWND:
    if (this->guildHelperWnd) {
      this->guildHelperWnd->StoreInfo();
      this->RetireWindow(this->guildHelperWnd);
      this->guildHelperWnd = nullptr;
      closed = true;
    }
    break;
  case WID_GUILDTIPWND:
    if (this->guildTipWnd) {
      this->RetireWindow(this->guildTipWnd);
      this->guildTipWnd = nullptr;
      closed = true;
    }
    break;
  case WID_CREATEGUILDWND_MODE_0:
    if (this->createGuildWnd) {
      this->RetireWindow(this->createGuildWnd);
      this->createGuildWnd = nullptr;
      closed = true;
    }
    break;
  case WID_CREATEGUILDWND_MODE_1:
    if (this->createGuildAlternateWnd) {
      this->RetireWindow(this->createGuildAlternateWnd);
      this->createGuildAlternateWnd = nullptr;
      closed = true;
    }
    break;
  case WID_GUILDWND:
  {
    int nothingClosed = 1;
    if (g_windowMgr.CloseWindow(WID_GUILDINFOMANAGEWND)) {
      nothingClosed = 0;
    }
    if (g_windowMgr.CloseWindow(WID_GUILDMEMBERMANAGEWND)) {
      nothingClosed = 0;
    }
    if (g_windowMgr.CloseWindow(WID_GUILDPOSITIONMANAGEWND)) {
      nothingClosed = 0;
    }
    if (g_windowMgr.CloseWindow(WID_GUILDSKILLWND)) {
      nothingClosed = 0;
    }
    if (g_windowMgr.CloseWindow(WID_GUILDBANISHEDMEMBERWND)) {
      nothingClosed = 0;
    }
    if (g_windowMgr.CloseWindow(WID_GUILDNOTICEWND)) {
      nothingClosed = 0;
    }
    if (g_windowMgr.CloseWindow(WID_GUILDTOTALINFOWND)) {
      nothingClosed = 0;
    }
    closed = nothingClosed == 0;
    if (g_windowMgr.comboBoxWnd) {
      g_windowMgr.CloseWindow(WID_COMBOBOXWND);
    }
    break;
  }
  case WID_GUILDMEMBERMANAGEWND:
    if (this->guildMemberManageWnd) {
      this->guildMemberManageWnd->StoreInfo();
      this->RetireWindow(this->guildMemberManageWnd);
      this->guildMemberManageWnd = nullptr;
      closed = true;
    }
    break;
  case WID_GUILDPOSITIONMANAGEWND:
    if (this->guildPositionManageWnd) {
      this->guildPositionManageWnd->StoreInfo();
      this->RetireWindow(this->guildPositionManageWnd);
      this->guildPositionManageWnd = nullptr;
      closed = true;
    }
    break;
  case WID_GUILDSKILLWND:
    if (this->guildSkillWnd) {
      this->guildSkillWnd->StoreInfo();
      this->RetireWindow(this->guildSkillWnd);
      this->guildSkillWnd = nullptr;
      closed = true;
    }
    break;
  case WID_GUILDBANISHEDMEMBERWND:
    if (this->guildBanishedMemberWnd) {
      this->guildBanishedMemberWnd->StoreInfo();
      this->RetireWindow(this->guildBanishedMemberWnd);
      this->guildBanishedMemberWnd = nullptr;
      closed = true;
    }
    break;
  case WID_GUILDNOTICEWND:
    if (this->guildNoticeWnd) {
      this->guildNoticeWnd->StoreInfo();
      this->RetireWindow(this->guildNoticeWnd);
      this->guildNoticeWnd = nullptr;
      closed = true;
    }
    break;
  case WID_GUILDTOTALINFOWND:
    if (this->guildTotalInfoWnd) {
      this->guildTotalInfoWnd->StoreInfo();
      this->RetireWindow(this->guildTotalInfoWnd);
      this->guildTotalInfoWnd = nullptr;
      closed = true;
    }
    break;
  case WID_GUILDINFOMANAGEWND:
    if (this->guildInfoManageWnd) {
      this->guildInfoManageWnd->StoreInfo();
      this->RetireWindow(this->guildInfoManageWnd);
      this->guildInfoManageWnd = nullptr;
      closed = true;
    }
    break;
  case WID_ILLUSTWND:
    if (this->illustWnd) {
      this->RetireWindow(this->illustWnd);
      this->illustWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MULTIILLUSTWND_SLOT_0:
  case WID_MULTIILLUSTWND_SLOT_1:
  case WID_MULTIILLUSTWND_SLOT_2:
  case WID_MULTIILLUSTWND_SLOT_3:
  case WID_MULTIILLUSTWND_SLOT_4:
  case WID_MULTIILLUSTWND_SLOT_5:
  case WID_MULTIILLUSTWND_SLOT_6:
  case WID_MULTIILLUSTWND_SLOT_7:
  case WID_MULTIILLUSTWND_SLOT_8:
  case WID_MULTIILLUSTWND_SLOT_9:
    if (this->multiIllustWnds[id - 216]) {
      this->RetireWindow(this->multiIllustWnds[id - 216]);
      this->multiIllustWnds[id - 216] = nullptr;
      closed = true;
    }
    break;
  case WID_GUILDBANREASONDESCWND:
    if (this->guildBanReasonDescWnd) {
      this->RetireWindow(this->guildBanReasonDescWnd);
      this->guildBanReasonDescWnd = nullptr;
      closed = true;
    }
    break;
  case WID_GUILDLEAVEREASONDESCWND:
    if (this->guildLeaveReasonDescWnd) {
      this->RetireWindow(this->guildLeaveReasonDescWnd);
      this->guildLeaveReasonDescWnd = nullptr;
      closed = true;
    }
    break;
  case WID_FRIENDOPTIONWND:
    if (this->friendOptionWnd) {
      this->RetireWindow(this->friendOptionWnd);
      this->friendOptionWnd = nullptr;
      closed = true;
    }
    break;
  case WID_PARTYSETTINGWND_PARTYCOUNT:
    if (this->partySettingWnd) {
      this->RetireWindow(this->partySettingWnd);
      this->partySettingWnd = nullptr;
      closed = true;
    }
    break;
  case WID_PARTYINVITATIONTOWND:
    if (this->partyInvitationToWnd) {
      this->RetireWindow(this->partyInvitationToWnd);
      this->partyInvitationToWnd = nullptr;
      closed = true;
    }
    break;
  case WID_PARTYSETTINGWND_HEIGHT_220:
    this->CloseWindow(WID_PARTYSETTINGWND_PARTYCOUNT);
    closed = true;
    break;
  case WID_TIPOFTHEDAYWND:
    if (this->tipOfTheDayWnd) {
      this->RetireWindow(this->tipOfTheDayWnd);
      this->tipOfTheDayWnd = nullptr;
      closed = true;
    }
    break;
  case WID_JOINGUILDACCEPTWND:
    if (this->joinGuildAcceptWnd) {
      this->RetireWindow(this->joinGuildAcceptWnd);
      this->joinGuildAcceptWnd = nullptr;
      closed = true;
    }
    break;
  case WID_ALLYGUILDACCEPTWND:
    if (this->allyGuildAcceptWnd) {
      this->RetireWindow(this->allyGuildAcceptWnd);
      this->allyGuildAcceptWnd = nullptr;
      closed = true;
    }
    break;
  case WID_JOINPARTYACCEPTWND:
    if (this->joinPartyAcceptWnd) {
      this->RetireWindow(this->joinPartyAcceptWnd);
      this->joinPartyAcceptWnd = nullptr;
      closed = true;
    }
    break;
  case WID_COUPLEACCEPTWND:
    if (this->coupleAcceptWnd) {
      this->RetireWindow(this->coupleAcceptWnd);
      this->coupleAcceptWnd = nullptr;
      closed = true;
    }
    break;
  case WID_STARPLACEACCEPTWND:
    if (this->starPlaceAcceptWnd) {
      this->RetireWindow(this->starPlaceAcceptWnd);
      this->starPlaceAcceptWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MIXACCEPTWND:
    if (this->mixAcceptWnd) {
      this->RetireWindow(this->mixAcceptWnd);
      this->mixAcceptWnd = nullptr;
      closed = true;
    }
    break;
  case WID_YOURITEMWND:
    if (this->yourItemWnd) {
      this->RetireWindow(this->yourItemWnd);
      this->yourItemWnd = nullptr;
      closed = true;
    }
    break;
  case WID_BABYACCEPTWND:
    if (this->babyAcceptWnd) {
      this->RetireWindow(this->babyAcceptWnd);
      this->babyAcceptWnd = nullptr;
      closed = true;
    }
    break;
  case WID_BABYACCEPTWND2:
    if (this->babyAcceptWnd2) {
      this->RetireWindow(this->babyAcceptWnd2);
      this->babyAcceptWnd2 = nullptr;
      closed = true;
    }
    break;
  case WID_EXCHANGEACCEPTWND:
    if (this->exchangeAcceptWnd) {
      this->RetireWindow(this->exchangeAcceptWnd);
      this->exchangeAcceptWnd = nullptr;
      closed = true;
    }
    break;
  case WID_PASSWORDWND:
    if (this->passwordWnd) {
      this->RetireWindow(this->passwordWnd);
      this->passwordWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MAKETARGETLISTWND:
    if (this->makeTargetListWnd) {
      this->RetireWindow(this->makeTargetListWnd);
      this->makeTargetListWnd = nullptr;
    }
    break;
  case WID_ITEMREPAIRWND:
    if (this->itemRepairWnd) {
      this->RetireWindow(this->itemRepairWnd);
      this->itemRepairWnd = nullptr;
    }
    break;
  case WID_WEAPONREFINEWND:
    if (this->weaponRefineWnd) {
      this->RetireWindow(this->weaponRefineWnd);
      this->weaponRefineWnd = nullptr;
    }
    break;
  case WID_MAKETARGETPROCESSWND:
    if (this->makeTargetProcessWnd) {
      this->RetireWindow(this->makeTargetProcessWnd);
      this->makeTargetProcessWnd = nullptr;
    }
    break;
  case WID_MAKETARGETRESULTWND:
    if (this->makeTargetResultWnd) {
      this->RetireWindow(this->makeTargetResultWnd);
      this->makeTargetResultWnd = nullptr;
    }
    break;
  case WID_KEYSTROKEWND:
    if (this->keyStrokeWnd) {
      this->RetireWindow(this->keyStrokeWnd);
      this->keyStrokeWnd = nullptr;
    }
    break;
  case WID_EMOTIONWND:
    if (this->emotionWnd) {
      this->RetireWindow(this->emotionWnd);
      this->emotionWnd = nullptr;
      closed = true;
    }
    break;
  case WID_CASHEMOTIONLISTWND:
    if (this->cashEmotionListWnd) {
      this->RetireWindow(this->cashEmotionListWnd);
      this->cashEmotionListWnd = nullptr;
      closed = true;
    }
    break;
  case WID_PETINFOWND:
    if (this->petInfoWnd) {
      this->RetireWindow(this->petInfoWnd);
      this->petInfoWnd = nullptr;
      closed = true;
    }
    break;
  case WID_PETEGGLISTWND:
    if (this->petEggListWnd) {
      this->RetireWindow(this->petEggListWnd);
      this->petEggListWnd = nullptr;
      closed = true;
      g_modeMgr.currentMode->SendMsg(MM_PETEGG_SELECT_FROM_LIST, -1, 0, 0, 0);
    }
    break;
  case WID_PETTAMINGDECEIVEWND:
    if (this->petTamingDeceiveWnd) {
      this->RetireWindow(this->petTamingDeceiveWnd);
      this->petTamingDeceiveWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MAKINGARROWLISTWND:
    if (this->makingArrowListWnd) {
      this->RetireWindow(this->makingArrowListWnd);
      this->makingArrowListWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SELECTCARTWND:
    if (this->selectCartWnd) {
      this->RetireWindow(this->selectCartWnd);
      this->selectCartWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SPELLLISTWND:
    if (this->spellListWnd) {
      this->RetireWindow(this->spellListWnd);
      this->spellListWnd = nullptr;
      closed = true;
    }
    break;
  case WID_PROHIBITLISTWND:
    if (this->prohibitListWnd) {
      this->RetireWindow(this->prohibitListWnd);
      this->prohibitListWnd = nullptr;
      closed = true;
    }
    break;
  case WID_BOOKWND:
    if (this->bookWnd) {
      this->RetireWindow(this->bookWnd);
      this->bookWnd = nullptr;
      closed = true;
    }
    break;
  case WID_JOINFRIENDACCEPTWND:
    if (this->joinFriendAcceptWnd) {
      this->RetireWindow(this->joinFriendAcceptWnd);
      this->joinFriendAcceptWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SECONDPASSWORDINPUTWND:
    if (this->secondPasswordInputWnd) {
      this->RetireWindow(this->secondPasswordInputWnd);
      this->secondPasswordInputWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SECONDPASSWORDEDITWND:
    if (this->secondPasswordEditWnd) {
      this->RetireWindow(this->secondPasswordEditWnd);
      this->secondPasswordEditWnd = nullptr;
      closed = true;
    }
    break;
  case WID_HOMUNINFOWND:
    if (this->homunInfoWnd) {
      this->RetireWindow(this->homunInfoWnd);
      this->homunInfoWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SKILLLISTWND_SKILLTAB_0:
    if (this->homunculusSkillWnd) {
      this->RetireWindow(this->homunculusSkillWnd);
      this->homunculusSkillWnd = nullptr;
      closed = true;
      this->homunculusSkillWndVisible = 0;
    }
    break;
  case WID_MERINFOWND:
    if (this->mercenaryInfoWnd) {
      this->RetireWindow(this->mercenaryInfoWnd);
      this->mercenaryInfoWnd = nullptr;
      closed = true;
    }
    break;
  case WID_REPLAYCONTROLWND:
    this->RetireWindow(this->replayControlWnd);
    this->replayControlWnd = nullptr;
    closed = true;
    break;
  case WID_REPLAYRECCONTROLWND:
    if (this->replayRecordControlWnd) {
      this->RetireWindow(this->replayRecordControlWnd);
      this->replayRecordControlWnd = nullptr;
      closed = true;
    }
    break;
  case WID_NAVIGATIONV4WND:
    if (this->navigationWnd) {
      this->RetireWindow(this->navigationWnd);
      this->navigationWnd = nullptr;
      closed = true;
    }
    break;
  case WID_NAVIGATIONHELPWND:
    if (UIWindow* found = this->LookupWindow(WID_NAVIGATIONHELPWND)) {
      this->RetireWindow(found);
      closed = true;
    }
    break;
  case WID_SKILLLISTWND_SKILLTAB_1:
    if (this->mercenarySkillWnd) {
      this->RetireWindow(this->mercenarySkillWnd);
      this->mercenarySkillWnd = nullptr;
      closed = true;
      this->mercenarySkillWndVisible = 0;
    }
    break;
  case WID_AUTOMESSAGEWND:
    if (this->autoMessageWnd) {
      this->RetireWindow(this->autoMessageWnd);
      this->autoMessageWnd = nullptr;
      closed = true;
    }
    break;
  case WID_CHANGENAMEWND:
    if (this->changeNameWnd) {
      this->RetireWindow(this->changeNameWnd);
      this->changeNameWnd = nullptr;
      closed = true;
    }
    break;
  case WID_REBIRTHWND:
    if (this->rebirthWnd) {
      this->RetireWindow(this->rebirthWnd);
      this->rebirthWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SUBCHATHISWND:
    if (this->subChatHistoryWnd) {
      this->subChatHistoryWnd->StoreInfo();
      this->RetireWindow(this->subChatHistoryWnd);
      this->subChatHistoryWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SUBCHATHISWND2:
    if (this->secondSubChatHistoryWnd) {
      this->secondSubChatHistoryWnd->StoreInfo();
      this->RetireWindow(this->secondSubChatHistoryWnd);
      this->secondSubChatHistoryWnd = nullptr;
      closed = true;
    }
    break;
  case WID_BATTLEMSGOPTIONWND:
    if (this->battleMsgOptionWnd) {
      this->RetireWindow(this->battleMsgOptionWnd);
      this->battleMsgOptionWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SUBCHATMINIWND:
    if (this->subChatMiniWnd) {
      this->RetireWindow(this->subChatMiniWnd);
      this->subChatMiniWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MEMORIALDUNWND:
    if (this->memorialDunWnd) {
      this->memorialDunWnd->ResetDungeonInfo();
      this->RetireWindow(this->memorialDunWnd);
      this->memorialDunWnd = nullptr;
      closed = true;
      g_session.memorialWindowOpen = 0;
    }
    break;
  case WID_EQUIPWND_VIEWOTHER_1:
    if (this->otherEquipWnd) {
      this->RetireWindow(this->otherEquipWnd);
      this->otherEquipWnd = nullptr;
      closed = true;
    }
    break;
  case WID_ROMAPWND:
    if (this->roMapWnd) {
      this->RetireWindow(this->roMapWnd);
      this->roMapWnd = nullptr;
      closed = true;
      if (this->navigationWnd) {
        g_navigationManager.hideWindow = false;
        this->navigationWnd->RefreshLayout();
      }
    }
    break;
  case WID_ITEMSTORESUBWND_TAB_0:
  case WID_ITEMSTORESUBWND_TAB_1:
  case WID_ITEMSTORESUBWND_TAB_2:
  case WID_ITEMSTORESUBWND_TAB_3:
  case WID_ITEMSTORESUBWND_TAB_4:
  case WID_ITEMSTORESUBWND_TAB_5:
  case WID_ITEMSTORESUBWND_TAB_6:
    if (this->itemStoreTabWnds[id - 146]) {
      this->RetireWindow(this->itemStoreTabWnds[id - 146]);
      this->itemStoreTabWnds[id - 146] = nullptr;
      closed = true;
      if (this->itemStoreWnd) {
        this->itemStoreWnd->SetTabChecked(id - 146, false);
      }
    }
    break;
  case WID_ITEMSTORESUBWND_TAB_7:
    if (this->itemStoreLastTabWnd) {
      this->RetireWindow(this->itemStoreLastTabWnd);
      this->itemStoreLastTabWnd = nullptr;
      closed = true;
      if (this->itemStoreWnd) {
        this->itemStoreWnd->SetTabChecked(7, false);
      }
    }
    break;
  case WID_ITEMSTOREFINDWND:
    if (this->itemStoreFindWnd) {
      this->RetireWindow(this->itemStoreFindWnd);
      this->itemStoreFindWnd = nullptr;
      closed = true;
    }
    break;
  case WID_PARTYBOOKINGHELPWND:
    if (this->partyBookingHelpWnd) {
      this->RetireWindow(this->partyBookingHelpWnd);
      this->partyBookingHelpWnd = nullptr;
      closed = true;
    }
    break;
  case WID_JOBLISTWND:
    if (this->jobListWnd) {
      this->RetireWindow(this->jobListWnd);
      this->jobListWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SEEKPARTYWND:
    if (this->seekPartyWnd) {
      this->RetireWindow(this->seekPartyWnd);
      this->seekPartyWnd = nullptr;
      closed = true;
      g_session.m_partyBooking.seekWindowOpen = 0;
    }
    break;
  case WID_SEEKPARTYMBWND:
    if (this->seekPartyMessageWnd) {
      this->RetireWindow(this->seekPartyMessageWnd);
      this->seekPartyMessageWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SEEKPARTYLISTWND:
    if (this->seekPartyListWnd) {
      this->RetireWindow(this->seekPartyListWnd);
      this->seekPartyListWnd = nullptr;
      closed = true;
    }
    break;
  case WID_ESCOPTIONWND:
    if (this->escOptionWnd) {
      this->RetireWindow(this->escOptionWnd);
      this->escOptionWnd = nullptr;
      closed = true;
    }
    break;
  case WID_HOTKEYWND:
  case WID_RELOADLUASCRIPTWND:
  case WID_QUIKSLOTWND:
  case WID_BATTLEFIELD_DESCRIBEWND:
  case WID_BATTLEFIELD_STATUSWND:
  case WID_BATTLEFIELD_HELPWND:
  case WID_UNKNOWN_171:
  case WID_SEARCH_STORE_INFO:
  case WID_SHOWINFO_TESTLAYER:
  case WID_EXMACRO_SETUPWND:
    if (this->LookupWindow(windowId)) {
      this->CloseLayoutWindow(windowId);
      closed = true;
    }
    break;
  case WID_JOINTO_BATTLEFIELDWND:
  case WID_ENTRYQUEUESTANDBYWND:
  case WID_ENTRYQUEUEREQUESTWND:
  case WID_ENTRYQUEUEHELPWND:
  case WID_MERGEITEMWND:
  case WID_MERCHANTITEMPURCHASEMSGWND:
  case WID_MERCHANTITEMLOGWND_MODE_0:
  case WID_MERCHANTITEMLOGWND_MODE_1:
  case WID_RENEWDETAILQUESTINFOWND:
  case WID_RPIMAGEWND2:
    if (UIWindow* found = this->LookupWindow(windowId)) {
      this->RetireWindow(found);
      closed = true;
    }
    break;
  case WID_MERCHANTSHOPMAKEWND_MODE_1:
    this->CloseWindow(WID_MERCHANTMIRRORITEMWND_MODE_1);
    if (this->buyingShopMakeWnd) {
      this->RetireWindow(this->buyingShopMakeWnd);
      this->buyingShopMakeWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MERCHANTMIRRORITEMWND_MODE_1:
    if (this->buyingShopMirrorItemWnd) {
      this->RetireWindow(this->buyingShopMirrorItemWnd);
      this->buyingShopMirrorItemWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MERCHANTITEMMYSHOPWND_MODE_1:
    if (this->buyingShopMyItemsWnd) {
      this->RetireWindow(this->buyingShopMyItemsWnd);
      this->buyingShopMyItemsWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MERCHANTITEMSHOPWND_MODE_1:
    if (this->buyingShopItemsWnd) {
      this->RetireWindow(this->buyingShopItemsWnd);
      this->buyingShopItemsWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MERCHANTITEMPURCHASEWND_MODE_1:
    if (this->buyingShopPurchaseWnd) {
      this->RetireWindow(this->buyingShopPurchaseWnd);
      this->buyingShopPurchaseWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MERCHANTMIRRORITEMWND_MODE_2:
    if (this->purchaseMirrorItemWnd) {
      this->RetireWindow(this->purchaseMirrorItemWnd);
      this->purchaseMirrorItemWnd = nullptr;
      closed = true;
    }
    break;
  case WID_COLLECTIONSYSTEMWND:
    if (this->collectionSystemWnd) {
      this->RetireWindow(this->collectionSystemWnd);
      this->collectionSystemWnd = nullptr;
      closed = true;
    }
    break;
  case WID_CLANINFOMANAGEWND:
    if (this->clanInfoManageWnd) {
      this->clanInfoManageWnd->StoreInfo();
      this->RetireWindow(this->clanInfoManageWnd);
      this->clanInfoManageWnd = nullptr;
      closed = true;
    }
    break;
  case WID_BANK_NEWWND:
    if (this->bankNewWnd) {
      this->RetireWindow(this->bankNewWnd);
      this->bankNewWnd = nullptr;
      closed = true;
    }
    break;
  case WID_GUILD_STORAGE_LOG:
    if (this->guildStorageLogWnd) {
      this->RetireWindow(this->guildStorageLogWnd);
      this->guildStorageLogWnd = nullptr;
      closed = true;
    }
    break;
  case WID_OPENMAILBOXWND:
    if (this->openMailBoxWnd) {
      this->RetireWindow(this->openMailBoxWnd);
      this->openMailBoxWnd = nullptr;
      closed = true;
    }
    break;
  case WID_RODEXINBOXWND:
    if (this->rodexInboxWnd) {
      HeaderOnlyPacket packet;
      packet.id = ID_CZ_CLOSE_RODEXBOX;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
      this->RetireWindow(this->rodexInboxWnd);
      this->rodexInboxWnd = nullptr;
      closed = true;
      if (this->openMailBoxWnd) {
        this->CloseWindow(WID_OPENMAILBOXWND);
      }
    }
    break;
  case WID_RODEXCOMPOSEWND:
    if (this->rodexComposeWnd) {
      HeaderOnlyPacket packet;
      packet.id = ID_CZ_REQ_CANCEL_WRITE_RODEX;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
      g_session.RestoreMailAttachments();
      g_session.ClearMailAttachments();
      this->RetireWindow(this->rodexComposeWnd);
      this->rodexComposeWnd = nullptr;
      closed = true;
    }
    break;
  case WID_RODEXCONTENTSWND:
    if (this->rodexContentsWnd) {
      g_session.ClearMailAttachments();
      this->RetireWindow(this->rodexContentsWnd);
      this->rodexContentsWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SECONDCOSTUMEWND:
    if (this->secondCostumeWnd) {
      this->RetireWindow(this->secondCostumeWnd);
      this->secondCostumeWnd = nullptr;
      closed = true;
    }
    break;
  case WID_OPENROULLETTEWND:
    if (this->openRoulletteWnd) {
      this->RetireWindow(this->openRoulletteWnd);
      this->openRoulletteWnd = nullptr;
      closed = true;
    }
    break;
  case WID_ROULLETTEWND:
    if (this->roulletteWnd) {
      HeaderOnlyPacket packet;
      packet.id = ID_CZ_REQ_CLOSE_ROULETTE;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
      g_rouletteMgr->Reset();
      this->RetireWindow(this->roulletteWnd);
      this->roulletteWnd = nullptr;
      closed = true;
    }
    break;
  case WID_SHORTCUTWND:
    if (this->shortCutWnd) {
      this->RetireWindow(this->shortCutWnd);
      this->shortCutWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MINIMAPWND:
    if (this->miniMapWnd) {
      this->RetireWindow(this->miniMapWnd);
      this->miniMapWnd = nullptr;
      closed = true;
    }
    break;
  case WID_EDITCTRLWND:
    if (this->editCtrlWnd) {
      this->RetireWindow(this->editCtrlWnd);
      this->editCtrlWnd = nullptr;
      closed = true;
    }
    break;
  case WID_ROUNDBOXTOOLTIPWND:
    if (this->roundBoxTooltipWnd) {
      this->RetireWindow(this->roundBoxTooltipWnd);
      this->roundBoxTooltipWnd = nullptr;
      closed = true;
      this->roundBoxTooltipVisible = 0;
    }
    break;
  case WID_CAPTCHAREGISTERWND:
    if (this->captchaRegisterWnd) {
      this->RetireWindow(this->captchaRegisterWnd);
      this->captchaRegisterWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MACRODETECTORWND:
    if (this->macroDetectorWnd) {
      this->RetireWindow(this->macroDetectorWnd);
      this->macroDetectorWnd = nullptr;
      closed = true;
      this->macroDetectorEditWnd = nullptr;
    }
    break;
  case WID_MACROREPORTERWND:
    if (this->macroReporterWnd) {
      this->RetireWindow(this->macroReporterWnd);
      this->macroReporterWnd = nullptr;
      closed = true;
      this->macroReporterWndInfo.visible = false;
    }
    break;
  case WID_MACROUSERINFOWND:
    if (this->macroUserInfoWnd) {
      this->RetireWindow(this->macroUserInfoWnd);
      this->macroUserInfoWnd = nullptr;
      closed = true;
    }
    break;
  case WID_CAPTCHAPREVIEWWND:
    if (this->captchaPreviewWnd) {
      this->RetireWindow(this->captchaPreviewWnd);
      this->captchaPreviewWnd = nullptr;
      closed = true;
    }
    break;
  case WID_LOGINOTPWND:
    if (UIWindow* found = this->LookupWindow(windowId)) {
      this->RetireWindow(found);
      this->loginOTPWnd = nullptr;
      closed = true;
    }
    break;
  case WID_CASHSHOP_WND:
    if (this->cashShopWnd) {
      this->RetireWindow(this->cashShopWnd);
      this->cashShopWnd = nullptr;
      closed = true;
      HeaderOnlyPacket packet;
      packet.id = ID_CZ_SE_CASHSHOP_CLOSE;
      GetRagConnection().Send(GetRagConnection().GetPacketSize(packet.id), &packet);
    }
    break;
  case WID_TIPBOXWND:
    if (this->tipboxWnd) {
      this->RetireWindow(this->tipboxWnd);
      this->tipboxWnd = nullptr;
      closed = true;
    }
    break;
  case WID_RENEWQUESTWND:
    if (UIWindow* found = this->LookupWindow(windowId)) {
      this->RetireWindow(found);
      this->questWndVisible = 0;
      closed = true;
    }
    break;
  case WID_ADVENPARTYBOARDWND:
    if (this->advenPartyBoardWnd) {
      this->advenPartyBoardWnd->StoreInfo();
      this->RetireWindow(this->advenPartyBoardWnd);
      this->advenPartyBoardWnd = nullptr;
      closed = true;
    }
    break;
  case WID_REGISTERPARTYWND:
    if (this->registerPartyWnd) {
      this->registerPartyWnd->StoreInfo();
      this->RetireWindow(this->registerPartyWnd);
      this->registerPartyWnd = nullptr;
      closed = true;
    }
    break;
  case WID_REQUESTJOINPARTYWND:
    if (this->requestJoinPartyWnd) {
      this->RetireWindow(this->requestJoinPartyWnd);
      this->requestJoinPartyWnd = nullptr;
      closed = true;
    }
    break;
  case WID_APPLYFORPARTYWND:
    if (this->applyForPartyWnd) {
      this->applyForPartyWnd->StoreInfo();
      this->RetireWindow(this->applyForPartyWnd);
      this->applyForPartyWnd = nullptr;
      closed = true;
    }
    break;
  case WID_MACROBLACKLISTCHECKWND:
    if (this->macroBlackListCheckWnd) {
      this->RetireWindow(this->macroBlackListCheckWnd);
      this->macroBlackListCheckWnd = nullptr;
    }
    break;
  case WID_WAITDBSAVEWND:
    if (this->waitDBSaveWnd) {
      this->RetireWindow(this->waitDBSaveWnd);
      this->waitDBSaveWnd = nullptr;
      closed = true;
    }
    break;
  default:
    if (UIWindow* found = this->LookupWindow(windowId)) {
      this->RetireWindow(found);
      closed = true;
    }
    break;
  }

  auto entry = this->windows.find(windowId);
  if (entry != this->windows.end()) {
    this->windows.erase(entry);
  }

  if (closed) {
    this->RemoveFromWindowHistory(id);
  }

  return closed;
}

// OFFSET: 0x00AA27B0
// FUNCTION: fn_17217
void UIWindowMgr::ShowDropDown(UIWindow* owner, UIWindow* child, int x, int y) {
  CUIDropDownBox*& popup = this->dropDownBoxWnd;
  CUIDropDownBox* existing = popup;
  if (existing && existing->geometry.visible != 0) {
    existing->Detach();
    popup->Show(WINDOW_HIDDEN);
    existing = popup;
  }

  if (!existing) {
    popup = new CUIDropDownBox();
  }

  popup->Attach(owner, child);
  popup->Move(x, y);

  auto& rendered = this->rendered;
  if (rendered.end() != std::find(rendered.begin(), rendered.end(), popup)) {
    [&](UIWindowMgr& mgr, UIWindow* window) {
      if (!window || (mgr.roMapWnd != nullptr && mgr.navigationWnd != window)) {
        return;
      }

      if (mgr.LookupWindow(WID_NEWMAKECHARWND) || mgr.LookupWindow(WID_MAKECHARWND) || mgr.LookupWindow(WID_SECONDPASSWORDINPUTWND) || mgr.LookupWindow(WID_SECONDPASSWORDEDITWND)) {
        return;
      }

      const int id = window->geometry.id;
      int companion = -1;

      if (id == WID_ITEMCOLLECTIONWND) {
        companion = 234;
      }
      if (id == WID_COMBINEDCARDITEMCOLLECTIONWND) {
        companion = 250;
      }

      if (companion != -1) {
        for (auto it = mgr.rendered.begin(); it != mgr.rendered.end(); ++it) {
          if ((*it)->geometry.id == companion) {
            [&](UIWindowMgr& mgr, std::list<UIWindow*>::iterator entry) {

              UIWindow* window = *entry;

              mgr.rendered.erase(entry);

              mgr.rendered.push_back(window);

            }(mgr, it);
            break;
          }
        }
      }

      const auto end = mgr.rendered.end();
      const auto entry = std::find(mgr.rendered.begin(), end, window);

      if (entry != end) {
        mgr.rendered.erase(entry);
        mgr.rendered.push_back(window);
      }
    }(*this, popup);
  } else {
    UIWindow* window = popup;
    rendered.push_back(window);
  }

  popup->Show(WINDOW_VISIBLE);
}

// OFFSET: 0x00AA2A00
// FUNCTION: fn_17218
void UIWindowMgr::ShowWaitDBSaveWindow() {
  if (this->waitDBSaveWnd != nullptr) {
    return;
  }

  this->waitDBSaveWnd = new UIWaitDBSaveWnd();
  this->waitDBSaveWnd->CreateWithSize(g_renderer->viewport.width, g_renderer->viewport.height);
  this->waitDBSaveWnd->Move(0, 0);
  this->waitDBSaveWnd->SetId(WID_WAITDBSAVEWND);
  UIWindow* added = this->waitDBSaveWnd;
  this->rendered.push_back(added);
  [&](UIWindowMgr& mgr, UIWindow* window) {
    if (!window || (mgr.roMapWnd != nullptr && mgr.navigationWnd != window)) {
      return;
    }

    if (mgr.LookupWindow(WID_NEWMAKECHARWND) || mgr.LookupWindow(WID_MAKECHARWND) || mgr.LookupWindow(WID_SECONDPASSWORDINPUTWND) || mgr.LookupWindow(WID_SECONDPASSWORDEDITWND)) {
      return;
    }

    const int id = window->geometry.id;
    int companion = -1;

    if (id == WID_ITEMCOLLECTIONWND) {
      companion = 234;
    }
    if (id == WID_COMBINEDCARDITEMCOLLECTIONWND) {
      companion = 250;
    }

    if (companion != -1) {
      for (auto it = mgr.rendered.begin(); it != mgr.rendered.end(); ++it) {
        if ((*it)->geometry.id == companion) {
          [&](UIWindowMgr& mgr, std::list<UIWindow*>::iterator entry) {

            UIWindow* window = *entry;

            mgr.rendered.erase(entry);

            mgr.rendered.push_back(window);

          }(mgr, it);
          break;
        }
      }
    }

    const auto end = mgr.rendered.end();
    const auto entry = std::find(mgr.rendered.begin(), end, window);

    if (entry != end) {
      mgr.rendered.erase(entry);
      mgr.rendered.push_back(window);
    }
  }(*this, this->waitDBSaveWnd);

  this->waitDBSaveWnd->Show(WINDOW_VISIBLE);
}

// OFFSET: 0x00AA35F0
// FUNCTION: fn_17221
bool UIWindowMgr::ProcessShortcutKey(int action) {
  if (action != 4) {
    return false;
  }

  const int hotkey = this->GetHotkeyBehavior();
  if (hotkey == -1) {
    return false;
  }

  if (g_replayAnimationScaling != 0 && hotkey != HK_REPLAY_STARTSTOP + 100 && hotkey != HK_REPLAY_SPEEDP + 100 && hotkey != HK_REPLAY_SPEEDN + 100) {
    const ReplayOptions& options = Replay::Instance().header.options;
    if (
      hotkey != HK_MINIMAP_ONOFF + 100 && hotkey != HK_MAPWND_ONOFF + 100 && hotkey != HK_GAGE_ONOFF + 100 && hotkey != HK_QUESTWND_ONOFF + 100 &&
      hotkey != HK_EXEWND_ONOFF + 100
    ) {
      if (hotkey == HK_BASICINFOWND_MINI + 100) {
        if (options.Get(ReplayRecordOption::BasicInfo) == 0) {
          goto fail;
        }
      } else if (
        hotkey == HK_EQUIPWND_ONOFF + 100 || hotkey == HK_MEMORIALWND_ONOFF + 100 || hotkey == HK_PETWND_ONOFF + 100 || hotkey == HK_HOMUNWND_ONOFF + 100
      ) {
        if (options.Get(ReplayRecordOption::Equip) == 0) {
          goto fail;
        }
      } else if (hotkey == HK_ITEMWND_ONOFF + 100 || hotkey == HK_CARTWND_ONOFF + 100) {
        if (options.Get(ReplayRecordOption::Item) == 0) {
          goto fail;
        }
      } else if (hotkey == HK_SKILLWND_ONOFF + 100) {
        if (options.Get(ReplayRecordOption::Skill) == 0) {
          goto fail;
        }
      } else if (hotkey == HK_FRIENDWND_ONOFF + 100 || hotkey == HK_PARTYWND_ONOFF + 100) {
        if (options.Get(ReplayRecordOption::Party) == 0) {
          goto fail;
        }
      } else if (hotkey == HK_SKILLBAR_ONOFF + 100) {
        if (options.Get(ReplayRecordOption::Shortcut) == 0) {
          goto fail;
        }
      } else if (hotkey == HK_CHATWND_ONOFF + 100 || hotkey == HK_CHATWND_ZOOM + 100) {
        if (options.Get(ReplayRecordOption::Chatting) == 0) {
          goto fail;
        }
      } else if (hotkey == HK_STATUSWND_ONOFF + 100) {
        if (options.Get(ReplayRecordOption::Status) == 0) {
          goto fail;
        }
      } else {
        goto fail;
      }
    }
  }

  if (static_cast<int>(g_session.m_options.Get(SESSION_OPTION_ACTORINIT_PENDING)) > 0) {
    return false;
  }

  if (this->privateAirplaneWnd != nullptr) {
    return false;
  }

  if (static_cast<unsigned int>(hotkey) <= 44) {
    if (!this->shortCutWnd) {
      return true;
    }
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, hotkey % 9, hotkey / 9, 0, 0);
    return true;
  }

  if (this->modalResponse == 0 && (this->LookupWindow(WID_SELECTPACKAGEITEMBOX) || this->LookupWindow(WID_WAITDBSAVEWND))) {
    return false;
  }

  switch (hotkey) {
  case HK_BASICINFOWND_MINI + 100:
    if (this->basicInfoWnd) {
      this->basicInfoWnd->SendMsg(nullptr, UM_COMMAND, ID_MINI, 0, 0, 0);
    }
    break;
  case HK_EQUIPWND_ONOFF + 100:
    if (this->basicInfoWnd) {
      this->basicInfoWnd->SendMsg(nullptr, UM_COMMAND, ID_EQUIP, 0, 0, 0);
    }
    break;
  case HK_SKILLWND_ONOFF + 100:
    if (this->basicInfoWnd) {
      this->basicInfoWnd->SendMsg(nullptr, UM_COMMAND, ID_SKILL, 0, 0, 0);
    }
    break;
  case HK_QUESTWND_ONOFF + 100:
    if (this->basicInfoWnd) {
      this->basicInfoWnd->SendMsg(nullptr, UM_COMMAND, ID_QUEST, 0, 0, 0);
    }
    break;
  case HK_FRIENDWND_ONOFF + 100:
    if (this->basicInfoWnd) {
      const int previous = this->messengerGroupWndInfo.mode;
      this->messengerGroupWndInfo.mode = MESSENGER_TAB_FRIEND;
      if (!g_windowMgr.CloseWindow(WID_MESSENGERWND) || previous != this->messengerGroupWndInfo.mode) {
        g_windowMgr.EnsureWindow(WID_MESSENGERWND);
      }
    }
    break;
  case HK_PARTYWND_ONOFF + 100:
    if (this->basicInfoWnd) {
      const int previous = this->messengerGroupWndInfo.mode;
      this->messengerGroupWndInfo.mode = MESSENGER_TAB_PARTY;
      if (!g_windowMgr.CloseWindow(WID_MESSENGERWND) || previous != this->messengerGroupWndInfo.mode) {
        g_windowMgr.EnsureWindow(WID_MESSENGERWND);
      }
    }
    break;
  case HK_CHATWND_MAKE + 100:
    if (this->basicInfoWnd) {
      this->basicInfoWnd->SendMsg(nullptr, UM_COMMAND, BASICINFO_BUTTON_CHATROOM, 0, 0, 0);
    }
    break;
  case HK_CARTWND_ONOFF + 100:
    if (this->basicInfoWnd) {
      this->basicInfoWnd->SendMsg(nullptr, UM_COMMAND, BASICINFO_BUTTON_MERCHANT, 0, 0, 0);
    }
    break;
  case HK_MAPWND_ONOFF + 100:
    if (this->basicInfoWnd && !g_windowMgr.CloseWindow(WID_ROMAPWND)) {
      g_windowMgr.EnsureWindow(WID_ROMAPWND);
    }
    break;
  case HK_ITEMWND_ONOFF + 100:
    if (this->basicInfoWnd) {
      this->basicInfoWnd->SendMsg(nullptr, UM_COMMAND, ID_ITEMS, 0, 0, 0);
    }
    break;
  case HK_GUILDWND_ONOFF + 100:
    if (this->basicInfoWnd) {
      if (g_guildInfo.m_guildId != 0) {
        if (!g_windowMgr.CloseWindow(WID_GUILDWND)) {
          g_windowMgr.EnsureWindow(WID_GUILDWND);
        }
      } else if (!g_windowMgr.CloseWindow(WID_GUILDHELPERWND)) {
        g_windowMgr.EnsureWindow(WID_GUILDHELPERWND);
      }
    }
    break;
  case HK_CLANWND_ONOFF + 100:
    if (this->basicInfoWnd && !g_windowMgr.CloseWindow(WID_CLANINFOMANAGEWND)) {
      g_windowMgr.EnsureWindow(WID_CLANINFOMANAGEWND);
    }
    break;
  case HK_EMOTIONWND_ONOFF + 100:
    if (this->basicInfoWnd && !g_windowMgr.CloseWindow(WID_CASHEMOTIONLISTWND)) {
      g_windowMgr.EnsureWindow(WID_CASHEMOTIONLISTWND);
    }
    break;
  case HK_SITORSTAND + 100:
    if (g_modeMgr.currentMode) {
      g_modeMgr.currentMode->SendMsg(MM_PROCESS_TALK_TYPE, TT_EX_SIT, 0, 0, 0);
    }
    break;
  case HK_MINIMAP_ONOFF + 100:
    if (g_windowMgr.roMapWnd == nullptr && g_modeMgr.GetGameMode()->canRotateView != 0) {
      if (this->minimapColor == 0xFFFFFFFF) {
        this->minimapColor = 0xAAFFFFFF;
        return true;
      }
      if (!this->CloseWindow(WID_MINIMAPZOOMWND)) {
        this->EnsureWindow(WID_MINIMAPZOOMWND);
        this->minimapColor = 0xFFFFFFFF;
      }
    }
    break;
  case HK_MACROWND_ONOFF + 100:
    if (this->basicInfoWnd && !g_windowMgr.CloseWindow(WID_EMOTIONWND)) {
      g_windowMgr.EnsureWindow(WID_EMOTIONWND);
    }
    break;
  case HK_EXEWND_ONOFF + 100:
    if (this->basicInfoWnd) {
      this->ToggleGameSettingsEtcTab();
    }
    break;
  case HK_ALLWND_OFF + 100:
    this->CycleWindowVisibility(4);
    break;
  case HK_SKILLBAR_ONOFF + 100:
    if (UIWindow* window = this->LookupWindow(WID_SHORTCUTWND)) {
      window->SendMsg(nullptr, UM_COMMAND, ID_PLUS, 0, 0, 0);
    }
    break;
  case HK_CHATWND_ONOFF + 100:
    if (this->basicInfoWnd) {
      this->ShowWindowById(WID_CHATWND, 1 - this->chatWndVisible);
    }
    break;
  case HK_CHATWND_ZOOM + 100:
    if (UIWindow* window = this->chatWnd) {
      if (window->geometry.visible != 0) {
        window->SendMsg(nullptr, UM_TOGGLEPUSH, 0, 0, 0, 0);
        if (this->chatWnd->geometry.state == 0) {
          this->ShowWindowById(WID_CHATWND, 0);
        }
      } else {
        this->ShowWindowById(WID_CHATWND, 1);
        this->chatWnd->ApplyInputLayout();
      }
    }
    break;
  case HK_GAGE_ONOFF + 100:
    if (g_modeMgr.currentMode) {
      g_modeMgr.currentMode->SendMsg(MM_TOGGLE_PLAYERGAGE, 0, 0, 0, 0);
    }
    break;
  case HK_SNAPSHOT + 100:
    g_modeMgr.currentMode->SendMsg(MM_SCREENSHOT, 0, 0, 0, 0);
    break;
  case HK_MEMORIALWND_ONOFF + 100:
    if (UIWindow* window = this->memorialDunWnd) {
      window->Show(window->geometry.visible == 0);
    } else {
      g_windowMgr.EnsureWindow(WID_MEMORIALDUNWND);
    }
    break;
  case HK_PETWND_ONOFF + 100:
    if (this->basicInfoWnd && !g_windowMgr.CloseWindow(WID_PETINFOWND)) {
      g_windowMgr.EnsureWindow(WID_PETINFOWND);
    }
    break;
  case HK_HOMUNWND_ONOFF + 100:
    if (this->basicInfoWnd && g_session.homunAlive != 0 && !g_windowMgr.CloseWindow(WID_HOMUNINFOWND)) {
      g_windowMgr.EnsureWindow(WID_HOMUNINFOWND);
    }
    break;
  case HK_MERWND_ONOFF + 100:
    if (this->basicInfoWnd && g_session.mercenaryAlive != 0 && !g_windowMgr.CloseWindow(WID_MERINFOWND)) {
      g_windowMgr.EnsureWindow(WID_MERINFOWND);
    }
    break;
  case HK_HOMUN_FOLLOW + 100:
    if (g_session.homunAlive != 0) {
      g_session.ClearHomunStatus();
      if (CGameMode* mode = g_modeMgr.GetGameMode()) {
        const std::uint32_t aid = g_session.m_homunAid;
        CGameActor* actor = mode->scene->GetGameActorByAID(aid);
        if (actor) {
          if (actor->HasActiveHomunculusAI()) {
            AiMessage command = {};
            command.type = FOLLOW_CMD;
            actor->SetMsg2AI(&command, 0);
          }
        }
      }
    }
    break;
  case HK_MER_FOLLOW + 100:
    if (g_session.mercenaryAlive != 0) {
      g_session.ResetMercenaryStats();
      if (CGameMode* mode = g_modeMgr.GetGameMode()) {
        CGameActor* actor = mode->scene->GetGameActorByAID(g_session.m_mercenaryAid);
        if (actor && actor->HasActiveMercenaryAI()) {
          AiMessage command = {};
          command.type = FOLLOW_CMD;
          actor->SetMsg2AI(&command, 1);
        }
      }
    }
    break;
  case HK_FRIEND_OPTIONWND + 100:
    if (this->basicInfoWnd && !g_windowMgr.CloseWindow(WID_FRIENDOPTIONWND)) {
      g_windowMgr.EnsureWindow(WID_FRIENDOPTIONWND);
    }
    break;
  case HK_PARTY_OPTIONWND + 100:
    if (this->basicInfoWnd && !g_windowMgr.CloseWindow(WID_PARTYSETTINGWND_PARTYCOUNT) && g_session.PartyCount()) {
      g_windowMgr.EnsureWindow(WID_PARTYSETTINGWND_PARTYCOUNT);
    }
    break;
  case HK_GROUND_CURSOR_ONOFF + 100:
    g_session.m_showEffects = 1 - g_session.m_showEffects;
    break;
  case HK_CHATMODE_ONOFF + 100:
    if (this->basicInfoWnd && this->chatModeChanged && this->chatWnd && (this->IsFocusOnChatEdit() || this->focusWindow == nullptr)) {
      this->chatWnd->ToggleInput();
      if (this->focusWindow) {
        this->focusWindow->SendMsg(nullptr, UM_DEFPUSH, 0, 0, 0, 0);
      }
    }
    break;
  case HK_BASICINFOWND_BTN_ONOFF + 100:
    if (UIWindow* window = this->LookupWindow(WID_MENUICONWND)) {
      window->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
    }
    break;
  case HK_CASHSHOPWND + 100:
    if (this->basicInfoWnd) {
      if (g_windowMgr.LookupWindow(WID_CASHSHOP_WND) == nullptr) {
        g_modeMgr.GetGameMode()->SendMsg(MM_REQUEST_CASH_SHOP, 0, 0, 0, 0);
      } else {
        g_windowMgr.CloseWindow(WID_CASHSHOP_WND);
      }
    }
    break;
  case HK_REPLAY_ONOFF + 100:
    if (UIWindow* window = g_windowMgr.LookupWindow(WID_MENUICONWND)) {
      window->SendMsg(nullptr, UM_COMMAND, MENUICON_REC, 0, 0, 0);
    }
    break;
  case HK_REPLAY_STARTSTOP + 100:
    if (g_replayAnimationScaling != 0 && this->replayControlWnd) {
      const int state = Replay::Instance().state;
      if (state == REPLAY_STATE_PLAYBACK_PAUSED) {
        this->replayControlWnd->SendMsg(nullptr, UM_COMMAND, ID_PAUSE_REPLAY, 0, 0, 0);
      } else {
        this->replayControlWnd->SendMsg(nullptr, UM_COMMAND, ID_RESUME_REPLAY, 0, 0, 0);
      }
      this->replayControlWnd->SendMsg(nullptr, UM_REFRESHBUTTON, 0, 0, 0, 0);
    }
    break;
  case HK_REPLAY_SPEEDP + 100:
    if (g_replayAnimationScaling != 0 && this->replayControlWnd) {
      this->replayControlWnd->SendMsg(nullptr, UM_COMMAND, ID_INCREASE_REPLAY_SPEED, 0, 0, 0);
    }
    break;
  case HK_REPLAY_SPEEDN + 100:
    if (g_replayAnimationScaling != 0 && this->replayControlWnd) {
      this->replayControlWnd->SendMsg(nullptr, UM_COMMAND, ID_DECREASE_REPLAY_SPEED, 0, 0, 0);
    }
    break;
  case HK_NAVIGATION_ONOFF + 100:
    if (g_windowMgr.navigationWnd) {
      g_windowMgr.navigationWnd->SendMsg(nullptr, UM_COMMAND, ID_CLOSE, 0, 0, 0);
    } else if (g_windowMgr.roMapWnd) {
      g_windowMgr.roMapWnd->SendMsg(nullptr, UM_COMMAND, ID_BASE, 0, 0, 0);
    } else {
      g_windowMgr.EnsureWindow(WID_NAVIGATIONV4WND);
    }
    break;

  case HK_BANK + 100:
    if (g_windowMgr.bankNewWnd) {
      g_windowMgr.CloseWindow(WID_BANK_NEWWND);
    } else {
      BankingCheckPacket packet;
      packet.id = ID_CZ_REQ_BANKING_CHECK;
      packet.aid = g_session.m_aid;
      CRagConnection& connection = GetRagConnection();
      const int size = GetRagConnection().GetPacketSize(packet.id);
      connection.Send(size, &packet);
    }
    break;
  case HK_STATUSWND_ONOFF + 100:
    if (this->basicInfoWnd) {
      this->basicInfoWnd->SendMsg(nullptr, UM_COMMAND, ID_STATUS, 0, 0, 0);
    }
    break;
  case HK_SHORTCUTWND_ROTATE + 100: {
    if (UIWindow* window = this->shortCutWnd) {
      const int option = g_session.GetOption(SESSION_OPTION_SHORTCUT_BANK);
      window->SendMsg(nullptr, UM_ROTATE_SHORTCUT_ROWS, 1, option, 0, 0);
    }
    ShortcutRotatePacket packet;
    packet.id = ID_CZ_SHORTCUTKEYBAR_ROTATE_V2;
    packet.option = static_cast<std::uint16_t>(g_session.GetOption(SESSION_OPTION_SHORTCUT_BANK));
    if (0 == packet.option) {
      packet.row = static_cast<unsigned char>(g_session.mainShortcutRow);
    } else if (1 == packet.option) {
      packet.row = static_cast<unsigned char>(g_session.alternateShortcutRow);
    }
    CRagConnection& connection = GetRagConnection();
    const int size = GetRagConnection().GetPacketSize(packet.id);
    connection.Send(size, &packet);
    break;
  }
  case HK_ACHIEVEMENT + 100:
    if (!g_windowMgr.CloseWindow(WID_ACHIEVEMENTWND)) {
      g_windowMgr.EnsureWindow(WID_ACHIEVEMENTWND);
    }
    break;
  case HK_SINGLEMAP_ONOFF + 100:
    if (g_modeMgr.GetGameMode()->canRotateView != 0) {
      if (!g_session.IsMinimapAllowed()) {
        g_windowMgr.Confirm(LookupMessage(MSI_MINIMAP_MSG_16), MESSAGE_BOX_OK, true, false, 0, "메시지", 280, 120, 0);
      } else if (!g_windowMgr.CloseWindow(WID_MINIMAPWND)) {
        g_windowMgr.EnsureWindow(WID_MINIMAPWND);
      }
    }
    break;
  case HK_MAIL_ONOFF + 100:
    if (UIWindow* window = g_windowMgr.LookupWindow(WID_MENUICONWND)) {
      window->SendMsg(nullptr, UM_COMMAND, ID_TOGGLE_MAIL, 0, 0, 0);
    }
    break;
  case HK_SWAP_EQUIPMENT + 100:
    g_modeMgr.GetGameMode()->SendMsg(MM_SWAP_EQUIPMENT, 0, 0, 0, 0);
    break;
  case HK_TIPBOXWND_ONOFF + 100:
    if (!g_windowMgr.CloseWindow(WID_TIPBOXWND)) {
      g_windowMgr.EnsureWindow(WID_TIPBOXWND);
    }
    break;
  case HK_CHANGE_SKILLBAR + 100:
    if (UIWindow* window = g_windowMgr.LookupWindow(WID_SHORTCUTWND)) {
      window->SendMsg(nullptr, UM_COMMAND, ID_CHANGE_SKILLBAR, 0, 0, 0);
    }
    break;
  case HK_COSEQUIPWND_ONOFF + 100:
    if (this->basicInfoWnd) {
      this->basicInfoWnd->SendMsg(nullptr, UM_COMMAND, ID_OPEN_COSTUME_EQUIP, 0, 0, 0);
    }
    break;
  case HK_PARTYBOARDWND_ONOFF + 100:
    if (!g_windowMgr.CloseWindow(WID_ADVENPARTYBOARDWND)) {
      g_windowMgr.EnsureWindow(WID_ADVENPARTYBOARDWND);
    }
    break;
  case HK_HIDE_PLAYER_ONOFF + 100:
    Singleton<CGameSettingsMgr>::GetInstance()->ToggleOption(TT_HIDE_PLAYER_ON_OFF);
    break;
  case HK_REPUTEWND_ONOFF + 100:
    if (!g_windowMgr.CloseWindow(WID_REPUTEWND)) {
      g_windowMgr.EnsureWindow(WID_REPUTEWND);
    }
    break;
  case HK_EQUIPMENT_PROPERTIES_ONOFF + 100:
    if (!g_windowMgr.CloseWindow(WID_EQUIPMENTPROPERTIESWND)) {
      g_windowMgr.EnsureWindow(WID_EQUIPMENTPROPERTIESWND);
    }
    break;
  case HK_HIDE_SUMMON_ONOFF + 100:
    Singleton<CGameSettingsMgr>::GetInstance()->ToggleOption(TT_HIDE_SUMMON_ON_OFF);
    break;
  case HK_MACRO_1 + 200:
  case HK_MACRO_2 + 200:
  case HK_MACRO_3 + 200:
  case HK_MACRO_4 + 200:
  case HK_MACRO_5 + 200:
  case HK_MACRO_6 + 200:
  case HK_MACRO_7 + 200:
  case HK_MACRO_8 + 200:
  case HK_MACRO_9 + 200:
  case HK_MACRO_10 + 200:
    if (!g_modeMgr.currentMode) {
      break;
    }
    this->SendEmotionHotkey(hotkey - 200);
    return true;
  case HK_FLAG_1 + 200:
  case HK_FLAG_2 + 200:
  case HK_FLAG_3 + 200:
  case HK_FLAG_4 + 200:
  case HK_FLAG_5 + 200:
  case HK_FLAG_6 + 200:
  case HK_FLAG_7 + 200:
  case HK_FLAG_8 + 200:
  case HK_FLAG_9 + 200:
  case HK_FLAG_10 + 200:
    this->SendFlagEmotion(hotkey);
    return true;
  default:
    goto fail;
  }

  return true;

fail:
  return false;
}

// STATIC: 0x014576A0
// OFFSET: 0x00A96A60
// FUNCTION: fn_17192
bool UIWindowMgr::IsExcludedFromWindowHistory(int id) {
  switch (id) {
  case WID_BASICINFOWND:
  case WID_CHATWND:
  case WID_SELECTSERVERWND:
  case WID_LOGINWND:
  case WID_MAKECHARWND:
  case WID_WAITWND:
  case WID_LOADINGWND:
  case WID_TOOLTIPWND:
  case WID_MINIMAPZOOMWND:
  case WID_ITEMDROPCNTWND:
  case WID_SAYDIALOGWND:
  case WID_CHOOSEWND:
  case WID_MENUWND:
  case WID_NOTICECONFIRMWND:
  case WID_NOTIFYLEVELUPWND:
  case WID_ITEMSHOPWND:
  case WID_ITEMPURCHASEWND:
  case WID_ITEMSELLWND:
  case WID_COMBOBOXWND:
  case WID_CHATROOMWND:
  case WID_PASSWORDWND:
  case WID_EXCHANGEWND:
  case WID_EXCHANGEACCEPTWND:
  case WID_ITEMSTOREWND:
  case WID_MESSENGERGROUPWND:
  case WID_JOINPARTYACCEPTWND:
  case WID_SHORTCUTWND:
  case WID_CHOOSEWARPWND:
  case WID_MERCHANTMIRRORITEMWND:
  case WID_MERCHANTITEMMYSHOPWND:
  case WID_NOTIFYJOBLEVELUPWND:
  case WID_ITEMPARAMCHANGEDISPLAYWND:
  case WID_NPCEDITDIALOGWND:
  case WID_NOTIFYITEMOBTAINWND:
  case WID_GUILDINFOMANAGEWND:
  case WID_GUILDMEMBERMANAGEWND:
  case WID_GUILDPOSITIONMANAGEWND:
  case WID_GUILDSKILLWND:
  case WID_GUILDBANISHEDMEMBERWND:
  case WID_GUILDNOTICEWND:
  case WID_GUILDTOTALINFOWND:
  case WID_WHISPERWND:
  case WID_JOINGUILDACCEPTWND:
  case WID_ITEMIDENTIFYWND:
  case WID_ITEMCOMPOSITIONWND:
  case WID_ILLUSTWND:
  case WID_MAKETARGETLISTWND:
  case WID_MAKETARGETPROCESSWND:
  case WID_MAKETARGETRESULTWND:
  case WID_PETEGGLISTWND:
  case WID_PETTAMINGDECEIVEWND:
  case WID_MAKINGARROWLISTWND:
  case WID_SELECTCARTWND:
  case WID_SPELLLISTWND:
  case WID_NPCTEXTEDITDIALOGWND:
  case WID_GRAFFISTRBOXWND:
  case WID_COUPLEACCEPTWND:
  case WID_BABYACCEPTWND:
  case WID_ITEMREPAIRWND:
  case WID_JOINFRIENDACCEPTWND:
  case WID_WEAPONREFINEWND:
  case WID_STOREPASSWORDINPUTWND:
  case WID_AUTOMESSAGEWND:
  case WID_UNKNOWN_123:
  case WID_UNKNOWN_124:
  case WID_SELCHARFORUSERVERWND:
  case WID_CHANGENAMEWND:
  case WID_SUBCHATHISWND:
  case WID_SUBCHATHISWND2:
  case WID_SUBCHATMINIWND:
  case WID_ROSHOPWND:
  case WID_MEMORIALDUNWND:
  case WID_YOURITEMWND:
  case WID_UNKNOWN_144:
  case WID_UNKNOWN_154:
  case WID_HOTKEYWND:
  case WID_RELOADLUASCRIPTWND:
  case WID_QUIKSLOTWND:
  case WID_ITEMSHOPWND2:
  case WID_ITEMSELLWND2:
  case WID_SEEKPARTYWND:
  case WID_MERCHANTMIRRORITEMWND_MODE_1:
  case WID_MERCHANTITEMMYSHOPWND_MODE_1:
  case WID_MERCHANTITEMSHOPWND_MODE_1:
  case WID_MERCHANTMIRRORITEMWND_MODE_2:
  case WID_LOGINOTPWND:
  case WID_SHOWINFO_TESTLAYER:
  case WID_SELECTREPLAYDATAWND:
  case WID_REPLAYCONTROLWND:
  case WID_MERCHANTSHOPTITLE:
  case WID_NCASH_CALLWND:
  case WID_COLLECTIONSYSTEMWND:
  case WID_REPLAYRECCONTROLWND:
  case WID_SECONDPASSWORDINPUTWND:
  case WID_SECONDPASSWORDEDITWND:
  case WID_QUESTDISPLAY:
  case WID_MULTIILLUSTWND_SLOT_0:
  case WID_MULTIILLUSTWND_SLOT_1:
  case WID_MULTIILLUSTWND_SLOT_2:
  case WID_MULTIILLUSTWND_SLOT_3:
  case WID_MULTIILLUSTWND_SLOT_4:
  case WID_MULTIILLUSTWND_SLOT_5:
  case WID_MULTIILLUSTWND_SLOT_6:
  case WID_MULTIILLUSTWND_SLOT_7:
  case WID_MULTIILLUSTWND_SLOT_8:
  case WID_MULTIILLUSTWND_SLOT_9:
  case WID_SAYDIALOGWND_OVERLAY:
  case WID_MERGEITEMWND:
  case WID_GUILD_STORAGE_LOG:
  case WID_MERCHANTITEMLOGWND_MODE_0:
  case WID_MERCHANTITEMLOGWND_MODE_1:
  case WID_OPENMAILBOXWND:
  case WID_MILEAGEWND:
  case WID_OPENROULLETTEWND:
  case WID_ROULLETTEWND:
  case WID_ACHTRACINGWND:
  case WID_NEWSELECTCHARWND:
  case WID_NEWMAKECHARWND:
  case WID_CAPTCHAREGISTERWND:
  case WID_MACRODETECTORWND:
  case WID_MACROREPORTERWND:
  case WID_VIEWCAMERAINFOWND:
  case WID_REFININGWND:
  case WID_MINIPARTYWND:
  case WID_MENUICONWND:
  case WID_RPIMAGEWND2:
  case WID_DISCONNECTEDSERVERMSGWND:
  case WID_GRADEENCHANTWND:
  case WID_BALLOONOPENBTN:
  case WID_MACROBLACKLISTCHECKWND:
  case WID_REPLAYMESSAGEBOXWND:
  case WID_EXCHANGEUI:
  case WID_DEBUFFREMOVEWND:
    return true;
  case WID_UNKNOWN_145: {
    UIWindow* window = g_windowMgr.LookupWindow(WID_UNKNOWN_145);
    if (window && window->geometry.visible) {
      return false;
    }
    return true;
  }
  default:
    return false;
  }
}

// OFFSET: 0x00A8F720
// FUNCTION: fn_17144
void UIWindowMgr::RemoveFromWindowHistory(int id) {
  if (this->IsExcludedFromWindowHistory(id)) {
    return;
  }

  for (auto entry = this->windowHistory.begin(); entry != this->windowHistory.end(); ++entry) {
    if (id == *entry) {
      this->windowHistory.erase(entry);
      return;
    }
  }
}

// OFFSET: 0x00A95540
// FUNCTION: fn_17180
void UIWindowMgr::AddToWindowHistory(int id) {
  if (this->IsExcludedFromWindowHistory(id)) {
    return;
  }

  this->RemoveFromWindowHistory(id);
  if (id == WID_NAVIGATIONV4WND) {
    this->windowHistory.push_back(id);
  } else {
    this->windowHistory.push_front(id);
  }
}

// INLINED
static int WindowRight(const UIWindow* window) {
  return window->geometry.x + window->geometry.width;
}

// OFFSET: 0x00A978D0
// FUNCTION: fn_17207
UIWindow* UIWindowMgr::EnsureWindow(int id) {
  struct WindowLayerGreater {
    // INLINED
    bool operator()(const UIWindow* left, const UIWindow* right) const {
      return left->renderLayer > right->renderLayer;
    }
  };
  UIWindow* transient = this->draggedPartyMemberWnd;
  if (transient && static_cast<UIDragMiniPartyWnd*>(transient)->member.valid && transient->geometry.state == 0) {
    bool behavior = false;
    g_session.m_hotkeyScript->Call("IsBeHaviorOfWindow", "d>b", this->GetHotkeyBehavior(), &behavior);
    if (behavior && this->draggedPartyMemberWnd && static_cast<UIDragMiniPartyWnd*>(this->draggedPartyMemberWnd)->member.valid) {
      this->draggedPartyMemberWnd->geometry.state = 1;
      this->RetireWindow(this->draggedPartyMemberWnd);
      this->draggedPartyMemberWnd = nullptr;
    }
  }

  if (this->macroBlackListCheckWnd) {
    switch (id) {
    case WID_ITEMWND:
    case WID_EQUIPWND:
    case WID_MENUWND:
    case WID_MERCHANTITEMWND:
    case WID_ESCOPTIONWND:
    case WID_NAVIGATIONV4WND:
    case WID_BANKWND:
    case WID_RODEXINBOXWND:
    case WID_BANK_NEWWND:
      return nullptr;
    }
  }

  this->AddToWindowHistory(id);

  UIWindow* window = nullptr;
  switch (id) {
  case WID_BASICINFOWND:
    window = this->basicInfoWnd;
    if (window == nullptr) {
      window = new UIBasicInfoWnd();
      this->basicInfoWnd = static_cast<UIBasicInfoWnd*>(window);
      int height = 55;
      if (g_session.IsFourthJob(g_session.GetDisplayJob()) == true) {
        height = 71;
      }
      window->CreateWithSize(220, height);
      window->Move(0, 0);
      this->AddRendered(window);
      this->basicInfoWnd->SendMsg(this->basicInfoWnd, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->basicInfoWndInfo), 0, 0, 0);
      g_snapMgr.SetRoot(window);
      if (UIWindow* navigation = g_windowMgr.EnsureWindow(WID_MENUICONWND)) {
        int x = 0;
        int y = 0;
        window->ToScreen(x, y);
        navigation->Move(x, window->geometry.height + y);
      }
    }
    if (g_replayAnimationScaling) {
      window->Show(Replay::Instance().header.options.values[static_cast<std::size_t>(ReplayRecordOption::BasicInfo)]);
    } else {
      window->Show(WINDOW_VISIBLE);
    }
    if (this->savedWindowIds.size() != 0) {
      for (auto entry = this->savedWindowIds.begin(); entry != this->savedWindowIds.end(); ++entry) {
        int savedId = *entry;
        if (savedId == WID_MINIPARTYWND) {
          this->RebuildMiniPartyWindows();
        } else {
          this->EnsureWindow(savedId);
        }
      }
    } else {
      if (this->itemWndInfo.visible) {
        this->EnsureWindow(WID_ITEMWND);
      }
      if (this->equipWndInfo.visible) {
        this->EnsureWindow(WID_EQUIPWND);
      }
      if (this->statusWndInfo.visible) {
        this->EnsureWindow(WID_STATUSWND);
      }
      if (this->optionWndInfo.visible) {
        this->EnsureWindow(WID_OPTIONWND);
      }
      if (this->skillListWndVisible) {
        this->EnsureWindow(WID_SKILLLISTWND);
      }
      if (this->questWndVisible) {
        this->EnsureWindow(WID_RENEWQUESTWND);
      }
      if (this->messengerGroupWndInfo.visible) {
        this->EnsureWindow(WID_MESSENGERWND);
      }
      if (g_session.lowMemory == 1 && g_session.performanceWarningEnabled == 1 &&
          g_effectDetailLevel == SPRITE_QUALITY_HIGH && g_textureDetailLevel == TEXTURE_QUALITY_HIGH) {
        this->EnsureWindow(WID_GAMESETTINGSUI);
      }
      if (g_session.HasTrackedAchievements() == true) {
        this->EnsureWindow(WID_ACHTRACINGWND);
      }
      if (this->macroReporterWndInfo.visible == true) {
        this->EnsureWindow(WID_MACROREPORTERWND);
      }
      this->RebuildMiniPartyWindows();
    }
    if (g_modeMgr.GetGameMode()->canRotateView) {
      this->EnsureWindow(WID_MINIMAPZOOMWND);
    }
    this->ShowWindowById(WID_CHATWND, this->chatWndVisible);
    this->ShowWindowById(WID_SHORTCUTWND, this->m_normalItemSlotWindow.show);
    this->ShowWindowById(WID_ITEMDROPCNTWND, 0);
    break;
  case WID_CHATWND:
    if (this->chatWnd == nullptr) {
      window = new UINewChatWnd();
      this->chatWnd = static_cast<UINewChatWnd*>(window);
      window->CreateWithSize(600, this->chatWndHeight);
      this->AddRendered(window);
    } else {
      window = this->chatWnd;
    }
    this->chatWnd->SendMsg(nullptr, UM_SETINFO, 0, 0, 0, 0);
    break;
  case WID_SELECTSERVERWND:
    window = new UISelectServerWnd();
    window->CreateWithSize(280, 200);
    window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300) - 80);
    this->AddRendered(window);
    break;
  case WID_RPIMAGEWND2:
    if (this->LookupWindow(WID_RPIMAGEWND2) == nullptr) {
      window = new UIRPImageWnd2();
      this->rpImageWnd2 = static_cast<UIRPImageWnd2*>(window);
      window->CreateWithSize(301, 132);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
      this->AddRendered(window);
    } else {
      window = this->LookupWindow(WID_RPIMAGEWND2);
    }
    break;
  case WID_LOGINWND:
    window = new UILoginWnd();
      this->loginWnd = static_cast<UILoginWnd*>(window);
    window->CreateWithSize(301, 132);
    window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
    this->AddRendered(window);
    break;
  case WID_LOGINOTPWND:
    window = new UILoginOTPWnd();
      this->loginOTPWnd = static_cast<UILoginOTPWnd*>(window);
    window->CreateWithSize(280, 142);
    window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
    this->AddRendered(window);
    break;
  case WID_NOTICEWND:
    window = new UINoticeWnd();
    window->CreateWithSize(600, 400);
    window->Move(CenterOnViewportX(33), CenterOnViewportY(40));
    this->AddRendered(window);
    break;
  case WID_MAKECHARWND:
    window = new UIMakeCharWnd();
    window->CreateWithSize(150, 286);
    window->Move((g_renderer->viewport.width - 150) / 2, (g_renderer->viewport.height - 286) / 2);
    this->AddRendered(window);
    break;
  case WID_NEWSELECTCHARWND: {
    window = new UINewSelectCharWnd();
      this->newSelectCharWnd = static_cast<UINewSelectCharWnd*>(window);
    UIWindow* background = new UIRPImageWnd("유저인터페이스\\select_character_ver3\\bg_back1.tga", 5);
    CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\select_character_ver3\\bg_back1.tga")));
    if (background && bitmap) {
      background->CreateWithSize(bitmap->image.width, bitmap->image.height);
      background->Move((g_renderer->viewport.width - background->geometry.width) / 2, (g_renderer->viewport.height - background->Height()) / 2);
      this->AddRendered(background);
      window->CreateWithSize(background->geometry.width, background->geometry.height);
      window->Move((g_renderer->viewport.width - background->geometry.width) / 2, (g_renderer->viewport.height - background->Height()) / 2);
      this->AddRendered(window);
    }
    g_activeSkillEffects.erase(g_activeSkillEffects.begin(), g_activeSkillEffects.end());
    g_session.m_skillCooldowns.erase(g_session.m_skillCooldowns.begin(), g_session.m_skillCooldowns.end());
    if (g_session.m_passwordWndMode == PASSWORDWND_MODE_PASSED) {
      this->newSelectCharWnd->EnableButtonById(SELECTCHAR_BUTTON_CHECK_SECOND_PASSWORD);
    } else {
      this->newSelectCharWnd->DisableButtonById(SELECTCHAR_BUTTON_CHECK_SECOND_PASSWORD);
      this->newSelectCharWnd->DisableButtonById(SELECTCHAR_BUTTON_CHANGE_SECOND_PASSWORD);
      this->newSelectCharWnd->DisableButtonById(SELECTCHAR_BUTTON_EDIT_SECOND_PASSWORD);
    }
    break;
  }
  case WID_NEWMAKECHARWND: {
    window = new UINewMakeCharWnd();
    UIWindow* background = new UIRPImageWnd("유저인터페이스\\make_character_ver2\\bg_back2.tga", 1);
    background->CreateWithSize(1028, 768);
    background->Move((g_renderer->viewport.width - 1028) / 2 - 2, (g_renderer->viewport.height - 768) / 2);
    this->AddRendered(background);
    window->CreateWithSize(794, 422);
    window->Move((g_renderer->viewport.width - 794) / 2, (g_renderer->viewport.height - 422) / 2 - 70);
    this->AddRendered(window);
    break;
  }
  case WID_ITEMWND:
    window = this->itemWnd;
    if (window == nullptr) {
      this->RecordOpenWindow(WID_ITEMWND);
      window = new UIItemWnd();
      this->itemWnd = static_cast<UIItemWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(0, 120);
      this->AddRendered(window);
      this->itemWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemWndInfo.x), 0, 0, 0);
      g_snapMgr.Add(window);
    }
    window->Show(WINDOW_VISIBLE);
    this->itemWndInfo.visible = 1;
    if (UIWindow* basicInfo = g_windowMgr.LookupWindow(WID_MENUICONWND)) {
      basicInfo->SendMsg(nullptr, UM_COMMAND, ID_NOTICE, ID_ITEMS, 0, 0);
    }
    break;
  case WID_QUESTDISPLAY:
    if (this->questDisplayWnd == nullptr) {
      UIQuestDisplay* display = new UIQuestDisplay();
      this->questDisplayWnd = display;
      display->Create(250, 400);
      this->questDisplayWnd->Move(this->screenWidth - 320, 150);
      this->questDisplayWnd->renderLayer = 5;
      this->AddRendered(this->questDisplayWnd);
      this->rendered.sort(WindowLayerGreater());
      this->questDisplayWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->questDisplayInfo.visible), 0, 0, 0);
    }
    break;
  case WID_WAITWND:
    window = new UIWaitWnd();
    window->CreateWithSize(280, 120);
    window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
    this->AddRendered(window);
    break;
  case WID_LOADINGWND:
    window = this->loadingWnd;
    if (window == nullptr) {
      window = new UILoadingWnd();
      this->loadingWnd = static_cast<UILoadingWnd*>(window);
      window->CreateWithSize(240, 15);
      window->Move(g_renderer->viewport.width / 2 - 100, g_renderer->viewport.height / 2 + 160);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_TOOLTIPWND:
    window = new UIToolTipWnd();
    window->CreateWithSize(200, 120);
    window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
    this->AddRendered(window);
    break;
  case WID_SHORTCUTWND:
    window = this->shortCutWnd;
    if (window == nullptr) {
      window = new UIShortCutWnd();
      this->shortCutWnd = static_cast<UIShortCutWnd*>(window);
      window->CreateWithSize(290, 34);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
      this->shortCutWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->m_normalItemSlotWindow), 0, 0, 0);
      g_snapMgr.Add(window);
    }
    break;
  case WID_EQUIPWND:
    window = this->equipWnd;
    if (window == nullptr) {
      UIEquipWnd* equipment = new UIEquipWnd();
      window = equipment;
      this->equipWnd = equipment;
      equipment->m_viewOther = 0;
      window->CreateWithSize(280, 167);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
      this->AddRendered(window);
      this->equipWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->equipWndInfo.x), 0, 0, 0);
      g_snapMgr.Add(window);
    }
    window->Show(WINDOW_VISIBLE);
    this->equipWndInfo.visible = 1;
    break;
  case WID_NCASHWND:
    window = this->nCashWnd;
    if (window == nullptr) {
      window = new UInCashWnd();
      this->nCashWnd = static_cast<UInCashWnd*>(window);
      window->CreateWithSize(640, 540);
      window->Move(CenterOnViewportX(0), ScaleByScreenHeight(30));
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->nCashWndInfo.x), 0, 0, 0);
      g_snapMgr.Add(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_STATUSWND:
    window = this->statusWnd;
    if (window == nullptr) {
      window = new UIStatusWnd();
      this->statusWnd = static_cast<UIStatusWnd*>(window);
      window->CreateWithSize(280, 141);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
      this->AddRendered(window);
      this->statusWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->statusWndInfo.x), 0, 0, 0);
      g_snapMgr.Add(window);
    }
    window->Show(WINDOW_VISIBLE);
    this->statusWndInfo.visible = 1;
    this->CloseWindow(WID_NOTIFYLEVELUPWND);
    if (UIWindow* basicInfo = g_windowMgr.LookupWindow(WID_MENUICONWND)) {
      basicInfo->SendMsg(nullptr, UM_COMMAND, ID_NOTICE, ID_STATUS, 0, 0);
    }
    break;
  case WID_SKILLLISTWND:
    window = this->skillListWnd;
    if (window == nullptr) {
      window = new UINewSkillListWnd();
      this->skillListWnd = static_cast<UINewSkillListWnd*>(window);
      window->CreateWithSize(560, 400);
      window->Move(CenterOnViewportX(50), ScaleByScreenHeight(50));
      this->AddRendered(window);
      this->skillListWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->skillListWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    this->skillListWndVisible = 1;
    this->CloseWindow(WID_NOTIFYJOBLEVELUPWND);
    if (UIWindow* basicInfo = g_windowMgr.LookupWindow(WID_MENUICONWND)) {
      basicInfo->SendMsg(nullptr, UM_COMMAND, ID_NOTICE, ID_SKILL, 0, 0);
    }
    break;
  case WID_ITEMSTOREWND:
    window = this->itemStoreWnd;
    if (window == nullptr) {
      window = new UIItemStoreWnd();
      this->itemStoreWnd = static_cast<UIItemStoreWnd*>(window);
      window->CreateWithSize(280, 458);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
      this->itemStoreWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemStoreFindListInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ITEMSTORESUBWND_TAB_0:
  case WID_ITEMSTORESUBWND_TAB_1:
  case WID_ITEMSTORESUBWND_TAB_2:
  case WID_ITEMSTORESUBWND_TAB_3:
  case WID_ITEMSTORESUBWND_TAB_4:
  case WID_ITEMSTORESUBWND_TAB_5:
  case WID_ITEMSTORESUBWND_TAB_6: {
    const int tab = id - 146;
    window = this->itemStoreTabWnds[tab];
    if (window == nullptr) {
      UIItemStoreSubWnd* store = new UIItemStoreSubWnd();
      window = store;
      this->itemStoreTabWnds[tab] = window;
      store->SetTabIndex(tab);
      int message = 0;
      if (id == WID_ITEMSTORESUBWND_TAB_0 || id == WID_ITEMSTORESUBWND_TAB_1 || id == WID_ITEMSTORESUBWND_TAB_2 || id == WID_ITEMSTORESUBWND_TAB_3) {
        message = tab + 0x5B9;
      } else if (id == WID_ITEMSTORESUBWND_TAB_4) {
        message = MSI_STORE_TABNAME_7;
      } else if (id == WID_ITEMSTORESUBWND_TAB_5 || id == WID_ITEMSTORESUBWND_TAB_6) {
        message = tab + 0x5B8;
      }
      window->CreateWithSize(140, 145);
      static_cast<UIItemStoreSubWnd*>(this->itemStoreTabWnds[tab])->SetTitle(LookupMessage(message));
      this->AddRendered(window);
      this->itemStoreTabWnds[tab]->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(this->itemStoreFindSlots + tab), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  }
  case WID_ITEMSTORESUBWND_TAB_7:
    window = this->itemStoreLastTabWnd;
    if (window == nullptr) {
      UIItemStoreSubWnd* store = new UIItemStoreSubWnd();
      window = store;
      this->itemStoreLastTabWnd = window;
      store->SetTabIndex(STORAGE_ITEM_TAB_MISC);
      int message = 0;
      if (id == WID_ITEMSTORESUBWND_TAB_7) {
        message = MSI_STORE_TABNAME_6;
      }
      window->CreateWithSize(140, 145);
      static_cast<UIItemStoreSubWnd*>(this->itemStoreLastTabWnd)->SetTitle(LookupMessage(message));
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
      this->itemStoreLastTabWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemStoreFindSlots[7].x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ITEMSTOREFINDWND:
    window = this->itemStoreFindWnd;
    if (window == nullptr) {
      window = new UIItemStoreFindWnd();
      this->itemStoreFindWnd = static_cast<UIItemStoreFindWnd*>(window);
      window->CreateWithSize(140, 145);
      this->itemStoreFindWnd->SetTitle(LookupMessage(MSI_AUCTION_SEARCH));
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
      this->itemStoreFindWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemStoreFindWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_PARTYBOOKINGHELPWND:
    if (this->partyBookingHelpWnd == nullptr) {
      window = new UIPartyBookingHelpWnd();
      this->partyBookingHelpWnd = static_cast<UIPartyBookingHelpWnd*>(window);
      window->CreateWithSize(320, 199);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    break;
  case WID_JOBLISTWND:
    if (this->jobListWnd == nullptr) {
      window = new UIJobListWnd();
      this->jobListWnd = static_cast<UIJobListWnd*>(window);
      window->CreateWithSize(152, 199);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
      this->jobListWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->jobListWndInfo.x), 0, 0, 0);
    }
    break;
  case WID_SEEKPARTYWND:
    window = this->seekPartyWnd;
    if (window == nullptr) {
      window = new UISeekPartyWnd();
      this->seekPartyWnd = static_cast<UISeekPartyWnd*>(window);
      window->CreateWithSize(152, 199);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
      this->seekPartyWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->seekPartyWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    g_session.m_partyBooking.seekWindowOpen = 1;
    break;
  case WID_SEEKPARTYMBWND:
    if (this->seekPartyWnd == nullptr) {
      if (this->seekPartyMessageWnd == nullptr) {
        window = new UISeekPartyMBWnd();
      this->seekPartyMessageWnd = static_cast<UISeekPartyMBWnd*>(window);
        window->CreateWithSize(360, 350);
        window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
        this->AddRendered(window);
        this->seekPartyMessageWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->seekPartyMBWndInfo.x), 0, 0, 0);
      } else {
        g_windowMgr.CloseWindow(WID_SEEKPARTYMBWND);
      }
    }
    break;
  case WID_SEEKPARTYLISTWND:
    if (this->seekPartyListWnd == nullptr) {
      window = new UISeekPartyListWnd();
      this->seekPartyListWnd = static_cast<UISeekPartyListWnd*>(window);
      window->CreateWithSize(550, 350);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
      this->seekPartyListWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->seekPartyListWndInfo.x), 0, 0, 0);
    } else {
      g_windowMgr.CloseWindow(WID_SEEKPARTYLISTWND);
    }
    break;
  case WID_MESSENGERWND:
    if (this->messengerGroupWndInfo.mode) {
      this->EnsureWindow(WID_MESSENGERGROUPWND)->SendMsg(nullptr, UM_COMMAND, ID_RADIOBTN, 2, 0, 0);
    } else {
      this->EnsureWindow(WID_MESSENGERGROUPWND)->SendMsg(nullptr, UM_COMMAND, ID_RADIOBTN, 1, 0, 0);
    }
    break;
  case WID_MESSENGERGROUPWND:
    if (g_replayAnimationScaling && Replay::Instance().header.options.values[static_cast<std::size_t>(ReplayRecordOption::Party)] == 0) {
      break;
    }
    this->CloseWindow(WID_MESSENGERWND);
    window = this->messengerGroupWnd;
    if (window == nullptr) {
      window = new UIMessengerGroupWnd();
      this->messengerGroupWnd = static_cast<UIMessengerGroupWnd*>(window);
      window->CreateWithSize(273, 326);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
      this->messengerGroupWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->messengerGroupWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    this->messengerGroupWndInfo.visible = 1;
    break;
  case WID_MERCHANTSHOPMAKEWND:
    window = this->merchantShopMakeWnd;
    if (window == nullptr) {
      window = this->merchantShopMakeWnd = new UIMerchantShopMakeWnd(0);
      window->CreateWithSize(400, 260);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(200));
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->merchantShopMakeWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    this->EnsureWindow(WID_MERCHANTMIRRORITEMWND);
    break;
  case WID_MERCHANTMIRRORITEMWND:
    window = this->merchantMirrorItemWnd;
    if (window == nullptr) {
      window = this->merchantMirrorItemWnd = new UIMerchantMirrorItemWnd(MERCHANT_MIRROR_VENDING);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(0), ScaleByScreenHeight(120));
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->merchantMirrorItemWndInfo), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MERCHANTITEMWND:
    if (!g_mapPropertyMgr->GetValue(g_session.mapPropertyId, 40)) {
      g_windowMgr.SendNotice(UIM_OPENCHATWND, 0, 0, 0, 0, 0);
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CART_USE_DENY_MAP)), 255, 0, 0, 0);
      break;
    }
    window = this->merchantItemWnd;
    if (window == nullptr) {
      window = new UIMerchantItemWnd();
      this->merchantItemWnd = static_cast<UIMerchantItemWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(120));
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->merchantItemWndInfo), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    this->merchantItemWndVisible = 1;
    break;
  case WID_NOTIFYITEMOBTAINWND:
    window = this->notifyItemObtainWnd;
    if (window == nullptr) {
      window = new UINotifyItemObtainWnd();
      this->notifyItemObtainWnd = static_cast<UINotifyItemObtainWnd*>(window);
      window->CreateWithSize(180, 32);
      window->Move(CenterOnViewportX(220), 75);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_NPCEDITDIALOGWND:
    window = this->npcEditDialogWnd;
    if (window == nullptr) {
      window = new UINpcEditDialogWnd();
      this->npcEditDialogWnd = static_cast<UINpcEditDialogWnd*>(window);
      window->CreateWithSize(176, 46);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_NPCTEXTEDITDIALOGWND:
    window = this->npcTextEditDialogWnd;
    if (window == nullptr) {
      window = new UINpcTextEditDialogWnd();
      this->npcTextEditDialogWnd = static_cast<UINpcTextEditDialogWnd*>(window);
      window->CreateWithSize(346, 46);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_SKILLNAMECHANGEWND:
    window = this->skillNameChangeWnd;
    if (window == nullptr) {
      window = new UISkillNameChangeWnd();
      this->skillNameChangeWnd = static_cast<UISkillNameChangeWnd*>(window);
      window->CreateWithSize(280, 48);
      window->Move(CenterOnViewportX(185), CenterOnViewportY(180));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_GUILDHELPERWND:
    window = this->guildHelperWnd;
    if (window == nullptr) {
      window = new UIGuildHelperWnd();
      this->guildHelperWnd = static_cast<UIGuildHelperWnd*>(window);
      window->CreateWithSize(200, 100);
      window->Move(CenterOnViewportX(220), CenterOnViewportY(120));
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->guildHelperWndInfo), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_GUILDTIPWND:
    window = this->guildTipWnd;
    if (window == nullptr) {
      window = new UIGuildTipWnd();
      this->guildTipWnd = static_cast<UIGuildTipWnd*>(window);
      window->CreateWithSize(330, 230);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_CREATEGUILDWND_MODE_0:
    window = this->createGuildWnd;
    if (window == nullptr) {
      window = this->createGuildWnd = new UICreateGuildWnd(0);
      window->CreateWithSize(150, 100);
      window->Move(CenterOnViewportX(200), CenterOnViewportY(120));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_CREATEGUILDWND_MODE_1:
    window = this->createGuildAlternateWnd;
    if (window == nullptr) {
      window = this->createGuildAlternateWnd = new UICreateGuildWnd(1);
      window->CreateWithSize(150, 100);
      window->Move(CenterOnViewportX(200), CenterOnViewportY(120));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_GUILDWND: {
    GuildWndInfo* guildInfo = &this->guildWndInfo;
    if (!guildInfo->IsValid()) {
      guildInfo->Reset();
    }
    switch (guildInfo->tab) {
    case GUILD_TAB_INFO:
      window = g_windowMgr.EnsureWindow(WID_GUILDINFOMANAGEWND);
      break;
    case GUILD_TAB_MEMBERS:
      window = g_windowMgr.EnsureWindow(WID_GUILDMEMBERMANAGEWND);
      break;
    case GUILD_TAB_POSITIONS:
      window = g_windowMgr.EnsureWindow(WID_GUILDPOSITIONMANAGEWND);
      break;
    case GUILD_TAB_SKILLS:
      window = g_windowMgr.EnsureWindow(WID_GUILDSKILLWND);
      break;
    case GUILD_TAB_BANISHED:
      window = g_windowMgr.EnsureWindow(WID_GUILDBANISHEDMEMBERWND);
      break;
    case GUILD_TAB_NOTICE:
      window = g_windowMgr.EnsureWindow(WID_GUILDNOTICEWND);
      break;
    case GUILD_TAB_TOTAL_INFO:
      window = g_windowMgr.EnsureWindow(WID_GUILDTOTALINFOWND);
      break;
    }
    break;
  }
  case WID_GUILDMEMBERMANAGEWND:
    window = this->guildMemberManageWnd;
    if (window == nullptr) {
      window = new UIGuildMemberManageWnd();
      this->guildMemberManageWnd = static_cast<UIGuildMemberManageWnd*>(window);
      window->CreateWithSize(g_defaultPlacementWidth, g_defaultPlacementHeight);
      window->Move(ScaleToViewportWidth(0), 147);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->guildWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_GUILDPOSITIONMANAGEWND:
    window = this->guildPositionManageWnd;
    if (window == nullptr) {
      window = new UIGuildPositionManageWnd();
      this->guildPositionManageWnd = static_cast<UIGuildPositionManageWnd*>(window);
      window->CreateWithSize(g_defaultPlacementWidth, g_defaultPlacementHeight);
      window->Move(ScaleToViewportWidth(0), 147);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->guildWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_GUILDSKILLWND:
    window = this->guildSkillWnd;
    if (window == nullptr) {
      window = new UIGuildSkillWnd();
      this->guildSkillWnd = static_cast<UIGuildSkillWnd*>(window);
      window->CreateWithSize(g_defaultPlacementWidth, g_defaultPlacementHeight);
      window->Move(ScaleToViewportWidth(0), 147);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->guildWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_GUILDBANISHEDMEMBERWND:
    window = this->guildBanishedMemberWnd;
    if (window == nullptr) {
      window = new UIGuildBanishedMemberWnd();
      this->guildBanishedMemberWnd = static_cast<UIGuildBanishedMemberWnd*>(window);
      window->CreateWithSize(g_defaultPlacementWidth, g_defaultPlacementHeight);
      window->Move(ScaleToViewportWidth(0), 147);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->guildWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_GUILDNOTICEWND:
    window = this->guildNoticeWnd;
    if (window == nullptr) {
      window = new UIGuildNoticeWnd();
      this->guildNoticeWnd = static_cast<UIGuildNoticeWnd*>(window);
      window->CreateWithSize(g_defaultPlacementWidth, g_defaultPlacementHeight);
      window->Move(ScaleToViewportWidth(0), 147);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->guildWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_GUILDTOTALINFOWND:
    window = this->guildTotalInfoWnd;
    if (window == nullptr) {
      window = new UIGuildTotalInfoWnd();
      this->guildTotalInfoWnd = static_cast<UIGuildTotalInfoWnd*>(window);
      window->CreateWithSize(g_defaultPlacementWidth, g_defaultPlacementHeight);
      window->Move(ScaleToViewportWidth(0), 147);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->guildWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_GUILDINFOMANAGEWND:
    window = this->guildInfoManageWnd;
    if (window == nullptr) {
      window = new UIGuildInfoManageWnd();
      this->guildInfoManageWnd = static_cast<UIGuildInfoManageWnd*>(window);
      window->CreateWithSize(g_defaultPlacementWidth, g_defaultPlacementHeight);
      window->Move(ScaleToViewportWidth(0), 147);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->guildWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_GUILDLEAVEREASONDESCWND:
    window = this->guildLeaveReasonDescWnd;
    if (window == nullptr) {
      window = new UIGuildLeaveReasonDescWnd();
      this->guildLeaveReasonDescWnd = static_cast<UIGuildLeaveReasonDescWnd*>(window);
      window->CreateWithSize(280, 80);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(120));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ILLUSTWND:
    window = this->illustWnd;
    if (window == nullptr) {
      window = new UIIllustWnd();
      this->illustWnd = static_cast<UIIllustWnd*>(window);
      window->CreateWithSize(4, 4);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(120));
      this->AddRenderedAtBack(window);
      this->illustWnd->renderLayer = 2;
      this->rendered.sort(WindowLayerGreater());
    } else {
      this->illustWnd->SendMsg(nullptr, UM_SETINFO, -1, 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MULTIILLUSTWND_SLOT_0:
  case WID_MULTIILLUSTWND_SLOT_1:
  case WID_MULTIILLUSTWND_SLOT_2:
  case WID_MULTIILLUSTWND_SLOT_3:
  case WID_MULTIILLUSTWND_SLOT_4:
  case WID_MULTIILLUSTWND_SLOT_5:
  case WID_MULTIILLUSTWND_SLOT_6:
  case WID_MULTIILLUSTWND_SLOT_7:
  case WID_MULTIILLUSTWND_SLOT_8:
  case WID_MULTIILLUSTWND_SLOT_9:
    window = this->multiIllustWnds[id - 216];
    if (window == nullptr) {
      window = new UIMultiIllustWnd();
      this->multiIllustWnds[id - 216] = window;
      window->CreateWithSize(4, 4);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(120));
      this->AddBottomWindow(id - 216, static_cast<UIFrameWnd*>(window));
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_GUILDBANREASONDESCWND:
    window = this->guildBanReasonDescWnd;
    if (window == nullptr) {
      window = new UIGuildBanReasonDescWnd();
      this->guildBanReasonDescWnd = static_cast<UIGuildBanReasonDescWnd*>(window);
      window->CreateWithSize(280, 80);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(120));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_FRIENDOPTIONWND:
    window = this->friendOptionWnd;
    if (window == nullptr) {
      window = new UIFriendOptionWnd();
      this->friendOptionWnd = static_cast<UIFriendOptionWnd*>(window);
      window->CreateWithSize(213, 90);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(120));
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->friendOptionWndInfo), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_PARTYSETTINGWND_PARTYCOUNT:
    window = this->partySettingWnd;
    if (window == nullptr) {
      window = new UIPartySettingWnd();
      this->partySettingWnd = static_cast<UIPartySettingWnd*>(window);
      window->CreateWithSize(130, g_session.PartyCount() ? 245 : 180);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(120));
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->partySettingWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_PARTYSETTINGWND_HEIGHT_220:
    window = this->partySettingWnd;
    if (window == nullptr) {
      window = new UIPartySettingWnd();
      this->partySettingWnd = static_cast<UIPartySettingWnd*>(window);
      window->CreateWithSize(130, 220);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(120));
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->partySettingWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_PARTYINVITATIONTOWND:
    window = this->partyInvitationToWnd;
    if (window == nullptr) {
      window = new UIPartyInvitationToWnd();
      this->partyInvitationToWnd = static_cast<UIPartyInvitationToWnd*>(window);
      window->CreateWithSize(150, 100);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(120));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_COMPOSITIONWND:
    window = this->compositionWnd;
    if (window == nullptr) {
      window = new UICompositionWnd();
      this->compositionWnd = static_cast<UICompositionWnd*>(window);
      window->CreateWithSize(34, 34);
      window->Move(0, 0);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_CANDIDATEWND:
    window = this->candidateWnd;
    if (window == nullptr) {
      window = new UICandidateWnd();
      this->candidateWnd = static_cast<UICandidateWnd*>(window);
      int width = 292;
      int height = 34;
      if (this->compactCompositionLayout != 0) {
        width = 120;
        height = 212;
      }
      window->CreateWithSize(width, height);
      window->Move(g_renderer->viewport.width - width, g_renderer->viewport.height - height);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_TIPOFTHEDAYWND:
    window = this->tipOfTheDayWnd;
    if (window == nullptr) {
      window = new UITipOfTheDayWnd();
      this->tipOfTheDayWnd = static_cast<UITipOfTheDayWnd*>(window);
      window->CreateWithSize(280, 180);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(120));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_JOINGUILDACCEPTWND:
    window = this->joinGuildAcceptWnd;
    if (window == nullptr) {
      window = new UIJoinGuildAcceptWnd();
      this->joinGuildAcceptWnd = static_cast<UIJoinGuildAcceptWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ALLYGUILDACCEPTWND:
    window = this->allyGuildAcceptWnd;
    if (window == nullptr) {
      window = new UIAllyGuildAcceptWnd();
      this->allyGuildAcceptWnd = static_cast<UIAllyGuildAcceptWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_JOINPARTYACCEPTWND:
    window = this->joinPartyAcceptWnd;
    if (window == nullptr) {
      window = new UIJoinPartyAcceptWnd();
      this->joinPartyAcceptWnd = static_cast<UIJoinPartyAcceptWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_COUPLEACCEPTWND:
    window = this->coupleAcceptWnd;
    if (window == nullptr) {
      window = new UICoupleAcceptWnd();
      this->coupleAcceptWnd = static_cast<UICoupleAcceptWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_STARPLACEACCEPTWND:
    window = this->starPlaceAcceptWnd;
    if (window == nullptr) {
      window = new UIStarPlaceAcceptWnd();
      this->starPlaceAcceptWnd = static_cast<UIStarPlaceAcceptWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MIXACCEPTWND:
    window = this->mixAcceptWnd;
    if (window == nullptr) {
      window = new UIMixAcceptWnd();
      this->mixAcceptWnd = static_cast<UIMixAcceptWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_YOURITEMWND:
    window = this->yourItemWnd;
    if (window == nullptr) {
      window = new UIYourItemWnd();
      this->yourItemWnd = static_cast<UIYourItemWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_BABYACCEPTWND:
    window = this->babyAcceptWnd;
    if (window == nullptr) {
      window = new UIBabyAcceptWnd();
      this->babyAcceptWnd = static_cast<UIBabyAcceptWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_BABYACCEPTWND2:
    window = this->babyAcceptWnd2;
    if (window == nullptr) {
      window = new UIBabyAcceptWnd2();
      this->babyAcceptWnd2 = static_cast<UIBabyAcceptWnd2*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_EXCHANGEACCEPTWND:
    window = this->exchangeAcceptWnd;
    if (window == nullptr) {
      window = new UIExchangeAcceptWnd();
      this->exchangeAcceptWnd = static_cast<UIExchangeAcceptWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
      this->exchangeAcceptWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->exchangeAcceptWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_PASSWORDWND:
    window = this->passwordWnd;
    if (window == nullptr) {
      window = new UIPasswordWnd();
      this->passwordWnd = static_cast<UIPasswordWnd*>(window);
      window->CreateWithSize(176, 46);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ITEMDROPCNTWND:
    window = this->itemDropCntWnd;
    if (window == nullptr) {
      window = new UIItemDropCntWnd();
      this->itemDropCntWnd = static_cast<UIItemDropCntWnd*>(window);
      window->CreateWithSize(182, 46);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    break;
  case WID_SAYDIALOGWND:
    window = this->sayDialogWnd;
    if (window == nullptr) {
      window = new UISayDialogWnd();
      this->sayDialogWnd = static_cast<UISayDialogWnd*>(window);
      window->CreateWithSize(280, 180);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(100));
      this->AddRendered(window);
      this->sayDialogWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->sayDialogWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    this->sayDialogWnd->renderLayer = 1;
    this->rendered.sort(WindowLayerGreater());
    break;
  case WID_SAYDIALOGWND_OVERLAY:
    window = this->sayDialogOverlayWnd;
    if (window == nullptr) {
      window = new UISayDialogWnd();
      this->sayDialogOverlayWnd = static_cast<UISayDialogWnd*>(window);
      window->CreateWithSize(g_renderer->viewport.width, 100);
      window->Move(0, g_renderer->viewport.height - 100);
      this->AddBottomWindow(WID_COMBINEDCARDITEMCOLLECTION_COMPARISONWND, static_cast<UIFrameWnd*>(window));
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_CHATROOMWND:
    window = this->chatRoomWnd;
    if (window == nullptr) {
      window = new UIChatRoomWnd();
      this->chatRoomWnd = static_cast<UIChatRoomWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(300));
      this->AddRendered(window);
      this->chatRoomWnd->SendMsg(nullptr, UM_SETINFO2, reinterpret_cast<std::intptr_t>(&this->chatRoomWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_CHOOSEWARPWND:
    window = this->chooseWarpWnd;
    if (window == nullptr) {
      window = new UIChooseWarpWnd();
      this->chooseWarpWnd = static_cast<UIChooseWarpWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(300));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_CHOOSEWND:
    window = this->choose3Wnd;
    if (window == nullptr) {
      window = new UIChoose3Wnd();
      this->choose3Wnd = static_cast<UIChoose3Wnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(300));
      this->AddRendered(window);
      this->choose3Wnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->chooseWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ITEMCOMPOSITIONWND:
    window = this->itemCompositionWnd;
    if (window == nullptr) {
      window = new UIItemCompositionWnd();
      this->itemCompositionWnd = static_cast<UIItemCompositionWnd*>(window);
      window->CreateWithSize(200, 200);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
      this->itemCompositionWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemCompositionWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ITEMIDENTIFYWND:
    window = this->itemIdentifyWnd;
    if (window == nullptr) {
      window = new UIItemIdentifyWnd();
      this->itemIdentifyWnd = static_cast<UIItemIdentifyWnd*>(window);
      window->CreateWithSize(200, 200);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
      this->itemIdentifyWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemIdentifyWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_COMBOBOXWND:
    window = this->comboBoxWnd;
    if (window == nullptr) {
      window = new UIComboBoxWnd();
      this->comboBoxWnd = static_cast<UIComboBoxWnd*>(window);
      window->CreateWithSize(16, 16);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(300));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_COMBOBOXIDWND:
    window = this->comboBoxIDWnd;
    if (window == nullptr) {
      window = new UIComboBoxIDWnd();
      this->comboBoxIDWnd = static_cast<UIComboBoxIDWnd*>(window);
      window->CreateWithSize(16, 16);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(300));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MENUWND:
    window = this->menuWnd;
    if (window == nullptr) {
      window = new UIMenuWnd();
      this->menuWnd = static_cast<UIMenuWnd*>(window);
      window->CreateWithSize(4, 4);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(300));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MINIMAPZOOMWND:
    window = this->minimapZoomWnd;
    if (window == nullptr) {
      window = new UIMinimapZoomWnd();
      this->minimapZoomWnd = static_cast<UIMinimapZoomWnd*>(window);
      window->CreateWithSize(128, 140);
      const int x = g_renderer->viewport.width - 145;
      window->Move(x, 17);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_CHATROOMCHANGEWND:
    window = this->chatRoomChangeWnd;
    if (window == nullptr) {
      window = new UIChatRoomChangeWnd();
      this->chatRoomChangeWnd = static_cast<UIChatRoomChangeWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_CHATROOMMAKEWND:
    window = this->chatRoomMakeWnd;
    if (window == nullptr) {
      window = new UIChatRoomMakeWnd();
      this->chatRoomMakeWnd = static_cast<UIChatRoomMakeWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_CHOOSESELLBUYWND:
    window = this->chooseSellBuyWnd;
    if (window == nullptr) {
      window = new UIChooseSellBuyWnd();
      this->chooseSellBuyWnd = static_cast<UIChooseSellBuyWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ITEMSELLWND:
    window = this->itemSellWnd;
    if (window == nullptr) {
      window = new UIItemSellWnd();
      this->itemSellWnd = static_cast<UIItemSellWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(300, 200);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemSellWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ITEMSELLWND2:
    window = this->itemSellWnd2;
    if (window == nullptr) {
      window = new UIItemSellWnd2();
      this->itemSellWnd2 = static_cast<UIItemSellWnd2*>(window);
      window->CreateWithSize(280, 120);
      window->Move(300, 200);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemSellWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MERCHANTITEMPURCHASEWND:
    window = this->merchantItemPurchaseWnd;
    if (window == nullptr) {
      window = this->merchantItemPurchaseWnd = new UIMerchantItemPurchaseWnd(0);
      window->CreateWithSize(280, 120);
      window->Move(300, 200);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->merchantItemPurchaseWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ITEMPURCHASEWND:
    window = this->itemPurchaseWnd;
    if (window == nullptr) {
      window = new UIItemPurchaseWnd();
      this->itemPurchaseWnd = static_cast<UIItemPurchaseWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(300, 200);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemPurchaseWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    this->EnsureWindow(WID_ITEMPARAMCHANGEDISPLAYWND);
    break;
  case WID_MERCHANTITEMMYSHOPWND:
    window = this->merchantItemMyShopWnd;
    if (window == nullptr) {
      window = this->merchantItemMyShopWnd = new UIMerchantItemMyShopWnd(0);
      window->CreateWithSize(280, 120);
      window->Move(0, 200);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->merchantItemMyShopWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MERCHANTITEMSHOPWND:
    window = this->merchantItemShopWnd;
    if (window == nullptr) {
      window = this->merchantItemShopWnd = new UIMerchantItemShopWnd(0);
      window->CreateWithSize(280, 120);
      window->Move(0, 200);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->merchantItemShopWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ITEMSHOPWND:
    window = this->itemShopWnd;
    if (window == nullptr) {
      window = new UIItemShopWnd();
      this->itemShopWnd = static_cast<UIItemShopWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(0, 200);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemShopWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ITEMSHOPWND2:
    window = this->itemShopWnd2;
    if (window == nullptr) {
      window = new UIItemShopWnd2();
      this->itemShopWnd2 = static_cast<UIItemShopWnd2*>(window);
      window->CreateWithSize(280, 120);
      window->Move(0, 200);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemShopWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_PARAITEMSHOPWND:
    window = this->paraItemShopWnd;
    if (window == nullptr) {
      window = new UIParaItemShopWnd();
      this->paraItemShopWnd = static_cast<UIParaItemShopWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(0, 200);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemShopWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_PARAITEMPURCHASEWND:
    window = this->paraItemPurchaseWnd;
    if (window == nullptr) {
      window = new UIParaItemPurchaseWnd();
      this->paraItemPurchaseWnd = static_cast<UIParaItemPurchaseWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(300, 200);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemPurchaseWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_PARARESULTWND:
    window = this->paraResultWnd;
    if (window == nullptr) {
      window = new UIParaResultWnd();
      this->paraResultWnd = static_cast<UIParaResultWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(300, 200);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, 0, 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_NOTIFYJOBLEVELUPWND:
    window = this->notifyJobLevelUpWnd;
    if (window == nullptr) {
      window = this->notifyJobLevelUpWnd = new UINotifyJobLevelUpWnd;
      window->CreateWithSize(43, 43);
      window->Move(0, g_renderer->viewport.height - 43);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_NOTIFYLEVELUPWND:
    window = this->notifyLevelUpWnd;
    if (window == nullptr) {
      window = new UINotifyLevelUpWnd();
      this->notifyLevelUpWnd = static_cast<UINotifyLevelUpWnd*>(window);
      window->CreateWithSize(43, 43);
      window->Move(g_renderer->viewport.width - 43, g_renderer->viewport.height - 43);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_NOTIFYQUESTWND:
    window = this->notifyQuestWnd;
    if (window == nullptr) {
      window = new UINotifyQuestWnd();
      this->notifyQuestWnd = static_cast<UINotifyQuestWnd*>(window);
      window->CreateWithSize(43, 43);
      window->Move(g_renderer->viewport.width - 43, g_renderer->viewport.height - 43);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_NCASH_CALLWND:
    window = this->nCashCallWnd;
    if (window == nullptr) {
      window = new UInCash_CallWnd();
      this->nCashCallWnd = static_cast<UInCash_CallWnd*>(window);
      window->CreateWithSize(43, 43);
      window->Move(g_renderer->viewport.width - 187, 16);
      this->AddRendered(window);
    }
    window->Show(g_serviceOptions.Get(TT_SHOW_CASHSHOP_BTN_ON_OFF));
    break;
  case WID_CARDITEMILLUSTWND:
    window = this->cardItemIllustWnd;
    if (window == nullptr) {
      window = new UICardItemIllustWnd();
      this->cardItemIllustWnd = static_cast<UICardItemIllustWnd*>(window);
      window->CreateWithSize(300, 417);
      window->Move(CenterOnViewportX(0), ScaleByScreenHeight(0));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MONSTERDISPLAYWND:
    window = this->monsterDisplayWnd;
    if (window == nullptr) {
      window = new UIMonsterDisplayWnd();
      this->monsterDisplayWnd = static_cast<UIMonsterDisplayWnd*>(window);
      window->CreateWithSize(100, 150);
      window->Move(CenterOnViewportX(0), ScaleByScreenHeight(0));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_RESTARTWND:
    window = this->restartWnd;
    if (window == nullptr) {
      window = new UIRestartWnd();
      this->restartWnd = static_cast<UIRestartWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_QUITWND:
    window = this->quitWnd;
    if (window == nullptr) {
      window = new UIQuitWnd();
      this->quitWnd = static_cast<UIQuitWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_SKILLDESCRIBEWND:
    window = this->skillDescribeWnd;
    if (window == nullptr) {
      window = new UISkillDescribeWnd();
      this->skillDescribeWnd = static_cast<UISkillDescribeWnd*>(window);
      window->CreateWithSize(304, 120);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300) - 120);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ITEMPARAMCHANGEDISPLAYWND:
    window = this->itemParamChangeDisplayWnd;
    if (window == nullptr) {
      window = new UIItemParamChangeDisplayWnd();
      this->itemParamChangeDisplayWnd = static_cast<UIItemParamChangeDisplayWnd*>(window);
      window->CreateWithSize(280, 34);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300) - 34);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemParamChangeDisplayWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_COMBINEDCARDITEMCOLLECTIONWND:
    window = this->combinedCardItemCollectionWnd;
    if (window == nullptr) {
      window = new UICombinedCardItemCollectionWnd();
      this->combinedCardItemCollectionWnd = static_cast<UICombinedCardItemCollectionWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->combinedCardItemCollectionWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ITEMCOLLECTIONWND:
    window = this->itemCollectionWnd;
    if (window == nullptr) {
      window = new UIItemCollectionWnd();
      this->itemCollectionWnd = static_cast<UIItemCollectionWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemCollectionWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ITEMCOLLECTION_COMPARISONWND:
    window = this->itemCollectionComparisonWnd;
    if (window == nullptr) {
      window = new UIItemCollection_ComparisonWnd();
      this->itemCollectionComparisonWnd = static_cast<UIItemCollection_ComparisonWnd*>(window);
      window->CreateWithSize(280, 120);
      this->AddRendered(window);
    }
    window->SendMsg(nullptr, UM_SETINFO, 0, 0, 0, 0);
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_COMBINEDCARDITEMCOLLECTION_COMPARISONWND:
    window = this->combinedCardItemCollectionComparisonWnd;
    if (window == nullptr) {
      window = new UICombinedCardItemCollection_ComparisonWnd();
      this->combinedCardItemCollectionComparisonWnd = static_cast<UICombinedCardItemCollection_ComparisonWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->combinedCardItemCollectionWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_NOTICECONFIRMWND:
    window = new UINoticeConfirmWnd();
    window->CreateWithSize(280, 120);
    window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
    this->AddRendered(window);
    break;
  case WID_DISCONNECTEDSERVERMSGWND:
    window = new UIDisconnectedServerMsgWnd();
    window->CreateWithSize(280, 120);
    window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
    this->AddRendered(window);
    break;
  case WID_MONSTERINFOWND:
    window = new UIMonsterInfoWnd();
    window->CreateWithSize(400, 200);
    window->Move(0, 0);
    this->AddRendered(window);
    break;
  case WID_MAKETARGETLISTWND:
    window = this->makeTargetListWnd;
    if (window == nullptr) {
      window = new UIMakeTargetListWnd();
      this->makeTargetListWnd = static_cast<UIMakeTargetListWnd*>(window);
      window->CreateWithSize(280, 150);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300) - 60);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ITEMREPAIRWND:
    window = this->itemRepairWnd;
    if (window == nullptr) {
      window = new UIItemRepairWnd();
      this->itemRepairWnd = static_cast<UIItemRepairWnd*>(window);
      window->CreateWithSize(280, 150);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300) - 60);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_WEAPONREFINEWND:
    window = this->weaponRefineWnd;
    if (window == nullptr) {
      window = new UIWeaponRefineWnd();
      this->weaponRefineWnd = static_cast<UIWeaponRefineWnd*>(window);
      window->CreateWithSize(280, 150);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300) - 60);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MAKETARGETPROCESSWND:
    window = this->makeTargetProcessWnd;
    if (window == nullptr) {
      window = new UIMakeTargetProcessWnd();
      this->makeTargetProcessWnd = static_cast<UIMakeTargetProcessWnd*>(window);
      window->CreateWithSize(280, 150);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300) - 60);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MAKETARGETRESULTWND:
    window = this->makeTargetResultWnd;
    if (window == nullptr) {
      window = new UIMakeTargetResultWnd();
      this->makeTargetResultWnd = static_cast<UIMakeTargetResultWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300) - 60);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_TALKBOXTRAPINPUTWND:
    window = new UITalkboxTrapInputWnd();
    window->CreateWithSize(280, 120);
    window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300) - 60);
    this->AddRendered(window);
    break;
  case WID_KEYSTROKEWND:
    window = this->keyStrokeWnd;
    if (window == nullptr) {
      window = new UIKeyStrokeWnd();
      this->keyStrokeWnd = static_cast<UIKeyStrokeWnd*>(window);
      window->CreateWithSize(60, 18);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300) - 60);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_EMOTIONWND:
    window = this->emotionWnd;
    if (window == nullptr) {
      window = new UIEmotionWnd();
      this->emotionWnd = static_cast<UIEmotionWnd*>(window);
      window->CreateWithSize(375, 260);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300) - 60);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->emotionWndInfo.x), 0, 0, 0);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_CASHEMOTIONLISTWND:
    window = this->cashEmotionListWnd;
    if (window == nullptr) {
      window = this->cashEmotionListWnd = new (std::nothrow) UICashEmotionListWnd();
      if (window == nullptr) {
        return nullptr;
      }
      window->CreateWithSize(298, 380);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(400) - 60);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->cashEmotionListWndInfo.x), 0, 0, 0);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_PETINFOWND:
    if (g_session.petJob == -1) {
      break;
    }
    window = this->petInfoWnd;
    if (window == nullptr) {
      window = new UIPetInfoWnd();
      this->petInfoWnd = static_cast<UIPetInfoWnd*>(window);
      window->CreateWithSize(280, 180);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(400) - 60);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->petInfoWndInfo.x), 0, 0, 0);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_PETEGGLISTWND:
    window = this->petEggListWnd;
    if (window == nullptr) {
      window = new UIPetEggListWnd();
      this->petEggListWnd = static_cast<UIPetEggListWnd*>(window);
      window->CreateWithSize(200, 200);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_PETTAMINGDECEIVEWND:
    window = this->petTamingDeceiveWnd;
    if (window == nullptr) {
      window = new UIPetTamingDeceiveWnd();
      this->petTamingDeceiveWnd = static_cast<UIPetTamingDeceiveWnd*>(window);
      window->CreateWithSize(196, 256);
      window->Move(g_renderer->viewport.width / 2 - 98, g_renderer->viewport.height / 2 - 128);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MAKINGARROWLISTWND:
    window = this->makingArrowListWnd;
    if (window == nullptr) {
      window = new UIMakingArrowListWnd();
      this->makingArrowListWnd = static_cast<UIMakingArrowListWnd*>(window);
      window->CreateWithSize(200, 200);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_SELECTCARTWND:
    window = this->selectCartWnd;
    if (window == nullptr) {
      window = new UISelectCartWnd();
      this->selectCartWnd = static_cast<UISelectCartWnd*>(window);
      window->CreateWithSize(385, 98);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_SPELLLISTWND:
    if (this->spellListWnd) {
      this->RetireWindow(this->spellListWnd);
      this->spellListWnd = nullptr;
    }
    window = new UISpellListWnd();
      this->spellListWnd = static_cast<UISpellListWnd*>(window);
    window->CreateWithSize(200, 200);
    window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
    this->AddRendered(window);
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_GRAFFISTRBOXWND:
    window = new UIGraffiStrboxWnd();
    window->CreateWithSize(280, 120);
    window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300) - 60);
    this->AddRendered(window);
    break;
  case WID_PROHIBITLISTWND:
    window = this->prohibitListWnd;
    if (window == nullptr) {
      window = new UIProhibitListWnd();
      this->prohibitListWnd = static_cast<UIProhibitListWnd*>(window);
      window->CreateWithSize(500, 400);
      window->Move(CenterOnViewportX(100), ScaleByScreenHeight(100));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_BOOKWND:
    window = this->bookWnd;
    if (window == nullptr) {
      window = new UIBookWnd();
      this->bookWnd = static_cast<UIBookWnd*>(window);
      window->CreateWithSize(600, 420);
      window->Move(CenterOnViewportX(0), ScaleByScreenHeight(0));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_JOINFRIENDACCEPTWND:
    window = this->joinFriendAcceptWnd;
    if (window == nullptr) {
      window = new UIJoinFriendAcceptWnd();
      this->joinFriendAcceptWnd = static_cast<UIJoinFriendAcceptWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_HOMUNINFOWND:
    if (g_session.m_homunJob == -1) {
      break;
    }
    window = this->homunInfoWnd;
    if (window == nullptr) {
      window = new UIHomunInfoWnd();
      this->homunInfoWnd = static_cast<UIHomunInfoWnd*>(window);
      window->CreateWithSize(280, 208);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(400) - 60);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->homunInfoWndInfo.x), 0, 0, 0);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_SKILLLISTWND_SKILLTAB_0:
    if (this->homunculusSkillWnd == nullptr) {
      UISkillListWnd* skillList = new UISkillListWnd();
      window = skillList;
      this->homunculusSkillWnd = skillList;
      skillList->skillTab = SKILL_LIST_TAB_HOMUNCULUS;
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
      this->homunculusSkillWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->homunculusSkillWndInfo), 0, 0, 0);
    } else {
      window = this->homunculusSkillWnd;
    }
    this->homunculusSkillWnd->skillTab = SKILL_LIST_TAB_HOMUNCULUS;
    window->Show(WINDOW_VISIBLE);
    this->homunculusSkillWndVisible = 1;
    break;
  case WID_MERINFOWND:
    if (g_session.m_mercenaryClass == -1) {
      break;
    }
    window = this->mercenaryInfoWnd;
    if (window == nullptr) {
      window = new UIMerInfoWnd();
      this->mercenaryInfoWnd = static_cast<UIMerInfoWnd*>(window);
      window->CreateWithSize(280, 180);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(400) - 60);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->merInfoWndInfo.x), 0, 0, 0);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_SELECTREPLAYDATAWND:
    window = new UISelectReplayDataWnd();
    window->CreateWithSize(280, 311);
    window->Move(CenterOnViewportX(320) - 140, CenterOnViewportY(240) - 160);
    this->AddRendered(window);
    break;
  case WID_REPLAYCONTROLWND:
    if (this->replayControlWnd == nullptr) {
      window = new UIReplayControlWnd();
      this->replayControlWnd = static_cast<UIReplayControlWnd*>(window);
      window->CreateWithSize(197, 138);
      window->Move(ScaleToViewportWidth(640) - 197, ScaleByScreenHeight(480) - 138);
      window->renderLayer = 0;
      this->rendered.sort(WindowLayerGreater());
      this->AddRendered(window);
    }
    break;
  case WID_REPLAYRECCONTROLWND:
    if (this->replayRecordControlWnd == nullptr) {
      if (Replay::Instance().state == REPLAY_STATE_RECORDING) {
        window = this->replayRecordControlWnd = new UIReplayRECControlWnd(REPLAY_RECORDING_WINDOW_MODE_RECORDING);
      } else {
        window = this->replayRecordControlWnd = new UIReplayRECControlWnd(REPLAY_RECORDING_WINDOW_MODE_IDLE);
      }
      window->CreateWithSize(194, 34);
      window->Move(CenterOnViewportX(259), CenterOnViewportY(230));
      this->AddRendered(window);
      this->replayRecordControlWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->replayRecControlWndInfo), 0, 0, 0);
    }
    break;
  case WID_NAVIGATIONV4WND:
    if (this->navigationWnd == nullptr) {
      this->RecordOpenWindow(WID_NAVIGATIONV4WND);
      g_navigationManager.hideWindow = false;
      window = new UINavigationV4Wnd();
      this->navigationWnd = static_cast<UINavigationV4Wnd*>(window);
      window->CreateWithSize(272, 338);
      this->navigationWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->navigationWindowInfo.x), 0, 0, 0);
      this->AddRendered(window);
    }
    break;
  case WID_NAVIGATIONHELPWND:
    if (this->LookupWindow(WID_NAVIGATIONHELPWND) == nullptr) {
      window = new UINavigationHelpWnd();
      window->CreateWithSize(310, 200);
      window->Move(100, 100);
      this->AddRendered(window);
    }
    break;
  case WID_NAVIGATIONROADICONWND:
    if (this->LookupWindow(WID_NAVIGATIONROADICONWND) == nullptr) {
      int x = 200;
      int y = 200;
      if (this->navigationWnd) {
        x = this->navigationWnd->geometry.x;
        y = this->navigationWnd->geometry.y;
      }
      window = new UINavigationroadiconWnd();
      window->CreateWithSize(158, 102);
      window->Move(x + 113, y + 211);
      this->AddRendered(window);
    }
    break;
  case WID_NAVIGATIONRUIDEWND:
    if (this->LookupWindow(WID_NAVIGATIONRUIDEWND) == nullptr) {
      int x = 200;
      int y = 200;
      if (this->navigationWnd) {
        x = this->navigationWnd->geometry.x;
        y = this->navigationWnd->geometry.y;
      }
      window = new UINavigationRuideWnd();
      window->CreateWithSize(150, 338);
      window->Move(x + 272, y);
      this->AddRendered(window);
    }
    break;
  case WID_SKILLLISTWND_SKILLTAB_1:
    if (this->mercenarySkillWnd == nullptr) {
      UISkillListWnd* skillList = new UISkillListWnd();
      window = skillList;
      this->mercenarySkillWnd = skillList;
      skillList->skillTab = SKILL_LIST_TAB_MERCENARY;
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200));
      this->AddRendered(window);
      this->mercenarySkillWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->mercenarySkillWndInfo), 0, 0, 0);
    } else {
      window = this->mercenarySkillWnd;
    }
    this->mercenarySkillWnd->skillTab = SKILL_LIST_TAB_MERCENARY;
    window->Show(WINDOW_VISIBLE);
    this->mercenarySkillWndVisible = 1;
    break;
  case WID_AUTOMESSAGEWND:
    window = this->autoMessageWnd;
    if (window == nullptr) {
      window = new UIAutoMessageWnd();
      this->autoMessageWnd = static_cast<UIAutoMessageWnd*>(window);
      window->CreateWithSize(280, 48);
      window->Move(CenterOnViewportX(185), CenterOnViewportY(180));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_SELCHARFORUSERVERWND: {
    const int width = g_session.characterCount > 12 ? 783 : 540;
    window = new UISelCharForUServerWnd();
      this->selCharForUServerWnd = static_cast<UISelCharForUServerWnd*>(window);
    window->CreateWithSize(width, 400);
    window->Move((g_renderer->viewport.width - width) / 2, (g_renderer->viewport.height - 400) / 2);
    this->AddRendered(window);
    break;
  }
  case WID_CHANGENAMEWND:
    window = this->changeNameWnd;
    if (window == nullptr) {
      window = new UIChangeNameWnd();
      this->changeNameWnd = static_cast<UIChangeNameWnd*>(window);
      window->CreateWithSize(184, 105);
      window->Move(CenterOnViewportX(260), CenterOnViewportY(180));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_REBIRTHWND:
    window = this->rebirthWnd;
    if (window == nullptr) {
      window = new UIRebirthWnd();
      this->rebirthWnd = static_cast<UIRebirthWnd*>(window);
      window->CreateWithSize(280, 143);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_SUBCHATHISWND:
    window = this->subChatHistoryWnd;
    if (window == nullptr) {
      window = new UISubChatHisWnd();
      this->subChatHistoryWnd = static_cast<UISubChatHisWnd*>(window);
      window->CreateWithSize(300, 95);
      this->AddRendered(window);
      this->subChatHistoryWnd->SetId(WID_SUBCHATHISWND);
      this->subChatHistoryWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->subChatHisWndInfo[0].x), 0, 0, 0);
    }
    window->Show(WINDOW_HIDDEN);
    break;
  case WID_SUBCHATHISWND2:
    window = this->secondSubChatHistoryWnd;
    if (window == nullptr) {
      window = new UISubChatHisWnd();
      this->secondSubChatHistoryWnd = static_cast<UISubChatHisWnd*>(window);
      window->CreateWithSize(300, 95);
      this->AddRendered(window);
      this->secondSubChatHistoryWnd->SetId(WID_SUBCHATHISWND2);
      this->secondSubChatHistoryWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->subChatHisWndInfo[1].x), 0, 0, 0);
    }
    window->Show(WINDOW_HIDDEN);
    break;
  case WID_BATTLEMSGOPTIONWND:
    window = this->battleMsgOptionWnd;
    if (window == nullptr) {
      window = new UIBattleMsgOptionWnd();
      this->battleMsgOptionWnd = static_cast<UIBattleMsgOptionWnd*>(window);
      window->CreateWithSize(280, 200);
      window->Move(CenterOnViewportX(400), ScaleByScreenHeight(200));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_SUBCHATMINIWND:
    window = this->subChatMiniWnd;
    if (window == nullptr) {
      window = new UISubChatMiniWnd();
      this->subChatMiniWnd = static_cast<UISubChatMiniWnd*>(window);
      window->CreateWithSize(5, 5);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MEMORIALDUNWND:
    if (g_session.memorialDungeonName == "") {
      return nullptr;
    }
    window = this->memorialDunWnd;
    if (window == nullptr) {
      window = new UIMemorialDunWnd();
      this->memorialDunWnd = static_cast<UIMemorialDunWnd*>(window);
      window->CreateWithSize(200, 150);
      if (g_session.memorialWindowX >= 0 && g_session.memorialWindowY >= 0) {
        window->Move(g_session.memorialWindowX, g_session.memorialWindowY);
      } else {
        window->Move(0, 310);
      }
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    g_session.memorialWindowOpen = 1;
    break;
  case WID_EQUIPWND_VIEWOTHER_1:
    window = this->otherEquipWnd;
    if (window == nullptr) {
      UIEquipWnd* equipment = new UIEquipWnd();
      window = equipment;
      this->otherEquipWnd = equipment;
      equipment->m_viewOther = 1;
      window->CreateWithSize(280, 167);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
      this->AddRendered(window);
      g_snapMgr.Add(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ROMAPWND:
    window = this->roMapWnd;
    if (window == nullptr) {
      this->roMapWnd = new UIRoMapWnd();
      window = this->roMapWnd;
      window->CreateWithSize(g_renderer->viewport.width, g_renderer->viewport.height);
      window->Move(0, 0);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    g_windowMgr.Promote(this->roMapWnd);
    g_windowMgr.Promote(this->navigationWnd);
    break;
  case WID_ESCOPTIONWND:
    if (this->macroDetectorWnd || this->macroBlackListCheckWnd) {
      break;
    }
    window = this->escOptionWnd;
    if (window == nullptr) {
      window = new UIEscOptionWnd();
      this->escOptionWnd = static_cast<UIEscOptionWnd*>(window);
      window->CreateWithSize(280, 143);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_HOTKEYWND:
  case WID_RELOADLUASCRIPTWND:
  case WID_QUIKSLOTWND:
  case WID_BATTLEFIELD_DESCRIBEWND:
  case WID_BATTLEFIELD_STATUSWND:
  case WID_BATTLEFIELD_HELPWND:
  case WID_SEARCH_STORE_INFO:
  case WID_SHOWINFO_TESTLAYER:
  case WID_EXMACRO_SETUPWND:
    window = this->CreateLayoutWindow(id);
    if (window == nullptr) {
      break;
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_JOINTO_BATTLEFIELDWND:
    window = this->LookupWindow(WID_JOINTO_BATTLEFIELDWND);
    if (window == nullptr) {
      window = new UIEntryQueueWnd();
      window->CreateWithSize(350, 350);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->entryQueueWndInfo), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ENTRYQUEUESTANDBYWND:
    window = this->LookupWindow(WID_ENTRYQUEUESTANDBYWND);
    if (window == nullptr) {
      UIEntryQueueStandByWnd* standBy = new UIEntryQueueStandByWnd();
      window = standBy;
      standBy->Create();
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ENTRYQUEUEREQUESTWND:
    window = this->LookupWindow(WID_ENTRYQUEUEREQUESTWND);
    if (window == nullptr) {
      UIEntryQueueRequestWnd* request = new UIEntryQueueRequestWnd();
      window = request;
      request->Create();
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ENTRYQUEUEHELPWND:
    window = this->LookupWindow(WID_ENTRYQUEUEHELPWND);
    if (window == nullptr) {
      window = new UIEntryQueueHelpWnd();
      window->CreateWithSize(100, 100);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MERCHANTSHOPMAKEWND_MODE_1:
    window = this->buyingShopMakeWnd;
    if (window == nullptr) {
      window = this->buyingShopMakeWnd = new UIMerchantShopMakeWnd(1);
      window->CreateWithSize(360, 289);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(200));
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->buyingShopMakeWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    this->EnsureWindow(WID_MERCHANTMIRRORITEMWND_MODE_1);
    break;
  case WID_MERCHANTMIRRORITEMWND_MODE_1:
    window = this->buyingShopMirrorItemWnd;
    if (window == nullptr) {
      window = this->buyingShopMirrorItemWnd = new UIMerchantMirrorItemWnd(MERCHANT_MIRROR_BUYING);
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(0), ScaleByScreenHeight(120));
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->buyingMirrorItemWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MERCHANTITEMMYSHOPWND_MODE_1:
    window = this->buyingShopMyItemsWnd;
    if (window == nullptr) {
      window = this->buyingShopMyItemsWnd = new UIMerchantItemMyShopWnd(1);
      window->CreateWithSize(280, 120);
      window->Move(0, 200);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->buyingItemMyShopWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MERCHANTITEMSHOPWND_MODE_1:
    window = this->buyingShopItemsWnd;
    if (window == nullptr) {
      window = this->buyingShopItemsWnd = new UIMerchantItemShopWnd(1);
      window->CreateWithSize(350, 120);
      window->Move(0, 200);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->buyingItemShopWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MERCHANTITEMPURCHASEWND_MODE_1:
    window = this->buyingShopPurchaseWnd;
    if (window == nullptr) {
      window = this->buyingShopPurchaseWnd = new UIMerchantItemPurchaseWnd(1);
      window->CreateWithSize(280, 120);
      window->Move(300, 200);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->buyingItemPurchaseWndInfo.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MERCHANTMIRRORITEMWND_MODE_2:
    window = this->purchaseMirrorItemWnd;
    if (window == nullptr) {
      window = this->purchaseMirrorItemWnd = new UIMerchantMirrorItemWnd(MERCHANT_MIRROR_PURCHASE);
      window->CreateWithSize(280, 120);
      window->Move(300, 0);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->buyingMirrorItemWndInfo2.x), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_COLLECTIONSYSTEMWND:
    window = this->collectionSystemWnd;
    if (window == nullptr) {
      window = new CUICollectionSystemWnd();
      this->collectionSystemWnd = static_cast<CUICollectionSystemWnd*>(window);
      window->CreateWithSize(196, 256);
      window->Move(g_renderer->viewport.width / 2 - 98, g_renderer->viewport.height / 2 - 128);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_SECONDPASSWORDINPUTWND: {
    const int minX = (g_renderer->viewport.width - 540) / 2;
    const int rangeX = g_renderer->viewport.width - 540;
    const int minY = (g_renderer->viewport.height - 365) / 2;
    const int rangeY = g_renderer->viewport.height - 365;
    window = this->secondPasswordInputWnd;
    if (window == nullptr) {
      window = new UISecondPasswordInputWnd();
      this->secondPasswordInputWnd = static_cast<UISecondPasswordInputWnd*>(window);
      window->CreateWithSize(540, 365);
      int x;
      int y;
      for (;;) {
        x = std::rand() % rangeX;
        y = std::rand() % rangeY;
        if (x > minX && x < rangeX && y > minY && y < rangeY) {
          break;
        }
        std::rand();
        std::rand();
      }
      window->Move(x, y);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    this->secondPasswordInputWnd->CreateKeypad(g_session.m_loginAccountId);
    this->secondPasswordInputWnd->SetInputMode(0);
    break;
  }
  case WID_SECONDPASSWORDEDITWND: {
    const int minX = (g_renderer->viewport.width - 540) / 2;
    const int rangeX = g_renderer->viewport.width - 540;
    const int minY = (g_renderer->viewport.height - 365) / 2;
    const int rangeY = g_renderer->viewport.height - 365;
    window = this->secondPasswordEditWnd;
    if (window == nullptr) {
      window = this->secondPasswordEditWnd = new UISecondPasswordEditWnd;
      window->CreateWithSize(540, 365);
      int x;
      int y;
      for (;;) {
        x = std::rand() % rangeX;
        y = std::rand() % rangeY;
        if (x > minX && x < rangeX && y > minY && y < rangeY) {
          break;
        }
        std::rand();
        std::rand();
      }
      window->Move(x, y);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    this->secondPasswordEditWnd->CreateKeypad(g_session.m_loginAccountId);
    this->secondPasswordEditWnd->SetInputMode(1);
    break;
  }
  case WID_MERGEITEMWND:
    window = this->LookupWindow(WID_MERGEITEMWND);
    if (window == nullptr) {
      window = new CMergeItemWnd();
      window->CreateWithSize(1, 1);
      window->Show(WINDOW_VISIBLE);
      window->Move(static_cast<int>(g_renderer->viewport.width * 0.5), static_cast<int>(g_renderer->viewport.height * 0.5));
      this->AddRendered(window);
    }
    break;
  case WID_MERCHANTITEMPURCHASEMSGWND:
    if (this->LookupWindow(WID_MERCHANTITEMPURCHASEMSGWND) == nullptr) {
      this->CloseWindow(WID_MERCHANTITEMPURCHASEMSGWND);
    }
    window = new (std::nothrow) UIMerchantItemPurchaseMSGWnd();
    if (window == nullptr) {
      break;
    }
    window->CreateWithSize(300, 150);
    window->Move((g_renderer->viewport.width - window->geometry.width) / 2, (g_renderer->viewport.height - window->Height()) / 2);
    window->Show(WINDOW_VISIBLE);
    this->AddRendered(window);
    break;
  case WID_CLANINFOMANAGEWND:
    window = this->clanInfoManageWnd;
    if (window == nullptr) {
      window = new UIClanInfoManageWnd();
      this->clanInfoManageWnd = static_cast<UIClanInfoManageWnd*>(window);
      window->CreateWithSize(400, 317);
      window->Move(ScaleToViewportWidth(0), 147);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->clanInfoManageWndInfo), 0, 0, 0);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_BANK_NEWWND:
    if (this->LookupWindow(WID_REFININGWND)) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANNOT_OPEN_BANKING_DURING_REFINING)), 255, 0, 0, 0);
      break;
    }
    if (this->LookupWindow(WID_GRADEENCHANTWND)) {
      g_windowMgr.SendNotice(
        UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANNOT_OPEN_BANKING_DURING_GRADE_ENCHANT)), 255, 0, 0, 0
      );
      break;
    }
    if (this->LookupWindow(WID_ENCHANTUI)) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANNOT_OPEN_BANKING_DURING_ENCHANT)), 255, 0, 0, 0);
      break;
    }
    if (this->LookupWindow(WID_EXPANDEDBARTERMARKETWND)) {
      g_windowMgr.SendNotice(
        UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANNOT_OPEN_BANKING_DURING_EXPANDED_BARTERMARKET)), 255, 0, 0, 0
      );
      break;
    }
    if (g_windowMgr.LookupWindow(WID_RUNESYSTEMWND)) {
      g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_DURING_CANNOT_OPEN_BANKING)), 255, 0, 0, 0);
      break;
    }
    window = this->bankNewWnd;
    if (window == nullptr) {
      window = new UIBank_NewWnd();
      this->bankNewWnd = static_cast<UIBank_NewWnd*>(window);
      window->CreateWithSize(280, 153);
      window->Move(static_cast<int>(g_renderer->viewport.width * 0.5 - 140.0), static_cast<int>(g_renderer->viewport.height * 0.5 - 77.0));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_GUILD_STORAGE_LOG:
    window = this->guildStorageLogWnd;
    if (window == nullptr) {
      window = new UIGuild_Storage_Log();
      this->guildStorageLogWnd = static_cast<UIGuild_Storage_Log*>(window);
      window->CreateWithSize(400, 250);
      window->Move(static_cast<int>(g_renderer->viewport.width * 0.5 - 300.0), static_cast<int>(g_renderer->viewport.height * 0.5 - 225.0));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MERCHANTITEMLOGWND_MODE_0:
  case WID_MERCHANTITEMLOGWND_MODE_1:
    window = this->LookupWindow(static_cast<WindowId>(id));
    if (window == nullptr) {
      if (id == WID_MERCHANTITEMLOGWND_MODE_1) {
        window = new UIMerchantItemLogWnd(1);
      } else {
        window = new UIMerchantItemLogWnd(0);
      }
      window->CreateWithSize(450, 152);
      window->Move(0, 200);
      window->Show(WINDOW_HIDDEN);
      this->AddRendered(window);
    }
    break;
  case WID_OPENMAILBOXWND:
    window = this->openMailBoxWnd;
    if (window == nullptr) {
      window = new UIOpenMailBoxWnd();
      this->openMailBoxWnd = static_cast<UIOpenMailBoxWnd*>(window);
      window->CreateWithSize(43, 43);
      window->Move(g_renderer->viewport.width - 234, 16);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_RODEXINBOXWND:
    window = this->rodexInboxWnd;
    if (window == nullptr) {
      window = new UIRodexInboxWnd();
      this->rodexInboxWnd = static_cast<UIRodexInboxWnd*>(window);
      window->CreateWithSize(309, 416);
      window->Move(CenterOnViewportX(100), ScaleByScreenHeight(100));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_RODEXCOMPOSEWND:
    window = this->rodexComposeWnd;
    if (window == nullptr) {
      window = new UIRodexComposeWnd();
      this->rodexComposeWnd = static_cast<UIRodexComposeWnd*>(window);
      window->CreateWithSize(300, 400);
      window->Move(CenterOnViewportX(120), ScaleByScreenHeight(120));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_RODEXCONTENTSWND:
    window = this->rodexContentsWnd;
    if (window == nullptr) {
      window = new UIRodexContentsWnd();
      this->rodexContentsWnd = static_cast<UIRodexContentsWnd*>(window);
      window->CreateWithSize(300, 400);
      window->Move(CenterOnViewportX(120), ScaleByScreenHeight(120));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_PETEVOLUTIONWND:
    window = this->LookupWindow(WID_PETEVOLUTIONWND);
    if (window == nullptr) {
      window = new UIPetEvolutionWnd();
      window->CreateWithSize(290, 400);
      window->Move(static_cast<int>((g_renderer->viewport.width - 290) * 0.5), static_cast<int>((g_renderer->viewport.height - 400) * 0.5));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_SECONDCOSTUMEWND:
    window = dynamic_cast<UIFrameWnd*>(this->LookupWindow(WID_SECONDCOSTUMEWND));
    if (window == nullptr) {
      window = new UISecondCostumeWnd();
      this->secondCostumeWnd = static_cast<UISecondCostumeWnd*>(window);
      window->CreateWithSize(395, 205);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(200) + 46);
      window->Show(WINDOW_VISIBLE);
      this->AddRendered(window);
    }
    break;
  case WID_MILEAGEWND:
    window = this->LookupWindow(WID_MILEAGEWND);
    if (window == nullptr) {
      window = new UIMileageWnd();
      CBitmapRes* bitmap = static_cast<CBitmapRes*>(ResourceMgr::Instance().Load(ResolveUiFileName("유저인터페이스\\basic_interface\\mileage_bg1.bmp")));
      if (bitmap == nullptr) {
        window->CreateWithSize(150, 70);
        window->Move(g_renderer->viewport.width - 480, 12);
      } else {
        window->CreateWithSize(bitmap->image.width, bitmap->image.height);
        if (this->nCashCallWnd) {
          window->Move(g_renderer->viewport.width - 292, 11);
        } else {
          window->Move(g_renderer->viewport.width - bitmap->image.width - 340, 12);
        }
      }
      this->AddRendered(window);
    }
    window->Show(g_serviceOptions.Get(TT_SHOW_GOLDPCCAFE_ON_OFF));
    break;
  case WID_OPENROULLETTEWND:
    window = this->openRoulletteWnd;
    if (window == nullptr) {
      window = new UIOpenRoulletteWnd();
      this->openRoulletteWnd = static_cast<UIOpenRoulletteWnd*>(window);
      window->CreateWithSize(43, 43);
      window->Move(g_renderer->viewport.width - 187, 71);
      this->AddRendered(window);
    }
    window->Show(g_serviceOptions.Get(TT_SHOW_ROULETTE_BTN_ON_OFF));
    break;
  case WID_ROULLETTEWND:
    window = this->roulletteWnd;
    if (window == nullptr) {
      UIRoulletteWnd* roulette = new UIRoulletteWnd();
      window = roulette;
      this->roulletteWnd = roulette;
      window->CreateWithSize(640, 497);
      window->Move(static_cast<int>(g_renderer->viewport.width * 0.5 - 320.0), static_cast<int>(g_renderer->viewport.height * 0.5 - 240.0));
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_ACHIEVEMENTWND:
    window = dynamic_cast<UIFrameWnd*>(this->LookupWindow(WID_ACHIEVEMENTWND));
    if (window == nullptr) {
      window = new UIAchievementWnd();
      window->CreateWithSize(750, 468);
      window->Move((g_renderer->viewport.width - 750) / 2, (g_renderer->viewport.height - 468) / 2);
      window->Show(WINDOW_VISIBLE);
      this->AddRendered(window);
    }
    if (UIWindow* basicInfo = g_windowMgr.LookupWindow(WID_MENUICONWND)) {
      basicInfo->SendMsg(nullptr, UM_COMMAND, ID_NOTICE, MENUICON_ACHIEVEMENT, 0, 0);
    }
    break;
  case WID_ACHTRACINGWND:
    window = dynamic_cast<UIFrameWnd*>(this->LookupWindow(WID_ACHTRACINGWND));
    if (window == nullptr) {
      window = new UIAchTracingWnd();
      window->CreateWithSize(300, 150);
      window->Move(g_renderer->viewport.width - 350, (g_renderer->viewport.height - 150) / 2);
      window->Show(WINDOW_VISIBLE);
      window->renderLayer = 5;
      this->AddRendered(window);
      this->rendered.sort(WindowLayerGreater());
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->achTracingWndInfo), 0, 0, 0);
    }
    break;
  case WID_MINIMAPWND:
    if (this->miniMapWnd == nullptr) {
      window = new UIMiniMapWnd();
      this->miniMapWnd = static_cast<UIMiniMapWnd*>(window);
      window->CreateWithSize(this->miniMapWndInfo.width, this->miniMapWndInfo.height);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->miniMapWndInfo), 0, 0, 0);
      window->Show(WINDOW_VISIBLE);
      this->AddRendered(window);
    }
    break;
  case WID_EDITCTRLWND:
    if (this->editCtrlWnd == nullptr) {
      window = new UIEditctrlWnd();
      this->editCtrlWnd = static_cast<UIEditctrlWnd*>(window);
      window->CreateWithSize(250, 42);
      window->Move(g_mouse.x, g_mouse.y);
      window->Show(WINDOW_VISIBLE);
      this->AddRendered(window);
    }
    break;
  case WID_ROUNDBOXTOOLTIPWND:
    if (this->LookupWindow(WID_ROUNDBOXTOOLTIPWND) == nullptr) {
      window = new UIRoundBoxTooltipWnd();
      this->roundBoxTooltipWnd = static_cast<UIRoundBoxTooltipWnd*>(window);
      window->CreateWithSize(100, 200);
      window->Move(CenterOnViewportX(185), ScaleByScreenHeight(300) - 120);
      this->AddRendered(window);
    } else {
      window = this->roundBoxTooltipWnd;
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_STYLINGSHOPWND:
    window = this->LookupWindow(WID_STYLINGSHOPWND);
    if (window == nullptr) {
      window = new UIStylingShopWnd();
      window->CreateWithSize(480, 330);
      window->Move((g_renderer->viewport.width - 480) / 2, (g_renderer->viewport.height - 330) / 2);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_CAPTCHAREGISTERWND:
    window = this->captchaRegisterWnd;
    if (window == nullptr) {
      window = new UICaptchaRegisterWnd();
      this->captchaRegisterWnd = static_cast<UICaptchaRegisterWnd*>(window);
      window->CreateWithSize(290, 211);
      window->Move((g_renderer->viewport.width - 290) / 2, (g_renderer->viewport.height - 211) / 2);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_MACRODETECTORWND:
    window = this->macroDetectorWnd;
    if (window == nullptr) {
      window = new UIMacroDetectorWnd();
      this->macroDetectorWnd = static_cast<UIMacroDetectorWnd*>(window);
      window->CreateWithSize(340, 312);
      window->Move((g_renderer->viewport.width - 340) / 2, (g_renderer->viewport.height - 312) / 2);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    this->macroDetectorEditWnd = this->macroDetectorWnd->m_editCtrl;
    break;
  case WID_MACROREPORTERWND:
    window = this->macroReporterWnd;
    if (window == nullptr) {
      window = new UIMacroReporterWnd();
      this->macroReporterWnd = static_cast<UIMacroReporterWnd*>(window);
      window->CreateWithSize(249, 308);
      window->Move(g_renderer->viewport.width - 299, (g_renderer->viewport.height - 308) / 2);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->macroReporterWndInfo), 0, 0, 0);
    this->macroReporterWndInfo.visible = true;
    break;
  case WID_MACROUSERINFOWND:
    window = this->macroUserInfoWnd;
    if (window == nullptr) {
      window = new UIMacroUserInfoWnd();
      this->macroUserInfoWnd = static_cast<UIMacroUserInfoWnd*>(window);
      window->CreateWithSize(200, 37);
      window->Move((g_renderer->viewport.width - 200) / 2, (g_renderer->viewport.height - 37) / 2);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_CAPTCHAPREVIEWWND:
    window = this->captchaPreviewWnd;
    if (window == nullptr) {
      window = new UICaptchaPreviewWnd();
      this->captchaPreviewWnd = static_cast<UICaptchaPreviewWnd*>(window);
      window->CreateWithSize(220, 90);
      window->Move((g_renderer->viewport.width - 220) / 2, (g_renderer->viewport.height - 90) / 2);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_VIEWCAMERAINFOWND:
    window = this->LookupWindow(WID_VIEWCAMERAINFOWND);
    if (window == nullptr) {
      int x = g_renderer->viewport.width - 200;
      int y = 200;
      window = new UIViewCameraInfoWnd();
      window->CreateWithSize(150, 100);
      if (this->miniMapWnd) {
        x = this->miniMapWnd->geometry.x;
        y = this->miniMapWnd->geometry.height + 20 + this->miniMapWnd->geometry.y;
      }
      window->Move(x, y);
      window->renderLayer = 1;
      this->AddRendered(window);
      this->rendered.sort(WindowLayerGreater());
    }
    window->Show(g_session.showCameraInfo);
    break;
  case WID_LAPINEBOXWND:
    if (this->LookupWindow(WID_LAPINEBOXWND) == nullptr) {
      window = new UILapineBoxWnd();
      window->CreateWithSize(400, 250);
      window->Move((g_renderer->viewport.width - 400) / 2, (g_renderer->viewport.height - 250) / 2);
      this->AddRendered(window);
    }
    break;
  case WID_TRANSMENUWND:
    window = this->LookupWindow(WID_TRANSMENUWND);
    if (window == nullptr) {
      window = new UITransMenuWnd();
      window->CreateWithSize(30, 40);
      this->AddRendered(window);
    } else {
      window->Show(WINDOW_VISIBLE);
      this->Promote(window);
    }
    break;
  case WID_PREVIEWEQUIPWND:
    if (this->LookupWindow(WID_PREVIEWEQUIPWND) == nullptr) {
      window = new UIPreviewEquipWnd();
      window->CreateWithSize(280, 260);
      window->Move(
        static_cast<int>((g_renderer->viewport.width - 280) * 0.5f), static_cast<int>((g_renderer->viewport.height - 260) * 0.5f)
      );
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->previewEquipWndInfo), 0, 0, 0);
      this->AddRendered(window);
    } else {
      window = this->LookupWindow(WID_PREVIEWEQUIPWND);
    }
    break;
  case WID_REFININGWND: {
    const int x = static_cast<int>((g_renderer->viewport.width - 264) * 0.5f);
    const int y = static_cast<int>((g_renderer->viewport.height - 346) * 0.5f);
    this->EnsureWindow(WID_ITEMWND);
    if (this->itemWnd) {
      this->itemWnd->Move(x + 264, y - this->itemWnd->geometry.height + 346);
    }
    if (this->rodexInboxWnd) {
      this->CloseWindow(WID_RODEXCOMPOSEWND);
      this->CloseWindow(WID_RODEXCONTENTSWND);
      this->rodexInboxWnd->SendMsg(nullptr, UM_COMMAND, ID_CLOSE, 0, 0, 0);
      this->SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CLOSE_RODEX_FOR_REFINING)), 255, 0, 0, 0);
    }
    if (this->bankNewWnd) {
      g_windowMgr.CloseWindow(WID_BANK_NEWWND);
      this->SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CLOSE_BANKING_FOR_REFINING)), 255, 0, 0, 0);
    }
    if (this->LookupWindow(WID_REFININGWND) == nullptr) {
      window = new UIRefiningWnd();
      window->CreateWithSize(264, 346);
      window->Move(x, y);
      this->AddRendered(window);
    } else {
      window = this->LookupWindow(WID_REFININGWND);
    }
    break;
  }
  case WID_LAPINEUPGRADEBOXWND:
    if (this->LookupWindow(WID_LAPINEUPGRADEBOXWND) == nullptr) {
      window = new UILapineUpgradeBoxWnd();
      window->CreateWithSize(400, 250);
      window->Move((g_renderer->viewport.width - 400) / 2, (g_renderer->viewport.height - 250) / 2);
      this->AddRendered(window);
    } else {
      window = this->LookupWindow(WID_LAPINEUPGRADEBOXWND);
    }
    break;
  case WID_HOTKEYGUIDEWND:
    if (this->LookupWindow(WID_HOTKEYGUIDEWND) == nullptr) {
      window = new UIHotkeyGuideWnd();
      window->CreateWithSize(934, 498);
      window->Move((g_renderer->viewport.width - 934) / 2, (g_renderer->viewport.height - 498) / 2);
      this->AddRendered(window);
    } else {
      window = this->LookupWindow(WID_HOTKEYGUIDEWND);
    }
    break;
  case WID_VIDEOWND: {
    UIVideoWnd* video = static_cast<UIVideoWnd*>(this->LookupWindow(WID_VIDEOWND));
    if (video == nullptr) {
      video = new UIVideoWnd();
      video->CreateWithSize(g_renderer->viewport.width, g_renderer->viewport.height);
      video->Move(0, 0);
      this->AddRendered(video);
    }
    window = video;
    break;
  }
  case WID_MENUICONWND:
    if (this->LookupWindow(WID_MENUICONWND) == nullptr) {
      window = new UIMenuIconWnd();
      window->CreateWithSize(220, 197);
      window->Move(0, 225);
      this->AddRendered(window);
    } else {
      window = this->LookupWindow(WID_MENUICONWND);
    }
    break;
  case WID_SHOWWARPWND:
    if (this->LookupWindow(WID_SHOWWARPWND) == nullptr) {
      window = new UIShowWarpWnd();
      window->CreateWithSize(280, 120);
      window->Move(CenterOnViewportX(200), ScaleByScreenHeight(300));
      this->AddRendered(window);
    } else {
      window = this->LookupWindow(WID_SHOWWARPWND);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_TIPBOXWND:
    if (this->LookupWindow(WID_TIPBOXWND) == nullptr) {
      window = new UITipboxWnd();
      this->tipboxWnd = static_cast<UITipboxWnd*>(window);
      window->CreateWithSize(480, 365);
      window->Move(CenterOnViewportX(120), ScaleByScreenHeight(120));
      this->AddRendered(window);
    } else {
      window = this->LookupWindow(WID_TIPBOXWND);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_CASHSHOP_WND:
    if (this->LookupWindow(WID_CASHSHOP_WND) == nullptr) {
      window = new UICashShopWnd();
      this->cashShopWnd = static_cast<UICashShopWnd*>(window);
      window->CreateWithSize(723, 540);
      window->Move(static_cast<int>((g_renderer->viewport.width - 723) * 0.5), static_cast<int>((g_renderer->viewport.height - 540) * 0.5));
      window->SendMsg(nullptr, UM_SETINFO, 0, 0, 0, 0);
      this->AddRendered(window);
    } else {
      window = this->LookupWindow(WID_CASHSHOP_WND);
    }
    break;
  case WID_RENEWQUESTWND:
    this->RecordOpenWindow(WID_RENEWQUESTWND);
    window = this->LookupWindow(static_cast<WindowId>(id));
    if (window == nullptr) {
      window = new UIRenewQuestWnd();
      window->CreateWithSize(381, 466);
      window->Move((g_renderer->viewport.width - 381) / 2, (g_renderer->viewport.height - 466) / 2);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->questWndPlacement[0]), 0, 0, 0);
      g_snapMgr.Add(window);
    }
    window->Show(WINDOW_VISIBLE);
    this->CloseWindow(WID_NOTIFYQUESTWND);
    this->questWndVisible = 1;
    break;
  case WID_RENEWDETAILQUESTINFOWND:
    this->RecordOpenWindow(WID_RENEWQUESTWND);
    window = this->LookupWindow(static_cast<WindowId>(id));
    if (window == nullptr) {
      window = new UIRenewDetailQuestInfoWnd();
      window->CreateWithSize(342, 412);
      if (UIWindow* quest = this->LookupWindow(WID_RENEWQUESTWND)) {
        window->Move(WindowRight(quest), quest->geometry.y);
      } else {
        window->Move((g_renderer->viewport.width - 342) / 2, (g_renderer->viewport.height - 412) / 2);
      }
      this->AddRendered(window);
      g_snapMgr.Add(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_CHECKATTENDANCEWND:
    if (this->LookupWindow(WID_CHECKATTENDANCEWND) == nullptr) {
      window = new UICheckAttendanceWnd();
      window->CreateWithSize(488, 413);
      window->Move(static_cast<int>((g_renderer->viewport.width - 488) * 0.5), static_cast<int>((g_renderer->viewport.height - 413) * 0.5));
      this->AddRendered(window);
    } else {
      window = this->LookupWindow(WID_CHECKATTENDANCEWND);
    }
    break;
  case WID_BARTERMARKETWND:
    if (this->LookupWindow(WID_BARTERMARKETWND) == nullptr) {
      window = new UIBartermarketWnd();
      this->barterMarketWnd = static_cast<UIBartermarketWnd*>(window);
      window->CreateWithSize(280, 400);
      window->Move(0, 200);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemShopWndInfo.x), 0, 0, 0);
    } else {
      window = this->LookupWindow(WID_BARTERMARKETWND);
    }
    break;
  case WID_BARTERITEMPURCHASEWND:
    if (this->LookupWindow(WID_BARTERITEMPURCHASEWND) == nullptr) {
      window = new UIBarterItemPurchaseWnd();
      this->barterItemPurchaseWnd = static_cast<UIBarterItemPurchaseWnd*>(window);
      window->CreateWithSize(280, 120);
      window->Move(300, 200);
      this->AddRendered(window);
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->itemPurchaseWndInfo.x), 0, 0, 0);
    } else {
      window = this->LookupWindow(WID_BARTERITEMPURCHASEWND);
    }
    break;
  case WID_EXPANDEDBARTERMARKETWND:
    if (this->LookupWindow(WID_BANK_NEWWND)) {
      g_windowMgr.CloseWindow(WID_BANK_NEWWND);
      g_windowMgr.SendNotice(
        UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CLOSE_BANKING_FOR_EXPANDED_BARTERMARKET)), 255, 0, 0, 0
      );
    }
    if (this->LookupWindow(WID_EXPANDEDBARTERMARKETWND) == nullptr) {
      window = new UIExpandedBartermarketWnd();
      this->expandedBarterMarketWnd = static_cast<UIExpandedBartermarketWnd*>(window);
      window->CreateWithSize(366, 366);
      window->Move(200, 200);
      this->AddRendered(window);
    } else {
      window = this->LookupWindow(WID_EXPANDEDBARTERMARKETWND);
    }
    break;
  case WID_EXPANDEDBARTERITEMPURCHASEWND:
    if (this->LookupWindow(WID_BANK_NEWWND)) {
      break;
    }
    if (this->LookupWindow(WID_EXPANDEDBARTERITEMPURCHASEWND) == nullptr) {
      window = new UIExpandedBarterItemPurchaseWnd();
      this->expandedBarterItemPurchaseWnd = static_cast<UIExpandedBarterItemPurchaseWnd*>(window);
      window->CreateWithSize(366, 366);
      window->Move(586, 200);
      this->AddRendered(window);
    } else {
      window = this->LookupWindow(WID_EXPANDEDBARTERMARKETWND);
    }
    break;
  case WID_NOTEWND:
    if (this->LookupWindow(WID_NOTEWND) == nullptr) {
      window = new UINoteWnd();
      window->CreateWithSize(358, 275);
      if (UIWindow* shop = this->merchantShopMakeWnd) {
        window->Move(shop->geometry.width + shop->geometry.x + 5, shop->geometry.y);
      } else {
        window->Move(static_cast<int>((g_renderer->viewport.width - 358) * 0.5), static_cast<int>((g_renderer->viewport.height - 275) * 0.5));
      }
      window->SendMsg(nullptr, UM_SETINFO, MSI_CHARGE_FEE_HELP, 0, 0, 0);
      this->AddRendered(window);
    } else {
      window = this->LookupWindow(WID_NOTEWND);
    }
    break;
  case WID_ACCOUNTLIMITEDTOOLWND:
    window = this->LookupWindow(WID_ACCOUNTLIMITEDTOOLWND);
    if (window == nullptr) {
      window = new UIAccountLimitedToolWnd();
      window->CreateWithSize(390, 350);
      window->Move(g_renderer->viewport.centerX - window->geometry.width / 2, g_renderer->viewport.centerY - window->Height() / 2);
      window->Show(WINDOW_VISIBLE);
      this->AddRendered(window);
    }
    break;
  case WID_GRADEENCHANTWND: {
    const int x = static_cast<int>((g_renderer->viewport.width - 400) * 0.5f - 100.0f);
    const int y = static_cast<int>((g_renderer->viewport.height - 330) * 0.5f);
    this->EnsureWindow(WID_ITEMWND);
    if (this->itemWnd) {
      this->itemWnd->Move(x + 400, y - this->itemWnd->geometry.height + 330);
    }
    if (this->rodexInboxWnd) {
      this->CloseWindow(WID_RODEXCOMPOSEWND);
      this->CloseWindow(WID_RODEXCONTENTSWND);
      this->rodexInboxWnd->SendMsg(nullptr, UM_COMMAND, ID_CLOSE, 0, 0, 0);
      this->SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CLOSE_RODEX_FOR_GRADE_ENCHANT)), 255, 0, 0, 0);
    }
    if (this->bankNewWnd) {
      g_windowMgr.CloseWindow(WID_BANK_NEWWND);
      this->SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CLOSE_BANKING_FOR_GRADE_ENCHANT)), 255, 0, 0, 0);
    }
    if (this->LookupWindow(WID_GRADEENCHANTWND) == nullptr) {
      window = new UIGradeEnchantWnd();
      window->CreateWithSize(400, 330);
      window->Move(x, y);
      this->AddRendered(window);
    } else {
      window = this->LookupWindow(WID_GRADEENCHANTWND);
    }
    break;
  }
  case WID_CHANGEMATERIALWND:
    window = this->LookupWindow(WID_CHANGEMATERIALWND);
    if (window == nullptr) {
      window = new UIChangeMaterialWnd();
      window->CreateWithSize(500, 314);
      window->Move(static_cast<int>((g_renderer->viewport.width - 500) * 0.5), static_cast<int>((g_renderer->viewport.height - 314) * 0.5));
      window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      this->AddRendered(window);
      this->SetFocus(nullptr);
    }
    break;
  case WID_ADVENPARTYBOARDWND:
    window = this->advenPartyBoardWnd;
    if (window == nullptr) {
      window = new UIAdvenPartyBoardWnd();
      this->advenPartyBoardWnd = static_cast<UIAdvenPartyBoardWnd*>(window);
      window->CreateWithSize(480, 340);
      window->Move(g_renderer->viewport.centerX - window->geometry.width / 2, g_renderer->viewport.centerY - window->Height() / 2);
      this->AddRendered(window);
      this->advenPartyBoardWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->advenPartyBoardWndInfo.x), 0, 0, 0);
    }
    break;
  case WID_REGISTERPARTYWND:
    window = this->registerPartyWnd;
    if (window == nullptr) {
      window = new UIRegisterPartyWnd();
      this->registerPartyWnd = static_cast<UIRegisterPartyWnd*>(window);
      window->CreateWithSize(220, 215);
      window->Move(g_renderer->viewport.centerX + 240, g_renderer->viewport.centerY + 170);
      this->AddRendered(window);
      this->registerPartyWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->registerPartyWndInfo.x), 0, 0, 0);
    }
    break;
  case WID_REQUESTJOINPARTYWND:
    window = this->requestJoinPartyWnd;
    if (window == nullptr) {
      window = new UIRequestJoinPartyWnd();
      this->requestJoinPartyWnd = static_cast<UIRequestJoinPartyWnd*>(window);
      window->CreateWithSize(220, 160);
      window->Move(g_renderer->viewport.centerX - window->geometry.width / 2, g_renderer->viewport.centerY - window->Height() / 2);
      this->AddRendered(window);
    }
    break;
  case WID_APPLYFORPARTYWND:
    window = this->applyForPartyWnd;
    if (window == nullptr) {
      window = new UIApplyForPartyWnd();
      this->applyForPartyWnd = static_cast<UIApplyForPartyWnd*>(window);
      window->CreateWithSize(220, 190);
      window->Move(g_renderer->viewport.centerX + 240, g_renderer->viewport.centerY - 170);
      this->AddRendered(window);
      this->applyForPartyWnd->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->applyForPartyWndInfo.x), 0, 0, 0);
    }
    break;
  case WID_REPUTEWND:
    window = this->LookupWindow(WID_REPUTEWND);
    if (window == nullptr) {
      window = new UIReputeWnd();
      window->CreateWithSize(640, 450);
      window->Move(static_cast<int>((g_renderer->viewport.width - 640u) * 0.5), static_cast<int>((g_renderer->viewport.height - 450u) * 0.5));
      this->AddRendered(window);
    }
    break;
  case WID_ITEMREFORMWND:
    window = this->LookupWindow(WID_ITEMREFORMWND);
    if (window == nullptr) {
      window = new UIItemReformWnd();
      window->CreateWithSize(440, 260);
      window->Move(static_cast<int>((g_renderer->viewport.width - 440u) * 0.5), static_cast<int>((g_renderer->viewport.height - 260u) * 0.5));
      this->AddRendered(window);
    }
    break;
  case WID_BALLOONOPENBTN:
    window = this->LookupWindow(WID_BALLOONOPENBTN);
    if (window == nullptr) {
      window = new UIBalloonOpenBtn();
      window->CreateWithSize(18, 18);
      window->Move(g_renderer->viewport.width - 200, static_cast<int>(g_renderer->viewport.height * 0.5));
      this->AddRendered(window);
    }
    break;
  case WID_MACROBLACKLISTCHECKWND:
    window = this->macroBlackListCheckWnd;
    if (window == nullptr) {
      window = new UIMacroBlackListCheckWnd();
      this->macroBlackListCheckWnd = static_cast<UIMacroBlackListCheckWnd*>(window);
      window->CreateWithSize(540, 365);
      window->Move((g_renderer->viewport.width - 540) / 2, (g_renderer->viewport.height - 365) / 2);
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_RUNESYSTEMWND:
    window = this->LookupWindow(WID_RUNESYSTEMWND);
    if (window == nullptr) {
      g_runeSystemMgr->SendRequest(ID_CZ_RUNE_REQ_TAG_INFO, nullptr, -1);
      if (this->rodexInboxWnd) {
        this->CloseWindow(WID_RODEXCOMPOSEWND);
        this->CloseWindow(WID_RODEXCONTENTSWND);
        this->rodexInboxWnd->SendMsg(nullptr, UM_COMMAND, ID_CLOSE, 0, 0, 0);
        this->SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_CLOSE_RODEX)), 255, 0, 0, 0);
      }
      if (this->bankNewWnd) {
        g_windowMgr.CloseWindow(WID_BANK_NEWWND);
        this->SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_RUNESYSTEM_CLOSE_BANKING)), 255, 0, 0, 0);
      }
      window = new UIRuneSystemWnd();
      window->CreateWithSize(910, 539);
      window->Move(
        static_cast<int>((g_renderer->viewport.width - window->geometry.width) * 0.5), static_cast<int>((g_renderer->viewport.height - window->Height()) * 0.5)
      );
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    break;
  case WID_RUNESYSTEM_DECOMRESULTWND:
    window = this->LookupWindow(WID_RUNESYSTEM_DECOMRESULTWND);
    if (window == nullptr) {
      window = new UIRuneSystem_DecomResultWnd();
      window->CreateWithSize(240, 180);
      if (UIWindow* runeSystem = this->LookupWindow(WID_RUNESYSTEMWND)) {
        window->Move(runeSystem->geometry.x + 478, runeSystem->geometry.y + 129);
      }
      this->AddRendered(window);
    }
    window->Show(WINDOW_VISIBLE);
    this->Promote(window);
    break;
  case WID_DEBUFFREMOVEWND:
    if (this->LookupWindow(WID_DEBUFFREMOVEWND) == nullptr) {
      window = new UIDebuffRemoveWnd();
      window->CreateWithSize(180, 47);
      window->Move(static_cast<int>((g_renderer->viewport.width - 180) * 0.5), static_cast<int>((g_renderer->viewport.height - 47) * 0.5));
      this->AddRendered(window);
    }
    break;
  default:
    CUIRegisterMgr* registry = Singleton<CUIRegisterMgr>::GetInstance();
    const WindowId registeredId = static_cast<WindowId>(id);
    if (registry->IsRegistered(registeredId)) {
      window = this->LookupWindow(registeredId);
      if (window == nullptr) {
        window = Singleton<CUIRegisterMgr>::GetInstance()->Create(id);
        if (window == nullptr) {
          break;
        }
        this->AddRendered(window);
      }
    }
    break;
  }

  if (window) {
    window->SetId(id);
    this->windows[(WindowId&)id] = window;
    UIWindow* root = window;
    while (window && root->parent) {
      root = root->parent;
    }
    this->keyboardCommandRootWnd = root;
  }

  bool notify = false;
  auto transientEntry = std::find(this->rendered.begin(), this->rendered.end(), this->privateAirplaneWnd);
  if (this->rendered.end() != transientEntry) {
    this->rendered.erase(transientEntry);
    this->rendered.push_back(this->privateAirplaneWnd);
    notify = true;
  }

  auto topEntry = std::find_if(this->rendered.begin(), this->rendered.end(), [](const UIWindow* entry) {
    return entry->geometry.id == ID_PAY_CONFIRM_WND;
  });
  if (this->rendered.end() != topEntry) {
    UIWindow* top = *topEntry;
    this->rendered.erase(topEntry);
    this->rendered.push_back(top);
    notify = true;
  }

  if (notify) {
    this->NotifyAcceptWindow(id);
  }
  return window;
}

// OFFSET: 0x00AA25C0
// FUNCTION: fn_48730
void UIWindowMgr::NotifyAcceptWindow(int id) {
  switch (id) {
  case WID_JOINGUILDACCEPTWND:
    this->SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOTIFY_JOIN_GUILD_ACCEPT_WND)), 0xFFFF00, 0, 0, 0);
    break;
  case WID_ALLYGUILDACCEPTWND:
    this->SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOTIFY_ALLY_GUILD_ACCEPT_WND)), 0xFFFF00, 0, 0, 0);
    break;
  case WID_JOINFRIENDACCEPTWND:
    this->SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOTIFY_JOIN_FRIEND_ACCEPT_WND)), 0xFFFF00, 0, 0, 0);
    break;
  case WID_JOINPARTYACCEPTWND:
    this->SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOTIFY_JOIN_PARTY_ACCEPT_WND)), 0xFFFF00, 0, 0, 0);
    break;
  case WID_EXCHANGEACCEPTWND:
    this->SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NOTIFY_EXCHANGE_ACCEPT_WND)), 0xFFFF00, 0, 0, 0);
    break;
  }
}

// OFFSET: 0x00A8BA50
// FUNCTION: fn_51151
void UIWindowMgr::SendCancel() {
  if (this->focusWindow) {
    this->focusWindow->SendMsg(nullptr, UM_CANCELPUSH, 0, 0, 0, 0);
    return;
  }

  if (this->HasModalWindow()) {
    this->TopModalWindow()->SendMsg(nullptr, UM_CANCELPUSH, 0, 0, 0, 0);
    return;
  }

  for (std::list<UIWindow*>::iterator it = this->rendered.begin(); it != this->rendered.end(); ++it) {
    if ((*it)->IsFrameWnd()) {
      (*it)->SendMsg(nullptr, UM_CANCELPUSH, 0, 0, 0, 0);
    }
  }
}

// OFFSET: 0x00A8F670
// FUNCTION: fn_51152
void UIWindowMgr::CloseLayoutWindow(WindowId id) {
  if (UIWindow* found = this->LookupWindow(id)) {
    switch (id) {
    case WID_HOTKEYWND:
      this->RetireWindow(this->hotkeyWnd);
      this->hotkeyWnd = nullptr;
      break;
    case WID_SEARCH_STORE_INFO:
      this->RetireWindow(found);
      g_session.ClearStoreSearchResults();
      break;
    case WID_JOINTO_BATTLEFIELDWND:
    case WID_RELOADLUASCRIPTWND:
    case WID_QUIKSLOTWND:
    case WID_BATTLEFIELD_DESCRIBEWND:
    case WID_BATTLEFIELD_STATUSWND:
    case WID_BATTLEFIELD_HELPWND:
    case WID_UNKNOWN_171:
    case WID_SHOWINFO_TESTLAYER:
    case WID_EXMACRO_SETUPWND:
      this->RetireWindow(found);
      break;
    }
  }
}

// OFFSET: 0x00AA8110
// FUNCTION: fn_17241
void UIWindowMgr::CloseWindowFromReplay(int id) {
  if (id != 251) {
    this->CloseWindow(id);
  }
}

// OFFSET: 0x00AA8A90
// FUNCTION: fn_17246
void UIWindowMgr::RecordOpenWindow(int argument) {
  if (Replay::Instance().state == REPLAY_STATE_RECORDING &&
      Replay::Instance().header.options.Get(ReplayRecordOption::Item) &&
      Replay::Instance().header.options.Get(ReplayRecordOption::BasicInfo) &&
      Replay::Instance().header.options.Get(ReplayRecordOption::Status)) {
#pragma pack(push, 1)
    struct {
      std::uint32_t header;
      std::uint16_t length;
      std::uint32_t value;
    } packet;
#pragma pack(pop)
    static_assert(sizeof(packet) == 10);
    packet.header = ReplayUiRecordHeader(REPLAY_UI_OPEN_WINDOW);
    packet.length = 10;
    packet.value = static_cast<std::uint32_t>(argument);
    Replay::Instance().Record(packet.length, &packet, REPLAY_PACKET_TIME_CURRENT, 0);
  }
}

// OFFSET: 0x00AA8F30
// FUNCTION: fn_17250
void UIWindowMgr::ClearPreviousMouseWnd() {
  this->previousMouseWnd = nullptr;
}

// OFFSET: 0x00AA8F40
// FUNCTION: fn_17251
void UIWindowMgr::Nullsub370() {
}

// OFFSET: 0x00A91200
// FUNCTION: fn_17157
int UIWindowMgr::GetHotkeyBehavior() {
  int behavior = -1;
  const std::int64_t mode = g_session.m_options.Get(SESSION_OPTION_SHORTCUT_BANK);
  g_session.m_hotkeyScript->Call("GetBehaviorOfHotKey2", "ddd>d", static_cast<int>(mode), this->keyCode, this->modifierKey, &behavior);
  if (behavior != -1) {
    return behavior;
  }

  if (this->modifierKey == VK_SHIFT && !g_windowMgr.inputSuggestionsEnabled) {
    UIWindow* parent = this->focusWindow ? this->focusWindow->parent : nullptr;
    if (!parent || parent == this->chatWnd || parent->geometry.visible == 0) {
      const int count = g_session.HotkeyCount(0);
      for (int index = 0; index < count; ++index) {
        const HotkeyInfo hotkey = g_session.GetHotkeyInfo(0, index);
        if (hotkey.key1 == this->keyCode && g_session.m_shortcutSlots[index].enabled != 0) {
          return index;
        }
      }
    }
  }

  return -1;
}

// OFFSET: 0x00A914A0
// FUNCTION: fn_17161
void UIWindowMgr::FindSnapOffset(UIWindow* window, int& dx, int& dy, int groupMember) {
  bool needsHorizontalSnap = true, needsVerticalSnap = true;
  dx = 0;
  dy = 0;
  int screenSnapX = 0, screenSnapY = 0;
  SnapRectangle moving;
  moving.Set(window->geometry.x, window->geometry.y, window->geometry.width, window->geometry.height);
  SnapRectangle screen;
  screen.Set(0, 0, this->screenWidth, this->screenHeight);
  screen.ReverseEdges();
  screen.Snap(moving, screenSnapX, screenSnapY);

  if (screenSnapX != 0) {
    needsHorizontalSnap = false;
    dx = screenSnapX;
  }

  if (screenSnapY != 0) {
    needsVerticalSnap = false;
    dy = screenSnapY;
  }

  if (!needsHorizontalSnap && !needsVerticalSnap) {
    return;
  }

  int neighborSnapX = 0, neighborSnapY = 0;
  const bool root = g_snapMgr.IsRoot(window);

  for (auto it = this->snapRectangles.begin(); it != this->snapRectangles.end(); ++it) {
    SnapRectangle& rectangle = it->second;
    const bool connected = g_snapMgr.Connected(window, it->first);
    const bool otherRoot = g_snapMgr.IsRoot(it->first);
    UIWindow* const other = it->first;
    const bool otherConnected = g_snapMgr.ConnectedToRoot(other);

    const bool skip = groupMember != 0 ? window == other || otherRoot || connected || otherConnected
                                       : window == other || (root && (otherConnected || connected));
    if (skip) {
      continue;
    }

    rectangle.Snap(moving, neighborSnapX, neighborSnapY);
    if (neighborSnapX != 0 && needsHorizontalSnap) {
      needsHorizontalSnap = false;
      dx = neighborSnapX;
    }

    if (neighborSnapY != 0 && needsVerticalSnap) {
      needsVerticalSnap = false;
      dy = neighborSnapY;
    }

    if (!needsHorizontalSnap && !needsVerticalSnap) {
      return;
    }
  }
}

// OFFSET: 0x00A91990
// FUNCTION: fn_17167
CWebBrowser* UIWindowMgr::FindBrowser(HWND window) {
  const auto found = this->browsers.find(window);
  return found != this->browsers.end() ? found->second : nullptr;
}

// OFFSET: 0x00A8F860
// FUNCTION: fn_17146
void UIWindowMgr::RemoveBrowser(HWND window) {
  const auto found = this->browsers.find(window);
  if (found != this->browsers.end()) {
    CWebBrowser* browser = found->second;
    if (browser && browser == this->sharedBrowser) {
      this->sharedBrowser = nullptr;
    }

    delete browser;

    this->browsers.erase(found);
    return;
  }

  if (window == this->sharedBrowser->host) {
    delete this->sharedBrowser;
    this->sharedBrowser = nullptr;
  }
}

// OFFSET: 0x00A8C960
// FUNCTION: fn_17138
CWebBrowser* UIWindowMgr::EnsureSharedBrowser(int width, int height) {
  if (!this->sharedBrowser) {
    this->sharedBrowser = new CWebBrowser();
    if (this->sharedBrowser && this->sharedBrowser->Create(hWnd, g_instance, width, height)) {
      CWebBrowser* browser = this->sharedBrowser;
      this->browsers.insert(std::pair<HWND, CWebBrowser*>(browser->host, browser));
    }
  }

  return this->sharedBrowser;
}

// OFFSET: 0x00A954C0
// FUNCTION: fn_52347
bool UIWindowMgr::AddBrowser(HWND window, CWebBrowser* browser) {
  if (this->FindBrowser(window)) {
    return false;
  }
  if (!browser) {
    return false;
  }

  this->browsers.insert(std::make_pair(window, browser));
  return true;
}

// INLINED
static void PushRendered(UIWindowMgr* manager, UIWindow* window) {
  manager->rendered.push_back(window);
}

// OFFSET: 0x00AA1350
// FUNCTION: fn_17208
UIWindow* UIWindowMgr::CreateLayoutWindow(int id) {
  int width = 0;
  int height = 0;
  int x = 0;
  int y = 0;
  if (!g_session.m_hotkeyScript->Call("GetWindowInfo", "d>dddd", id, &width, &height, &x, &y)) {
    return nullptr;
  }

  x = g_renderer->viewport.width * x / 1024;
  y = g_renderer->viewport.height * y / 768;

  UIWindow* window = this->LookupWindow(static_cast<WindowId>(id));
  std::string yKey;
  std::string xKey;
  if (window == nullptr) {
    switch (id) {
    case WID_HOTKEYWND:
      window = this->hotkeyWnd = new UIHotKeyWnd();
      break;
    case WID_JOINTO_BATTLEFIELDWND:
      window = new UIEntryQueueWnd();
      break;
    case WID_ENTRYQUEUESTANDBYWND:
      window = new UIEntryQueueStandByWnd();
      break;
    case WID_QUIKSLOTWND:
      window = new UIQuickSlotWnd();
      break;
    case WID_SEARCH_STORE_INFO:
      window = new UISerachStoreInfoWnd();
      g_session.m_searchStoreInfoCreated = true;
      break;
    }

    int savedX;
    int savedY;
    auto saved = this->savedRectangles.find(int{id});
    if (saved != this->savedRectangles.end() && saved->second != nullptr) {
      savedX = saved->second->x;
      savedY = saved->second->y;
    } else {
      savedX = g_session.GetOptionInteger(xKey.c_str(), x);
      savedY = g_session.GetOptionInteger(yKey.c_str(), y);
    }

    window->SetId(id);
    window->CreateWithSize(width, height);
    if (savedX >= 0 && savedX <= g_renderer->viewport.width - window->geometry.width && savedY >= 0 &&
        savedY <= g_renderer->viewport.height - window->geometry.height) {
      x = savedX;
      y = savedY;
    }

    window->Move(x, y);
    PushRendered(this, window);
    if (id == WID_QUIKSLOTWND) {
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->quickSlotWndInfo), 0, 0, 0);
    } else if (id == WID_JOINTO_BATTLEFIELDWND) {
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->entryQueueWndInfo), 0, 0, 0);
    } else if (id == WID_GUILDHELPERWND) {
      window->SendMsg(nullptr, UM_SETINFO, reinterpret_cast<std::intptr_t>(&this->guildHelperWndInfo), 0, 0, 0);
    }
  }

  return window;
}

// OFFSET: 0x00A91920
// FUNCTION: fn_51904
SavedWindowRectangle* UIWindowMgr::FindSavedRectangle(int id) {
  const auto found = this->savedRectangles.find(id);
  return found != this->savedRectangles.end() ? found->second : nullptr;
}

#include "UI/Dialogs/UIMessageBoxAutoreturn.h"
#include "Client/Application/ApplicationWindow.h"
#include "Contents/Items/ItemType.h"
#include "UI/Shortcuts/ShortcutDropPredicates.h"
#include "UI/Shortcuts/UIQuickSlotWnd.h"
#include "UI/Buttons/ButtonState.h"
template std::list<CooldownState>::iterator std::find_if<std::list<CooldownState>::iterator, SlotMatches>(std::list<CooldownState>::iterator, std::list<CooldownState>::iterator, SlotMatches);

namespace {
  // INLINED
  inline std::list<ShortcutCooldownRecord>::iterator FindCooldownRecord(std::list<ShortcutCooldownRecord>& records, const int& id) {
    if (!g_session.IsHomunculusSkill(id) && !g_session.IsMercenaryOrElementalSkill(id)) {
      return std::find_if(records.begin(), records.end(), [&](const ShortcutCooldownRecord& entry) { return entry.id == id; });
    }

    const int group = 9999;
    return std::find_if(records.begin(), records.end(), [&](const ShortcutCooldownRecord& entry) { return entry.id == group; });
  }
}

// OFFSET: 0x0091C4D0
// FUNCTION: fn_12614
int UIQuickSlotWnd::SlotX(int slot) {
  for (int index = 0, value = 5; value < 63; ++index, value += 29) {
    if (index == slot) {
      return value;
    }
  }

  return -1;
}

// OFFSET: 0x00917640
// FUNCTION: fn_12589
void UIShortCutWnd::DragAndDrop(int x, int y, std::intptr_t argument) {
  UIWindow& window = *this;
  const ModeDragState& value = *reinterpret_cast<const ModeDragState*>(argument);
  const std::int64_t bank = g_session.m_options.Get(SESSION_OPTION_SHORTCUT_BANK);

  if (value.skill != 0) {
    const std::string copiedName = value.skillName;
    const std::uint32_t id = value.id;
    const int column = this->HitTestSlot(x, y);
    const int target = 9 * g_session.m_hotkeyPage + column;

    if (column != -1) {
      if (target != value.slot) {
        CSkillInfo skill = g_session.LookupSkill(id);
        const int index = 9 * g_session.m_hotkeyPage + column;
        if (skill.level == 0 && skill.available == 0) {
          g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
          return;
        }

        if (this->m_grid.rows <= g_session.m_hotkeyPage) {
          if (g_modeMgr.currentMode) {
            g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
          }

          return;
        }

        g_session.AssignShortcut(1, skill.id, value.skillLevel, index, static_cast<int>(bank));

        if (value.slot != index) {
          [&](std::list<ShortcutCooldownRecord>& cooldowns, int slot) {

            for (std::list<ShortcutCooldownRecord>::iterator record = cooldowns.begin(); record != cooldowns.end(); ++record) {
              for (std::list<CooldownState>::iterator state = record->main.begin(), stop = record->main.end(); state != stop; ++state) {
                if (state->slot == slot) {
                  record->main.erase(state);
                  return;
                }
              }
            }
          }(g_session.m_skillCooldowns, index);
        }

        std::list<ShortcutCooldownRecord>& records = g_session.m_skillCooldowns;
        std::list<ShortcutCooldownRecord>::iterator record;
        if (!g_session.IsHomunculusSkill(skill.id) && !g_session.IsMercenaryOrElementalSkill(skill.id)) {
          record = std::find_if(records.begin(), records.end(), CooldownIdMatches{skill.id});
        } else {
          record = std::find_if(records.begin(), records.end(), [](const ShortcutCooldownRecord& entry) { return entry.id == 9999; });
        }

        if (record != records.end() && record->end > timeGetTime()) {
          const auto previous = std::find_if(record->main.begin(), record->main.end(), SlotMatches{value.slot});
          const int targetX = 29 * column + 16;
          const int targetY = 33 * g_session.m_hotkeyPage + 4;

          if (previous != record->main.end()) {
            if (previous->y == targetY) {
              previous->slot = index;
              previous->x = targetX;
            } else {
              record->main.push_back(CooldownState(index, targetX, targetY, record->duration, record->end - record->duration, 0, 0));
            }
          } else {
            record->main.push_back(CooldownState(index, targetX, targetY, record->duration, record->end - record->duration, 0, 0));
          }
        }

        window.SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
        window.Invalidate();
      }
    } else if (value.slot != -1) {
      CSkillInfo skill = g_session.LookupSkill(id);
      std::list<ShortcutCooldownRecord>& records = g_session.m_skillCooldowns;
      std::list<ShortcutCooldownRecord>::iterator record;
      if (!g_session.IsHomunculusSkill(skill.id) && !g_session.IsMercenaryOrElementalSkill(skill.id)) {
        record = std::find_if(records.begin(), records.end(), CooldownIdMatches{skill.id});
      } else {
        record = std::find(records.begin(), records.end(), 9999);
      }

      if (record != records.end()) {
        const auto previous = std::find_if(record->main.begin(), record->main.end(), SlotMatches{value.slot});
        if (previous != record->main.end()) {
          record->main.erase(previous);
        }
      }

      g_session.AssignShortcut(1, 0, 0, value.slot, static_cast<int>(bank));
      window.SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      window.Invalidate();
    }
  } else {
    if (value.source == DRAG_ITEM_STORAGE) {
      g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      return;
    }
    if (value.source == DRAG_ITEM_MERCHANT_INVENTORY) {
      g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      return;
    }

    ITEM_INFO item = g_session.LookupClientItemByIdentity(value.id);
    if (item.itemIndex <= 0 || item.identified == 0) {
      g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
      return;
    }

    const auto itemType = item.itemType;
    switch (itemType) {
    case TYPE_EVENT:
    case TYPE_ARROW:
    case TYPE_AMMO:
    case TYPE_THROWWEAPON:
    case TYPE_CANNONBALL: {
      const int column = this->HitTestSlot(x, y);
      if (column != -1) {
        const int index = 9 * g_session.m_hotkeyPage + column;
        if (9 * this->m_grid.rows <= index) {
          if (g_session.ItemSlotActive()) {
            g_session.AssignItemShortcut(static_cast<std::uint32_t>(item.GetItemId()), column);
            window.SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
            window.Invalidate();
          }

          if (g_modeMgr.currentMode) {
            g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
          }

          return;
        }
      }
    }
    }

    switch (itemType) {
    case TYPE_ARMOR:
    case TYPE_WEAPON:
    case TYPE_BOW:
    case TYPE_BOTHHAND:
    case TYPE_ARMORTM:
    case TYPE_ARMORTB:
    case TYPE_ARMORMB:
    case TYPE_ARMORTMB:
    case TYPE_GUN:
      if (item.location == 0) {
        break;
      }
    case TYPE_HEAL:
    case TYPE_SCHANGE:
    case TYPE_SPECIAL:
    case TYPE_ARROW:
    case TYPE_AMMO:
    case TYPE_THROWWEAPON:
    case TYPE_CANNONBALL: {
      const int column = this->HitTestSlot(x, y);
      if (column != -1) {
        const int index = 9 * g_session.m_hotkeyPage + column;
        if (this->m_grid.rows <= g_session.m_hotkeyPage) {
          if (g_modeMgr.currentMode) {
            g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
          }

          return;
        }

        const std::uint32_t itemId = item.GetItemId();
        g_session.AssignShortcut(0, itemId, 0, index, static_cast<int>(bank));
        if (value.slot != index) {
          [&](std::list<ShortcutCooldownRecord>& cooldowns, int slot) {

            for (std::list<ShortcutCooldownRecord>::iterator record = cooldowns.begin(); record != cooldowns.end(); ++record) {
              for (std::list<CooldownState>::iterator state = record->main.begin(), stop = record->main.end(); state != stop; ++state) {
                if (state->slot == slot) {
                  record->main.erase(state);
                  return;
                }
              }
            }
          }(g_session.m_skillCooldowns, index);
        }

        window.SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
        window.Invalidate();
      }

      break;
    }
    }
  }

  g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
}

// OFFSET: 0x00917100
// FUNCTION: fn_12588
void UIQuickSlotWnd::DragAndDrop(int x, int y, std::intptr_t dragState) {
  const ModeDragState& value = *reinterpret_cast<const ModeDragState*>(dragState);
  std::list<ShortcutCooldownRecord>& records = g_session.m_skillCooldowns;

  if (value.skill != 0) {
    const std::string copiedName = value.skillName;
    const int slot = this->SlotAt(x, y);
    if (slot != -1) {
      CSkillInfo skill = g_session.LookupSkill(value.id);
      if (skill.level != 0 && skill.available != 0) {
        g_session.SetHotkeyEntry(1, skill.id, value.skillLevel, slot);
        [&](std::list<ShortcutCooldownRecord>& cooldowns, const ModeDragState& value, int slot) {

          for (std::list<ShortcutCooldownRecord>::iterator record = cooldowns.begin(); record != cooldowns.end(); ++record) {
            if (value.slot == slot) {
              continue;
            }

            for (std::list<CooldownState>::iterator state = record->alternate.begin(), stop = record->alternate.end(); state != stop; ++state) {
              if (state->slot == slot) {
                record->alternate.erase(state);
                return;
              }
            }
          }
        }(g_session.m_skillCooldowns, value, slot);

        const std::list<ShortcutCooldownRecord>::iterator record = FindCooldownRecord(records, skill.id);
        if (record != records.end() && record->end > timeGetTime()) {
          const std::list<CooldownState>::iterator previous = std::find_if(record->alternate.begin(), record->alternate.end(), SlotMatches{value.slot});
          if (previous != record->alternate.end()) {
            const int slotX = this->SlotX(slot);
            previous->slot = slot;
            previous->x = slotX;
          } else {
            for (std::list<CooldownState>::iterator state = record->alternate.begin(); state != record->alternate.end(); ++state) {
              if (state->x == this->SlotX(slot)) {
                record->alternate.erase(state);
                break;
              }
            }
          }
        }

        this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
        this->Invalidate();
      }
    } else if (value.slot != -1) {
      CSkillInfo skill = g_session.LookupSkill(value.id);
      std::list<ShortcutCooldownRecord>::iterator record;
      if (!g_session.IsHomunculusSkill(skill.id) && !g_session.IsMercenaryOrElementalSkill(skill.id)) {
        record = std::find_if(records.begin(), records.end(), CooldownIdMatches{skill.id});
      } else {
        record = std::find_if(records.begin(), records.end(), [](const ShortcutCooldownRecord& entry) { return entry.id == 9999; });
      }
      if (record != records.end()) {
        std::list<CooldownState>& states = record->alternate;
        const std::list<CooldownState>::iterator previous = std::find_if(states.begin(), states.end(), SlotMatches{value.slot});
        if (previous != states.end()) {
          states.erase(previous);
        }
      }

      g_session.SetHotkeyEntry(1, 0, 0, value.slot);
      this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
      this->Invalidate();
    }
  } else if (value.source != DRAG_ITEM_STORAGE && value.source != DRAG_ITEM_MERCHANT_INVENTORY) {
    ITEM_INFO item = g_session.LookupClientItemByIdentity(value.id);
    if (item.itemIndex > 0 && item.identified != 0) {
      switch (item.itemType) {
      case TYPE_ARMOR:
      case TYPE_WEAPON:
      case TYPE_BOW:
      case TYPE_BOTHHAND:
      case TYPE_ARMORTM:
      case TYPE_ARMORTB:
      case TYPE_ARMORMB:
      case TYPE_ARMORTMB:
      case TYPE_GUN:
        if (item.location == 0) {
          break;
        }
      case TYPE_HEAL:
      case TYPE_SCHANGE:
      case TYPE_SPECIAL:
      case TYPE_ARROW:
      case TYPE_AMMO:
      case TYPE_THROWWEAPON:
      case TYPE_CANNONBALL: {
        const int slot = this->SlotAt(x, y);
        if (slot != -1) {
          dragState = item.GetItemId();
          g_session.SetHotkeyEntry(0, dragState, 0, slot);
          [&](std::list<ShortcutCooldownRecord>& cooldowns, const ModeDragState& value, int slot) {

            for (std::list<ShortcutCooldownRecord>::iterator record = cooldowns.begin(); record != cooldowns.end(); ++record) {
              if (value.slot == slot) {
                continue;
              }

              for (std::list<CooldownState>::iterator state = record->alternate.begin(), stop = record->alternate.end(); state != stop; ++state) {
                if (state->slot == slot) {
                  record->alternate.erase(state);
                  return;
                }
              }
            }
          }(g_session.m_skillCooldowns, value, slot);
          this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
          this->Invalidate();
        }

        break;
      }
      }
    }
  }

  g_modeMgr.currentMode->SendMsg(MM_CANCEL_DRAG, 0, 0, 0, 0);
}

// OFFSET: 0x0092A190
// FUNCTION: fn_12654
void UIShortCutWnd::OnCreate(int, int) {
  UIBitmapButton* closeButton = this->AddCloseButton("F12", 0);
  closeButton->Move(this->geometry.width - 10, 0);

  std::memset(this->m_slots, 0, sizeof(this->m_slots));

  this->m_bank = new (std::nothrow) UICheckBox();
  this->m_bank->CreateWithSize(10, 26);
  this->m_bank->SetImages(
    "유저인터페이스\\shortcut_2_bts.bmp",
    "유저인터페이스\\shortcut_1_bts.bmp", ""
  );
  this->m_bank->SetId(ID_CHANGE_SKILLBAR);
  this->m_bank->Move(3, 4);
  this->m_bank->SetChecked(static_cast<int>(g_session.m_options.Get(SESSION_OPTION_SHORTCUT_BANK)));
  this->m_bank->SetTooltip(LookupMessage(MSI_CHANGE_SKILLBER));
  this->AddChild(this->m_bank);

  this->m_decrease = new UIBitmapButton();
  this->m_decrease->SetBitmap("유저인터페이스\\Shortcut\\btn_minus_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_decrease->SetBitmap("유저인터페이스\\Shortcut\\btn_minus_over.bmp", BUTTON_STATE_HOVER, 0);
  this->m_decrease->SetBitmap("유저인터페이스\\Shortcut\\btn_minus_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_decrease->CreateWithSize(this->m_decrease->BitmapWidth(), this->m_decrease->BitmapHeight());
  this->m_decrease->SetId(ID_MINUS);
  UIBitmapButton* decreaseButton = this->m_decrease;
  decreaseButton->SetDisabled(0);
  decreaseButton->Invalidate();
  this->m_decrease->Move(276, 0);
  this->m_decrease->Enable(0);
  this->AddChild(this->m_decrease);

  this->m_increase = new UIBitmapButton();
  this->m_increase->SetBitmap("유저인터페이스\\Shortcut\\btn_plus_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_increase->SetBitmap("유저인터페이스\\Shortcut\\btn_plus_over.bmp", BUTTON_STATE_HOVER, 0);
  this->m_increase->SetBitmap("유저인터페이스\\Shortcut\\btn_plus_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_increase->SetBitmap("유저인터페이스\\Shortcut\\btn_plus_disable.bmp", BUTTON_STATE_DISABLED, 0);
  this->m_increase->CreateWithSize(this->m_increase->BitmapWidth(), this->m_increase->BitmapHeight());
  this->m_increase->SetId(ID_PLUS);
  UIBitmapButton* increaseButton = this->m_increase;
  increaseButton->SetDisabled(0);
  increaseButton->Invalidate();
  this->m_increase->Move(276, 19);
  this->m_increase->Enable(1);
  this->AddChild(this->m_increase);

  std::fill_n(this->m_itemSlots, 9, nullptr);

  this->m_showItems = new UIBitmapButton();
  this->m_showItems->SetBitmap("유저인터페이스\\Shortcut\\btn_open_itemslot_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_showItems->SetBitmap("유저인터페이스\\Shortcut\\btn_open_itemslot_normal.bmp", BUTTON_STATE_HOVER, 0);
  this->m_showItems->SetBitmap("유저인터페이스\\Shortcut\\btn_open_itemslot_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_showItems->CreateWithSize(this->m_showItems->BitmapWidth(), this->m_showItems->BitmapHeight());
  this->m_showItems->SetId(ID_SHOW_ITEM_SLOTS);
  UIBitmapButton* showItemsButton = this->m_showItems;
  showItemsButton->SetDisabled(1);
  showItemsButton->Invalidate();
  this->m_showItems->Move(247, 33);
  this->m_showItems->Enable(0);
  this->AddChild(this->m_showItems);

  this->m_hideItems = new UIBitmapButton();
  this->m_hideItems->SetBitmap("유저인터페이스\\Shortcut\\btn_close_itemslot_normal.bmp", BUTTON_STATE_NORMAL, 0);
  this->m_hideItems->SetBitmap("유저인터페이스\\Shortcut\\btn_close_itemslot_normal.bmp", BUTTON_STATE_HOVER, 0);
  this->m_hideItems->SetBitmap("유저인터페이스\\Shortcut\\btn_close_itemslot_press.bmp", BUTTON_STATE_PRESSED, 0);
  this->m_hideItems->CreateWithSize(this->m_hideItems->BitmapWidth(), this->m_hideItems->BitmapHeight());
  this->m_hideItems->SetId(ID_HIDE_ITEM_SLOTS);
  UIBitmapButton* hideItemsButton = this->m_hideItems;
  hideItemsButton->SetDisabled(0);
  hideItemsButton->Invalidate();
  this->m_hideItems->Move(247, 33);
  this->m_hideItems->Enable(1);
  this->AddChild(this->m_hideItems);

  this->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
}

// OFFSET: 0x00930610
// FUNCTION: fn_12686
void UIQuickSlotWnd::OnLBtnDblClk(int x, int y) {
  if (static_cast<int>(g_session.m_options.Get(SESSION_OPTION_ACTORINIT_PENDING)) > 0) {
    return;
  }

  const int slot = this->SlotAt(x, y);
  if (slot == -1) {
    return;
  }

  AutomaticSkills& automatic = g_session.m_automaticSkills;
  if (this->m_entries[slot].skill && automatic.Contains(static_cast<std::uint16_t>(this->m_entries[slot].id))) {
    const int option = automatic.CancelOption(static_cast<std::uint16_t>(this->m_entries[slot].id));
    g_session.SetOption(option, 1);
  } else {
    automatic.DisableAll();
  }

  this->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, slot, 0, 0, 0);
}

namespace {
// INLINED
inline int SessionOption(int id) {
  const auto entry = g_session.m_options.Values().find(static_cast<int>(id));
  const std::int64_t value = entry == g_session.m_options.Values().end() ? 0 : entry->second;
  return static_cast<int>(value);
}
}

// OFFSET: 0x009B2590
// FUNCTION: fn_13816
void UINewSkillListWnd::OnLBtnDblClk(int x, int y) {
  if (SessionOption(5) > 0) {
    return;
  }

  if (y < this->m_topMargin) {
    UIFrameWnd::OnLBtnDown(x, y);
    return;
  }

  if (this->m_selectedSkill == -1) {
    return;
  }

  CSkillInfo skill = this->SkillAt(this->m_selectedSkill, false);
  if (skill.available != 0 && skill.level != 0) {
    AutomaticSkills& automatic = g_session.m_automaticSkills;
    if (automatic.Contains(skill.id)) {
      const int option = automatic.CancelOption(skill.id);
      g_session.SetOption(option, 1);
    } else {
      automatic.DisableAll();
    }
    this->SendMsg(nullptr, UM_USESKILL, reinterpret_cast<std::intptr_t>(&skill), 0, 0, 0);
  }
}

// OFFSET: 0x00A90950
// FUNCTION: fn_17154
bool UIWindowMgr::UseShortcutByScanCode(int, int key) {
  if (g_session.battleMode == 0 || g_session.battleModeDisabled != 0 || !this->shortCutWnd) {
    return false;
  }

  switch (key) {
  case KEYDOWN_Q:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 1, 0, 0);
    return false;
  case KEYDOWN_W:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 1, 0, 0);
    return false;
  case KEYDOWN_E:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 1, 0, 0);
    return false;
  case KEYDOWN_R:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 1, 0, 0);
    return false;
  case KEYDOWN_T:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 1, 0, 0);
    return false;
  case KEYDOWN_Y:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 1, 0, 0);
    return false;
  case KEYDOWN_U:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 1, 0, 0);
    return false;
  case KEYDOWN_I:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 1, 0, 0);
    return false;
  case KEYDOWN_O:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 1, 0, 0);
    return false;
  case KEYDOWN_A:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 2, 0, 0);
    return false;
  case KEYDOWN_S:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 2, 0, 0);
    return false;
  case KEYDOWN_D:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 2, 0, 0);
    return false;
  case KEYDOWN_F:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 2, 0, 0);
    return false;
  case KEYDOWN_G:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 2, 0, 0);
    return false;
  case KEYDOWN_H:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 2, 0, 0);
    return false;
  case KEYDOWN_J:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 2, 0, 0);
    return false;
  case KEYDOWN_K:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 2, 0, 0);
    return false;
  case KEYDOWN_L:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 2, 0, 0);
    return false;
  case KEYDOWN_Z:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 0, 0, 0);
    return false;
  case KEYDOWN_X:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 0, 0, 0);
    return false;
  case KEYDOWN_C:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 0, 0, 0);
    return false;
  case KEYDOWN_V:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 0, 0, 0);
    return false;
  case KEYDOWN_B:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 0, 0, 0);
    return false;
  case KEYDOWN_N:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 0, 0, 0);
    return false;
  case KEYDOWN_M:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 0, 0, 0);
    return false;
  case KEYDOWN_COMMA:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 0, 0, 0);
    return false;
  case KEYDOWN_PERIOD:
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 0, 0, 0);
    return false;
  default:
    return false;
  }
}

// OFFSET: 0x00A90D50
// FUNCTION: fn_52160
bool UIWindowMgr::UseShortcutByCharacter(int character, int) {
  if (g_session.battleMode == 0 || g_session.battleModeDisabled != 0 || !this->shortCutWnd) {
    return false;
  }

  switch (character) {
  case 'Q':
  case 'q':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 1, 0, 0);
    return false;
  case 'W':
  case 'w':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 1, 0, 0);
    return false;
  case 'E':
  case 'e':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 1, 0, 0);
    return false;
  case 'R':
  case 'r':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 1, 0, 0);
    return false;
  case 'T':
  case 't':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 1, 0, 0);
    return false;
  case 'Y':
  case 'y':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 1, 0, 0);
    return false;
  case 'U':
  case 'u':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 1, 0, 0);
    return false;
  case 'I':
  case 'i':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 1, 0, 0);
    return false;
  case 'O':
  case 'o':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 1, 0, 0);
    return false;
  case 'A':
  case 'a':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 2, 0, 0);
    return false;
  case 'S':
  case 's':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 2, 0, 0);
    return false;
  case 'D':
  case 'd':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 2, 0, 0);
    return false;
  case 'F':
  case 'f':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 2, 0, 0);
    return false;
  case 'G':
  case 'g':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 2, 0, 0);
    return false;
  case 'H':
  case 'h':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 2, 0, 0);
    return false;
  case 'J':
  case 'j':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 2, 0, 0);
    return false;
  case 'K':
  case 'k':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 2, 0, 0);
    return false;
  case 'L':
  case 'l':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 2, 0, 0);
    return false;
  case 'Z':
  case 'z':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 0, 0, 0, 0);
    return false;
  case 'X':
  case 'x':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 1, 0, 0, 0);
    return false;
  case 'C':
  case 'c':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 2, 0, 0, 0);
    return false;
  case 'V':
  case 'v':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 3, 0, 0, 0);
    return false;
  case 'B':
  case 'b':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 4, 0, 0, 0);
    return false;
  case 'N':
  case 'n':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 5, 0, 0, 0);
    return false;
  case 'M':
  case 'm':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 6, 0, 0, 0);
    return false;
  case ',':
  case '<':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 7, 0, 0, 0);
    return false;
  case '.':
  case '>':
    this->shortCutWnd->SendMsg(nullptr, UM_USE_SHORTEN_ITEM, 8, 0, 0, 0);
    return false;
  default:
    return false;
  }
}

// OFFSET: 0x00A91120
// FUNCTION: fn_17155
void UIWindowMgr::FocusFirstEdit() {
  for (std::list<UIWindow*>::iterator it = this->rendered.begin(); it != this->rendered.end(); ++it) {
    UIWindow* window = *it;
    if (window->geometry.visible == 0) {
      continue;
    }

    for (std::list<UIWindow*>::iterator childIt = window->m_children.begin(); childIt != window->m_children.end(); ++childIt) {
      UIWindow* child = *childIt;
      if (!child->IsEditable() || child->geometry.x <= 0 || child->geometry.y <= 0) {
        continue;
      }

      if (this->focusWindow) {
        this->focusWindow->OnFinishEdit(child == nullptr ? false : child->GetEditWindow() == this->focusWindow);
      }

      this->focusWindow = child->GetEditWindow();

      if (this->focusWindow) {
        this->focusWindow->OnBeginEdit();
      }

      return;
    }
  }
}

// INLINED
static __forceinline int WaitModal(UIWindowMgr* manager) {
  if (g_modalImmediate == 0) {
    CMode* pump = g_modeMgr.currentMode;

    do {
      if (manager->modalCloseResponse != 0) {
        if (UIWindow* active = manager->TopModalWindow()) {
          active->Show(WINDOW_HIDDEN);
          manager->RetireWindow(active);
          manager->modalWindows.pop_back();
        }

        const int response = manager->modalCloseResponse;

        if (manager->modalWindows.empty()) {
          manager->modalCloseResponse = 0;
        }

        return response;
      }

      if (manager->modalResponse != 0) {
        if (UIWindow* active = manager->TopModalWindow()) {
          active->Show(WINDOW_HIDDEN);
          manager->RetireWindow(active);
          manager->modalWindows.pop_back();
        }

        const int response = manager->modalResponse;
        manager->modalResponse = 0;
        return response;
      }

      if (pump) {
        pump->Update();
        pump = g_modeMgr.currentMode;
      }

      if (static_cast<int>(g_session.m_options.Get(SESSION_OPTION_ZONE_SERVER_CHANGE)) > 0) {
        manager->modalCloseResponse = 0;
        manager->modalResponse = 0;

        while (!manager->modalWindows.empty()) {
          manager->RetireWindow(manager->modalWindows.back());
          manager->modalWindows.pop_back();
        }

        break;
      }
    } while (g_modalImmediate == 0);
  }

  return ID_OK;
}

// OFFSET: 0x00A8F930
// FUNCTION: fn_49184
int UIWindowMgr::DoModal(UIWindow* window) {
  if (!window) {
    return ID_CANCEL;
  }

  this->modalResponse = 0;
  this->modalWindows.emplace_back(window);
  const int response = WaitModal(this);
  return response;
}

// OFFSET: 0x00A901E0
// FUNCTION: fn_17153
int UIWindowMgr::Confirm(
  const char* text, int type, int defaultAccept, int replace, int timeout, const char* caption, int width, int height, unsigned char protect
) {
  CGameMode* gameMode = g_modeMgr.GetGameMode();
  if (gameMode && static_cast<CGameMode*>(gameMode)->isInitializing == 1) {
    return ID_CANCEL;
  }

  if (UIWindow* active = this->modalWindows.empty() ? nullptr : this->modalWindows.back()) {
    if (active->SendMsg(nullptr, UM_IS_MESSAGE_PROTECTED, 0, 0, 0, 0) == 0 && replace) {
      active->SendMsg(nullptr, UM_CHANGEMSG, reinterpret_cast<std::intptr_t>(text), 0, 0, 0);
    }

    return ID_CANCEL;
  }

  auto* box = new UIMessageBox();
  this->replayMessageBoxWnd = box;
  box->Configure(text, type, defaultAccept, timeout, caption, width, height, 1, nullptr);

  if (protect == 1) {
    box->SendMsg(nullptr, UM_SET_MESSAGE_PROTECTED, 1, 0, 0, 0);
  }

  this->rendered.insert(this->rendered.end(), box);

  if (this->inputWindow) {
    this->persistentWindows.insert(this->inputWindow->Root());
  }

  this->inputWindow = nullptr;

  if (this->focusWindow) {
    this->focusWindow->OnFinishEdit(0);
  }

  this->focusWindow = nullptr;

  int response;
  if (box == nullptr) {
    response = ID_CANCEL;
  } else {
    this->modalResponse = 0;
    this->modalWindows.push_back(box);
    for (;;) {
      if (g_modalImmediate != 0) {
        response = ID_OK;
        break;
      }

      if (this->modalCloseResponse != 0) {
        if (UIWindow* active = this->TopModalWindow()) {
          active->Show(WINDOW_HIDDEN);
          this->RetireWindow(active);
          this->modalWindows.pop_back();
        }

        response = this->modalCloseResponse;

        if (this->modalWindows.empty()) {
          this->modalCloseResponse = 0;
        }

        break;
      }

      if (this->modalResponse != 0) {
        if (UIWindow* active = this->TopModalWindow()) {
          active->Show(WINDOW_HIDDEN);
          this->RetireWindow(active);
          this->modalWindows.pop_back();
        }

        response = this->modalResponse;
        this->modalResponse = 0;
        break;
      }

      if (g_modeMgr.currentMode) {
        g_modeMgr.currentMode->Update();
      }

      if (static_cast<int>(g_session.m_options.Get(SESSION_OPTION_ZONE_SERVER_CHANGE)) > 0) {
        this->modalCloseResponse = 0;
        this->modalResponse = 0;

        while (!this->modalWindows.empty()) {
          this->RetireWindow(this->modalWindows.back());
          this->modalWindows.pop_back();
        }

        response = ID_OK;
        break;
      }
    }
  }

  this->FocusFirstEdit();
  return response;
}

// OFFSET: 0x00A905D0
// FUNCTION: fn_48560
int UIWindowMgr::ConfirmAutoreturn(const char* text, int timeout, bool hide) {
  if (!this->modalWindows.empty() && this->modalWindows.back()) {
    return ID_CANCEL;
  }

  auto* box = new UIMessageBoxAutoreturn();
  this->replayMessageBoxWnd = box;
  box->Configure(text, timeout);

  if (hide) {
    box->Show(WINDOW_HIDDEN);
  }

  this->rendered.insert(this->rendered.end(), box);

  if (this->inputWindow) {
    this->persistentWindows.insert(this->inputWindow->Root());
  }
  this->inputWindow = nullptr;

  if (this->focusWindow) {
    this->focusWindow->OnFinishEdit(0);
  }
  this->focusWindow = nullptr;

  int response;
  if (box == nullptr) {
    response = ID_CANCEL;
  } else {
    this->modalResponse = 0;
    this->modalWindows.emplace_back(box);
    for (;;) {
      if (g_modalImmediate != 0) {
        response = ID_OK;
        break;
      }

      if (this->modalCloseResponse != 0) {
        if (UIWindow* active = this->TopModalWindow()) {
          active->Show(WINDOW_HIDDEN);
          this->RetireWindow(active);
          this->modalWindows.pop_back();
        }

        response = this->modalCloseResponse;

        if (this->modalWindows.empty()) {
          this->modalCloseResponse = 0;
        }

        break;
      }

      if (this->modalResponse != 0) {
        if (UIWindow* active = this->TopModalWindow()) {
          active->Show(WINDOW_HIDDEN);
          this->RetireWindow(active);
          this->modalWindows.pop_back();
        }

        response = this->modalResponse;
        this->modalResponse = 0;
        break;
      }

      if (g_modeMgr.currentMode) {
        g_modeMgr.currentMode->Update();
      }

      if (static_cast<int>(g_session.m_options.Get(SESSION_OPTION_ZONE_SERVER_CHANGE)) > 0) {
        this->modalCloseResponse = 0;
        this->modalResponse = 0;

        while (!this->modalWindows.empty()) {
          this->RetireWindow(this->modalWindows.back());
          this->modalWindows.pop_back();
        }

        response = ID_OK;
        break;
      }
    }
  }

  this->FocusFirstEdit();
  return response;
}

// OFFSET: 0x00AA20F0
// FUNCTION: fn_17211
void UIWindowMgr::AddMessageBox(
  const char* text, int type, int defaultAccept, int, int timeout, const char* caption, int width, int height, const char* icon, bool track
) {
  if (this->messageBoxes.size() > 5) {
    MessageBoxA(hWnd, "Max MessageBox Count", "ERROR", 0);
    return;
  }

  auto* box = new UIMessageBox();
  box->Configure(text, type, defaultAccept, timeout, caption, width, height, 0, icon);
  this->rendered.push_back(box);

  if (track) {
    this->messageBoxes.push_back(box);
  }

  this->inputWindow = nullptr;

  if (this->focusWindow) {
    this->focusWindow->OnFinishEdit(0);
  }

  this->focusWindow = nullptr;
}

// OFFSET: 0x00AA2230
// FUNCTION: fn_17212
int UIWindowMgr::RunModal(UIWindow* window) {
  if (!window) {
    return ID_CANCEL;
  }

  if (this->inputWindow) {
    this->persistentWindows.insert(this->inputWindow->Root());
  }

  this->inputWindow = nullptr;

  if (this->focusWindow) {
    this->focusWindow->OnFinishEdit(0);
  }

  this->focusWindow = nullptr;
  this->modalResponse = 0;
  this->modalWindows.push_back(window);

  const int response = WaitModal(this);
  this->FocusFirstEdit();
  return response;
}
