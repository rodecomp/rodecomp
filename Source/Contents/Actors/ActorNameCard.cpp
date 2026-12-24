#include "Contents/Actors/ActorNameCard.h"

// OFFSET: 0x005BEA30
// FUNCTION: fn_03484
__declspec(noinline) CActorNameCard::CActorNameCard() : groupIconId(0), received(0) {
}

// OFFSET: 0x005BEB40
// FUNCTION: fn_03485
__declspec(noinline) CActorNameCard::~CActorNameCard() = default;

// OFFSET: 0x005BEC80
// FUNCTION: fn_03487
void CActorNameCard::Reset() {
  this->name.clear();
  this->partyName.clear();
  this->guildName.clear();
  this->clanName.clear();
  this->title.clear();
  this->displayName.clear();
  this->groupIconId = 0;
}

// OFFSET: 0x005BF080
// FUNCTION: fn_03491
CActorNameCardHolder::CActorNameCardHolder() = default;

// OFFSET: 0x005BF520
// FUNCTION: fn_03493
CActorNameCardHolder::~CActorNameCardHolder() {
}

// OFFSET: 0x005BFEF0
// FUNCTION: fn_03501
std::string CActorNameCardHolder::Name(std::uint32_t id) {
  return this->cards[id].name;
}

// OFFSET: 0x005C0050
// FUNCTION: fn_03502
void CActorNameCardHolder::Clear() {
  this->cards.clear();
  this->pending.clear();
  this->requests.clear();
}

// OFFSET: 0x005C03B0
// FUNCTION: fn_03505
void CActorNameCardHolder::Set(std::uint32_t id, std::string name, std::string partyName, std::string guildName, std::string clanName, std::string title,
                             std::string displayName, std::uint32_t groupIconId) {
  CActorNameCard& card = this->cards[id];
  card.SetName(name);
  card.SetPartyName(partyName);
  card.SetGuildName(guildName);
  card.SetClanName(clanName);
  card.SetTitle(title);
  card.SetDisplayName(displayName, groupIconId);
  card.received = 1;
}

// OFFSET: 0x005C0E60
// FUNCTION: fn_03507
void CActorNameCardHolder::SetName(std::uint32_t id, std::string name) {
  this->cards[id].SetName(name);
}

// OFFSET: 0x005C0F00
// FUNCTION: fn_03508
void CActorNameCardHolder::SetValue3(std::uint32_t id, std::string value) {
  this->cards[id].SetClanName(value);
}

// OFFSET: 0x005C0FA0
// FUNCTION: fn_03509
void CActorNameCardHolder::SetValue4(std::uint32_t id, std::string value) {
  this->cards[id].SetTitle(value);
}
