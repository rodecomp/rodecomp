#include "Client/Session/Session.h"
#include "Contents/Pet/PetEnums.h"
#include "Contents/Tables/MessageTable.h"

#include <cstdlib>
#include <cstring>
#include <vector>



// OFFSET: 0x00E12470
// FUNCTION: fn_23815
void CSession::GetPetTalkText(int job, int hungerState, int action, char* text) {
  const int petJob = job;
  *text = '\0';
  char name[256];
  std::strcpy(name, "monster_talk_table");
  XmlNode* node = this->m_petTalkTable.FindChild(DecodeMessageRot(name));
  if (node == nullptr) {
    return;
  }

  std::strcpy(name, g_session.GetPetTalkName(petJob));
  node = node->FindChild(DecodeMessageRot(name));
  if (node == nullptr) {
    return;
  }

  const char* hunger;
  switch (hungerState) {
  case PET_HUNGRY:
    hunger = "bit_hungry";
    break;
  case PET_SATISFIED:
    hunger = "noting";
    break;
  case PET_ENOUGH:
    hunger = "full";
    break;
  case PET_FULL:
    hunger = "so_full";
    break;
  case PET_HUNGER:
  default:
    hunger = "hungry";
    break;
  }
  std::strcpy(name, hunger);
  node = node->FindChild(DecodeMessageRot(name));
  if (node == nullptr) {
    return;
  }

  const int actionValue = action;
  const char* actionName = g_session.GetPetTalkActionName(actionValue);
  std::strcpy(name, actionName);
  XmlNode* entry = node->FindChild(DecodeMessageRot(name));
  if (entry == nullptr) {
    return;
  }

  std::vector<const char*> talks;
  do {
    talks.push_back(entry->Text().c_str());
    std::strcpy(name, actionName);
    entry = entry->FindSibling(DecodeMessageRot(name));
  } while (entry != nullptr);

  const int count = static_cast<int>(talks.size());
  if (count != 0) {
    std::strcpy(text, talks[std::rand() % count]);
    DecodeMessageRot(text);
    talks.clear();
  }
}
