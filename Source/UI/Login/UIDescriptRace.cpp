#include "Client/Session/Session.h"
#include "UI/Window/UIEnums.h"
#include "UI/Login/UIDescriptRace.h"
#include "UI/Buttons/ButtonState.h"

#include <windows.h>
#include <mmsystem.h>

// OFFSET: 0x00871FD0
// FUNCTION: fn_11112
UIDescriptRaceText::~UIDescriptRaceText() {
}

// OFFSET: 0x0086D060
// FUNCTION: fn_11041
UIDescriptRace::UIDescriptRace(int race) : m_race(race), m_frameIndex(0) {
  this->m_frameTick = timeGetTime();
  if (race == 0) {
    this->m_noRace = true;
  } else {
    this->m_noRace = false;
  }
}

// OFFSET: 0x008861C0
// FUNCTION: fn_11323
void UIDescriptRace::OnCreate(int, int) {
  this->SendMsg(nullptr, UM_SETSTATE, this->m_noRace, 0, 0, 0);
}

// OFFSET: 0x008985D0
// FUNCTION: fn_11548
int UIDescriptRace::SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) {
  if (message == UM_SETSTATE && (this->m_race != CREATION_RACE_DORAM || g_session.m_makeableDoram)) {
    if (argument1) {
      this->m_noRace = 1;
      this->SetBitmap(
        this->m_race != CREATION_RACE_DORAM ? "유저인터페이스\\make_character_ver2\\img_human_on.bmp" : "유저인터페이스\\make_character_ver2\\img_doram_on.bmp",
        BUTTON_STATE_NORMAL, 0
      );
      return 0;
    }

    this->m_noRace = 0;
    if (this->m_race == CREATION_RACE_DORAM) {
      this->SetBitmap("유저인터페이스\\make_character_ver2\\img_doram_off.bmp", BUTTON_STATE_NORMAL, 0);
      return 0;
    }

    this->SetBitmap("유저인터페이스\\make_character_ver2\\img_human_off.bmp", BUTTON_STATE_NORMAL, 0);
  }

  return 0;
}

// OFFSET: 0x00870980
// FUNCTION: fn_51280
UIDescriptRace::~UIDescriptRace() = default;
