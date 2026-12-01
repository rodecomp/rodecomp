#include "Client/Session/Session.h"
#include "Contents/Party/AdventurerAgencyMgr.h"
#include "Contents/Async/AsyncWorkMgr.h"
#include "UI/Window/UIWindowMgr.h"
#include "Client/Mode/ModeMessage.h"
#include "UI/Window/UIEnums.h"
#include "UI/Window/WindowId.h"
#include "Client/Mode/CMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Utility/Async/AsyncDiagnostic.h"
#include "Contents/Tables/MessageTable.h"
#include "UI/Party/UIAdvenPartyBoardWnd.h"
#include "UI/Party/UIApplyForPartyWnd.h"
#include "UI/Login/UINewSelectCharWnd.h"

#include "Resource/MSGSTRINGID.h"
#include <json/reader.h>
#include <json/value.h>

// OFFSET: 0x005CAA50
// FUNCTION: fn_03655
std::string CAdventurerAgencyMgr::ServiceUrl(int operation) const {
  std::string url = g_session.ResolveAccountServiceBase();

  if (url.empty()) {
    return "";
  }

  switch (operation) {
  case AGENCY_SERVICE_LIST:
    url += "/party/list";
    break;
  case AGENCY_SERVICE_REGISTER:
  case AGENCY_SERVICE_ADD:
    url += "/party/add";
    break;
  case AGENCY_SERVICE_SEARCH:
    url += "/party/search";
    break;
  case AGENCY_SERVICE_DELETE:
    url += "/party/del";
    break;
  case AGENCY_SERVICE_MY_PARTY:
    url += "/party/get";
    break;
  case AGENCY_SERVICE_CHANGE_MASTER:
    url += "/party/change";
    break;
  case AGENCY_SERVICE_INFO:
    url += "/party/info";
    break;
  default:
    break;
  }

  return url;
}

// OFFSET: 0x005CB3B0
// FUNCTION: fn_03657
void CAdventurerAgencyMgr::RequestChangeMaster(std::uint32_t targetAccountId, std::uint32_t targetCharacterId, std::string targetName) {
  CAsyncWorkMgr* manager = g_asyncWorkMgr;
  const std::uint32_t character = g_session.m_gid;
  const std::uint32_t account = g_session.m_aid;
  manager->ChangePartyMaster(
    account, character, std::string(g_session.DecodePlayerName()), targetAccountId, targetCharacterId, targetName, std::string(g_session.m_accountName.c_str()),
    this->ServiceUrl(AGENCY_SERVICE_CHANGE_MASTER), std::string(g_session.m_webAuthToken, g_session.m_webAuthToken + 16)
  );
  ++this->pending;
}

// OFFSET: 0x005CB710
// FUNCTION: fn_03659
void CAdventurerAgencyMgr::RequestMyParty() {
  CAsyncWorkMgr* manager = g_asyncWorkMgr;
  const std::uint32_t character = g_session.m_gid;
  const std::uint32_t account = g_session.m_aid;
  manager->LoadMyParty(
    account, character, std::string(g_session.m_accountName.c_str()), this->ServiceUrl(AGENCY_SERVICE_MY_PARTY),
    std::string(g_session.m_webAuthToken, g_session.m_webAuthToken + 16)
  );
  ++this->pending;
}

// OFFSET: 0x005CB810
// FUNCTION: fn_03660
void CAdventurerAgencyMgr::CompleteMyParty(AsyncDiagnostic diagnostic, std::string response) {
  --this->pending;

  if (!std::get<0>(diagnostic)) {
    return;
  }

  Json::Value root;
  Json::Reader reader;

  if (!reader.parse(response.c_str(), root, true)) {
    return;
  }

  if (root["Type"].asInt() == AGENCY_RESPONSE_UNKNOWN_2 || root["Type"].asInt() == AGENCY_RESPONSE_UNKNOWN_3) {
    return;
  }

  if (root["data"].isNull()) {
    this->registered = false;
    auto* board = static_cast<UIAdvenPartyBoardWnd*>(g_windowMgr.EnsureWindow(WID_ADVENPARTYBOARDWND));

    if (board) {
      board->Registration(false);
    }

    return;
  }

  const Json::Value data = root["data"];
  CAdvenPartyInfo info;
  info.characterName = data.get("CharName", "").asString();
  info.accountId = static_cast<std::uint32_t>(data.get("AID", 0).asDouble());
  info.characterId = static_cast<std::uint32_t>(data.get("GID", 0).asDouble());
  info.assist = data.get("Assist", 1).asInt() != 0;
  info.healer = data.get("Healer", 1).asInt() != 0;
  info.dealer = data.get("Dealer", 1).asInt() != 0;
  info.tanker = data.get("Tanker", 1).asInt() != 0;
  info.minimumLevel = data.get("MinLV", 0).asInt();
  info.maximumLevel = data.get("MaxLV", 999).asInt();
  info.type = data.get("Type", 1).asInt();
  info.memo = data.get("Memo", "").asString();
  auto* board = static_cast<UIAdvenPartyBoardWnd*>(g_windowMgr.EnsureWindow(WID_ADVENPARTYBOARDWND));

  if (board) {
    board->SetOwnParty(info);
  }

  this->registered = true;
}

// OFFSET: 0x005CBEE0
// FUNCTION: fn_03661
void CAdventurerAgencyMgr::RequestList(int page) {
  CAsyncWorkMgr* manager = g_asyncWorkMgr;
  const std::uint32_t character = g_session.m_gid;
  const std::uint32_t account = g_session.m_aid;
  manager->LoadPartyList(
    account, character, std::string(g_session.m_accountName.c_str()), this->ServiceUrl(AGENCY_SERVICE_LIST),
    std::string(g_session.m_webAuthToken, g_session.m_webAuthToken + 16), AGENCY_LIST_BROWSE, CAdvenPartyInfo(), page
  );
  ++this->pending;
}

// OFFSET: 0x005CC290
// FUNCTION: fn_03663
void CAdventurerAgencyMgr::RequestInfo(std::uint32_t queryAccountId) {
  CAsyncWorkMgr* manager = g_asyncWorkMgr;
  const std::uint32_t character = g_session.m_gid;
  const std::uint32_t account = g_session.m_aid;
  manager->LoadPartyInfo(
    account, character, std::string(g_session.m_accountName.c_str()), this->ServiceUrl(AGENCY_SERVICE_INFO),
    std::string(g_session.m_webAuthToken, g_session.m_webAuthToken + 16), queryAccountId
  );
  ++this->pending;
}

// OFFSET: 0x005CC3A0
// FUNCTION: fn_03664
void CAdventurerAgencyMgr::CompletePartyInfo(AsyncDiagnostic diagnostic, std::string response) {
  --this->pending;

  if (!std::get<0>(diagnostic)) {
    return;
  }

  Json::Value root;
  Json::Reader reader;

  if (!reader.parse(response.c_str(), root, true)) {
    return;
  }

  if (root["Type"].asInt() == AGENCY_RESPONSE_UNKNOWN_2 || root["Type"].asInt() == AGENCY_RESPONSE_UNKNOWN_3) {
    return;
  }

  auto entry = root["data"].begin();

  if (entry == root["data"].end()) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_NO_PARTY_FOUND)), 0xFF, 0, 0, 0);
    g_windowMgr.CloseWindow(WID_APPLYFORPARTYWND);
    return;
  }

  CAdvenPartyInfo info;
  info.characterName = (*entry)["CharName"].asString();
  info.accountId = static_cast<std::uint32_t>((*entry).get("AID", 0).asDouble());
  info.characterId = static_cast<std::uint32_t>((*entry).get("GID", 0).asDouble());
  info.assist = (*entry).get("Assist", 1).asInt() != 0;
  info.healer = (*entry).get("Healer", 1).asInt() != 0;
  info.dealer = (*entry).get("Dealer", 1).asInt() != 0;
  info.tanker = (*entry).get("Tanker", 1).asInt() != 0;
  info.minimumLevel = (*entry).get("MinLV", 0).asInt();
  info.maximumLevel = (*entry).get("MaxLV", 999).asInt();
  info.type = (*entry).get("Type", 1).asInt();
  info.memo = (*entry).get("Memo", "").asString();
  UIWindow* board = g_windowMgr.LookupWindow(WID_ADVENPARTYBOARDWND);

  if (board) {
    for (auto& value : this->entries) {
      if (value.accountId == info.accountId) {
        value = info;
        break;
      }
    }

    board->SendMsg(nullptr, UM_REFRESH, 0, 0, 0, 0);
  }

  auto* application = static_cast<UIApplyForPartyWnd*>(g_windowMgr.LookupWindow(WID_APPLYFORPARTYWND));

  if (application) {
    application->SetInfo(info);
    g_windowMgr.Promote(application);
  }

  if (info.minimumLevel > g_session.m_level || info.maximumLevel < g_session.m_level) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_CANNOT_APPLY_LEVEL)), 0xFF, 0, 0, 0);
  } else if (g_session.PartyCount() > 0) {
    g_windowMgr.SendNotice(UIM_PUSHINTOCHATHISTORY, reinterpret_cast<std::intptr_t>(LookupMessage(MSI_YOU_ARE_ALREADY_IN_PARTY)), 0xFF, 0, 0, 0);
  } else {
    g_modeMgr.currentMode->SendMsg(MM_PARTY_REQ_MASTER_TO_JOIN, reinterpret_cast<int>(&info.accountId), reinterpret_cast<int>(&info.characterId), 0, 0);
    g_windowMgr.CloseWindow(WID_APPLYFORPARTYWND);
    return;
  }
}

// OFFSET: 0x005CCC00
// FUNCTION: fn_03665
void CAdventurerAgencyMgr::RequestRegistration(const CAdvenPartyInfo& info) {
  CAsyncWorkMgr* manager = g_asyncWorkMgr;
  const std::uint32_t character = g_session.m_gid;
  const std::uint32_t account = g_session.m_aid;
  manager->RegisterParty(
    account, character, std::string(g_session.m_accountName.c_str()), this->ServiceUrl(AGENCY_SERVICE_REGISTER),
    std::string(g_session.m_webAuthToken, g_session.m_webAuthToken + 16), info
  );
  ++this->pending;
}

// OFFSET: 0x005CCF80
// FUNCTION: fn_03667
void CAdventurerAgencyMgr::RequestSearch(const CAdvenPartyInfo& filter, int page) {
  CAsyncWorkMgr* manager = g_asyncWorkMgr;
  const std::uint32_t character = g_session.m_gid;
  const std::uint32_t account = g_session.m_aid;
  manager->LoadPartyList(
    account, character, std::string(g_session.m_accountName.c_str()), this->ServiceUrl(AGENCY_SERVICE_SEARCH),
    std::string(g_session.m_webAuthToken, g_session.m_webAuthToken + 16), AGENCY_LIST_SEARCH, filter, page
  );
  ++this->pending;
}

// OFFSET: 0x005CD340
// FUNCTION: fn_03669
void CAdventurerAgencyMgr::RequestStop(std::uint32_t masterAccountId) {
  this->masterAccountId = masterAccountId;
  CAsyncWorkMgr* manager = g_asyncWorkMgr;
  const std::uint32_t account = g_session.m_aid;
  manager->StopRecruiting(
    account, std::string(g_session.m_accountName.c_str()), this->ServiceUrl(AGENCY_SERVICE_DELETE),
    std::string(g_session.m_webAuthToken, g_session.m_webAuthToken + 16), masterAccountId
  );
  ++this->pending;
}

// OFFSET: 0x005CD440
// FUNCTION: fn_03670
void CAdventurerAgencyMgr::RequestStop() {
  if (!this->registered) {
    return;
  }

  this->masterAccountId = g_session.m_aid;
  CAsyncWorkMgr* manager = g_asyncWorkMgr;
  manager->StopRecruiting(
    g_session.m_aid, std::string(g_session.m_accountName.c_str()), this->ServiceUrl(AGENCY_SERVICE_DELETE),
    std::string(g_session.m_webAuthToken, g_session.m_webAuthToken + 16), g_session.m_aid
  );
  ++this->pending;
}
