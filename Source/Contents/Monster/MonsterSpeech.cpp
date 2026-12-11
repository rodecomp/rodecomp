#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Session/Session.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

// STRING: st_16737
static const char monsterSpeechFather[] = "아빠";
// STRING: st_16738
static const char monsterSpeechOlderBrotherHonorific[] = "형님";
// STRING: st_16739
static const char monsterSpeechOlderBrother[] = "오빠";
// STRING: st_16740
static const char monsterSpeechYoungMaster[] = "도련님";
// STRING: st_16741
static const char monsterSpeechBrother[] = "형씨";
// STRING: st_16742
static const char monsterSpeechYoungMasterTopic[] = "도련님은";
// STRING: st_16743
static const char monsterSpeechYoungMasterObject[] = "도련님을";
// STRING: st_16744
static const char monsterSpeechYoungMasterWith[] = "도련님과";
// STRING: st_16745
static const char monsterSpeechMother[] = "엄마";
// STRING: st_16746
static const char monsterSpeechOlderSisterHonorific[] = "누님";
// STRING: st_16747
static const char monsterSpeechOlderSister[] = "언니";
// STRING: st_16748
static const char monsterSpeechYoungLady[] = "아가씨";
// STRING: st_16749
static const char monsterSpeechYoungLadyTopic[] = "아가씨는";
// STRING: st_16750
static const char monsterSpeechYoungLadyObject[] = "아가씨를";
// STRING: st_16751
static const char monsterSpeechYoungLadyWith[] = "아가씨와";

// GLOBAL: gl_24523
unsigned char monsterSpeechReplacementCount = 13;

// GLOBAL: gl_24524
const char* monsterSpeechReplacements[26] = {
  monsterSpeechFather,
  monsterSpeechOlderBrotherHonorific,
  monsterSpeechOlderBrother,
  monsterSpeechYoungMaster,
  monsterSpeechBrother,
  monsterSpeechYoungMasterTopic,
  monsterSpeechYoungMasterObject,
  monsterSpeechYoungMasterWith,
  monsterSpeechFather,
  monsterSpeechFather,
  monsterSpeechFather,
  monsterSpeechFather,
  monsterSpeechFather,
  monsterSpeechMother,
  monsterSpeechOlderSisterHonorific,
  monsterSpeechOlderSister,
  monsterSpeechYoungLady,
  monsterSpeechYoungLady,
  monsterSpeechYoungLadyTopic,
  monsterSpeechYoungLadyObject,
  monsterSpeechYoungLadyWith,
  monsterSpeechMother,
  monsterSpeechMother,
  monsterSpeechMother,
  monsterSpeechMother,
  monsterSpeechMother,
};

// OFFSET: 0x00E12870
// FUNCTION: fn_23818
void CSession::FormatMonsterSpeech(char* text, char* output, std::uint32_t aid, int feminine) {
  if (text[0] == '\t') {
    text = text + 1;
  }
  std::sprintf(output, text);
  BOOL found = TRUE;
  char* start = output;
  int offset = 0;
  int length = 0;
  while (found && feminine) {
    found = FALSE;
    for (int index = 0; index < monsterSpeechReplacementCount; ++index) {
      output = std::strstr(output, monsterSpeechReplacements[index]);
      if (output) {
        found = TRUE;
        length = static_cast<int>(std::strlen(monsterSpeechReplacements[index + monsterSpeechReplacementCount]));
        std::strcpy(output, monsterSpeechReplacements[index + monsterSpeechReplacementCount]);
        offset = static_cast<int>(output - start);
        text = text + length + offset;
        std::strcat(output, text);
        text = text - length - offset;
        output = output + length;
        break;
      }
      if (!output) {
        output = start + offset + length;
      }
    }
  }
  output = start;

  const std::string name = g_modeMgr.GetGameMode()->ActorName(aid);
  if (name.size() > 0) {
    std::sprintf(text, "%s : ", name.c_str());
  } else if (aid == g_session.petGid) {
    std::sprintf(text, "%s : ", g_session.petName);
  } else {
    std::strcpy(output, "");
    return;
  }

  std::strcat(text, output);
  std::strcpy(output, text);
  length = static_cast<int>(std::strlen(output));
  if (output[length - 1] == '\t') {
    output[length - 1] = '\0';
  }
}
