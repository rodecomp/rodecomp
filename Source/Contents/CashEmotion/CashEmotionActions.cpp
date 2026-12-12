#include "Contents/CashEmotion/CashEmotionActions.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Tables/SimpleStringMgr.h"
#include "UI/CashEmotion/UICashEmotionListWnd.h"
#include "UI/Chat/UINewChatWnd.h"
#include "UI/Edit/UIEditCtrl.h"
#include "UI/Emotion/UIEmotionWnd.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Window/WindowId.h"

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>

// OFFSET: 0x00591CA0
// FUNCTION: fn_02839
CCashEmotionAction_Play::CCashEmotionAction_Play() : m_diceEmotion(0), m_yutEmotion(0) {
  this->RefreshSpecialEmotions();
}

// OFFSET: 0x00591E30
// FUNCTION: fn_45921
void CCashEmotionAction_Play::RefreshSpecialEmotions() {
  this->m_diceEmotion = g_cashEmotionMgr->GetSpecialEmotion(CashEmotionSpecial::Dice);
  this->m_yutEmotion = g_cashEmotionMgr->GetSpecialEmotion(CashEmotionSpecial::Yut);
}

// OFFSET: 0x00591D30
// FUNCTION: fn_02840
CCashEmotionAction_Play::~CCashEmotionAction_Play() {
}

// OFFSET: 0x00591D80
// FUNCTION: fn_02841
ICashEmotionAction::~ICashEmotionAction() {
}

// OFFSET: 0x00591E60
// FUNCTION: fn_02844
bool ICashEmotionAction::ExecuteNamed(const char* name) {
  if (!name || std::strlen(name) == 0) {
    return false;
  }

  const int emotionId = g_cashEmotionMgr->FindEmotionId(name);
  return this->Execute(g_cashEmotionMgr->BasePackId(), emotionId);
}

// OFFSET: 0x00591EB0
// FUNCTION: fn_02845
bool CCashEmotionAction_Play::Execute(int packId, int emotionId) {
  if (packId < 0 || emotionId < 0) {
    return false;
  }

  CMode* mode = g_modeMgr.currentMode;
  if (!mode) {
    return false;
  }

  if (this->m_diceEmotion == emotionId) {
    emotionId = std::ranges::max(rand() % 6, 0) + this->m_diceEmotion;
  } else if (this->m_yutEmotion == emotionId) {
    emotionId = std::ranges::max(rand() % 7, 0) + this->m_yutEmotion;
  }

  mode->SendMsg(MM_REQ_EMOTION, emotionId, packId, 0, 0);
  return true;
}

// OFFSET: 0x00591FB0
// FUNCTION: fn_02847
bool CCashEmotionAction_SelectedUnPurchasedPack::Execute(int packId, int) {
  if (g_windowMgr.inputSuggestionsEnabled == 1 && ChatWindow()) {
    UINewChatWnd* suggestions = ChatWindow();
    suggestions->ShowSuggestions(0);
    if (suggestions->m_chatEdit) {
      suggestions->m_chatEdit->SetText("");
    }
    suggestions->ToggleInput();
  }

  UICashEmotionListWnd* listWnd = g_windowMgr.cashEmotionListWnd;
  if (!listWnd) {
    listWnd = static_cast<UICashEmotionListWnd*>(g_windowMgr.EnsureWindow(WID_CASHEMOTIONLISTWND));
  }

  const unsigned int now = g_cashEmotionMgr->GetServerTime();
  if (g_cashEmotionMgr->IsPackAvailable(now, packId)) {
    if (listWnd) {
      listWnd->ShowPack(packId);
    }
    return true;
  }

  const unsigned int endTime = g_cashEmotionMgr->GetPackEndTime(packId);
  if (endTime) {
    CSimpleStringMgr* strings;
    const char* messageKey;
    if (now >= endTime) {
      strings = g_simpleStringMgr;
      messageKey = "EMSG_EMOTION_EXPANTION_FAIL_DATE";
    } else {
      strings = g_simpleStringMgr;
      messageKey = "EMSG_NOT_YET_SALE_START_TIME";
    }
    const char* message = strings->GetString(messageKey);
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(message), 255, 0, 0, 0);
  } else if (g_cashEmotionMgr->GetPackStartTime(packId) > now) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(g_simpleStringMgr->GetString("EMSG_NOT_YET_SALE_START_TIME")), 255, 0, 0, 0);
  }

  return true;
}

