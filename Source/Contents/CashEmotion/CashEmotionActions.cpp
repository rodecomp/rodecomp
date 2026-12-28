#include "Contents/CashEmotion/CashEmotionActions.h"
#include "Contents/CashEmotion/CashEmotionMgr.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "Contents/Tables/SimpleStringMgr.h"
#include "UI/CashEmotion/UICashEmotionListWnd.h"
#include "UI/CashEmotion/UICashEmotionPack.h"
#include "UI/CashEmotion/UICashEmotionPackDerived.h"
#include "Resource/Bitmap/TextureNames.h"
#include <fmt/core.h>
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
    g_windowMgr.SendNotice(
      UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(g_simpleStringMgr->GetString("EMSG_NOT_YET_SALE_START_TIME")), 255, 0, 0, 0
    );
  }

  return true;
}

// OFFSET: 0x00592290
// FUNCTION: fn_02849
CashEmotionCommand::CashEmotionCommand(const std::string& name, int packId, int emotionId) : name(name) {
  this->Add(packId, emotionId);
}

// OFFSET: 0x005923D0
// FUNCTION: fn_02850
void CashEmotionCommand::Add(int packId, int emotionId) {
  if (packId < 0 || emotionId < 0) {
    return;
  }

  this->entries.emplace_back(packId, emotionId);
}

// OFFSET: 0x00592420
// FUNCTION: fn_02851
CashEmotionEntry CashEmotionCommand::Get(int index) const {
  if (index < 0 || static_cast<std::size_t>(index) >= this->entries.size()) {
    return CashEmotionEntry(-1, -1);
  }

  return this->entries[index];
}

// OFFSET: 0x00592520
// FUNCTION: fn_02856
CashEmotionData::CashEmotionData(int id, int subId, const char* name, int actionIndex, int frameIndex, int actId, int sprId)
    : id(id), subId(subId), name(name), actionIndex(actionIndex), frameIndex(frameIndex), actId(actId), sprId(sprId) {
}

// OFFSET: 0x007C3E90
// FUNCTION: fn_51346
CCashEmotionAction_Register::~CCashEmotionAction_Register() {
}

// OFFSET: 0x007C8F80
// FUNCTION: fn_51347
CCashEmotionAction_SelectedUnPurchasedPack::~CCashEmotionAction_SelectedUnPurchasedPack() {
}

// OFFSET: 0x00599020
// FUNCTION: fn_02937
void CCashEmotionMgr::HideSuggestions() {
  if (ChatWindow()) {
    ChatWindow()->ShowSuggestions(0);
  }
}

// OFFSET: 0x007CA100
// FUNCTION: fn_09443
std::string UICashEmotionPack::GetPriceText(int packId) {
  const int price = g_cashEmotionMgr->GetPackPrice(packId);
  if (price > 0) {
    const char* format = g_simpleStringMgr->GetString("EMSG_PURCHASE_PRICE");
    if (format) {
      return fmt::format(format, price);
    }

    return std::to_string(price);
  }

  if (price == 0) {
    const char* text = g_simpleStringMgr->GetString("EMSG_PURCHASE_FREE_PRICE");
    if (text) {
      return text;
    }
  }

  return "";
}


// OFFSET: 0x007CB5E0
// FUNCTION: fn_09471
UICashEmotionPack_Unpurchase::UICashEmotionPack_Unpurchase() : UICashEmotionPack(), m_pressed(false) {
  this->m_background = Resolve("유저인터페이스\\cashemotion\\bg_list_normal.bmp");
  this->m_pressed = false;
  static_cast<UIWindow*>(this)->Invalidate();
}

// OFFSET: 0x007CB8F0
// FUNCTION: fn_09477
void UICashEmotionPack_Unpurchase::SetPressed(bool pressed, bool force) {
  if (force || pressed != this->m_pressed) {
    if (pressed) {
      this->m_background = Resolve("유저인터페이스\\cashemotion\\bg_list_press.bmp");
    } else {
      this->m_background = Resolve("유저인터페이스\\cashemotion\\bg_list_normal.bmp");
    }

    this->m_pressed = pressed;
    this->Invalidate();
  }
}














// OFFSET: 0x007C52F0
// FUNCTION: fn_09371
void UICashEmotionListChildWnd_Purchase::UpdateExpiry(int packId, Timestamp* expiry) {
  auto it = this->m_items.begin();
  for (; it != this->m_items.end(); ++it) {
    if (packId == (*it)->packId) {
      break;
    }
  }

  if (this->m_items.end() != it) {
    (*it)->UpdateExpiry(expiry);
  }
}

// OFFSET: 0x007C6B50
// FUNCTION: fn_52366
void UICashEmotionListChildWnd_UnPurchased::UpdateExpiry(int packId, Timestamp* expiry) {
  auto it = this->m_items.begin();
  for (; it != this->m_items.end(); ++it) {
    if (packId == (*it)->packId) {
      break;
    }
  }

  if (this->m_items.end() != it) {
    (*it)->UpdateExpiry(expiry);
  }
}

// OFFSET: 0x007CC290
// FUNCTION: fn_09493
void UICashEmotionScrollBar::SetDisabled(bool disabled) {
  if (disabled != this->m_disabled) {
    this->m_disabled = disabled;
    this->Invalidate();
  }
}

// OFFSET: 0x007CC2B0
// FUNCTION: fn_09494
UICashEmotionScrollWnd::UICashEmotionScrollWnd(int width, int height, unsigned char cached)
    : UIScrollWnd(width, height, cached) {
  this->RemoveChild(this->horizontalBar, 1);
  this->RemoveChild(this->scrollBar, 1);
  this->horizontalBar = nullptr;
  this->scrollBar = nullptr;
  this->scrollBarWidth = 11;
}
