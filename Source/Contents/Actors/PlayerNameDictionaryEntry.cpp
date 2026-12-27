#include "Contents/Actors/PlayerNameDictionary.h"

#include <windows.h>
#include <timeapi.h>

// OFFSET: 0x0060B650
// FUNCTION: fn_04266
bool CPlayerNameDictionary::Entry::IsExpired() const {
  return this->tick + 600000u < timeGetTime();
}
