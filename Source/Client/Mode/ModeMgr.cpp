#include "Client/Mode/ModeMgr.h"
#include "Client/Mode/ModeMessage.h"

#include "Client/Mode/CGameMode.h"
#include "Client/Mode/CLoginMode.h"
#include "Contents/Actors/Pc.h"

#include <cstring>

// STATIC: 0x013495b8
// GLOBAL: gl_24475
CModeMgr g_modeMgr = {1};

// OFFSET: 0x00AD6450
// FUNCTION: fn_17831
CGameMode* CModeMgr::GetGameMode() {
  return this->state == MT_GAME ? static_cast<CGameMode*>(this->currentMode) : nullptr;
}

// OFFSET: 0x00AD6460
// FUNCTION: fn_17832
CLoginMode* CModeMgr::GetLoginMode() {
  return this->state == MT_LOGIN ? static_cast<CLoginMode*>(this->currentMode) : nullptr;
}

// OFFSET: 0x00AD6470
// FUNCTION: fn_51936
CPlayer* CModeMgr::GetPlayer() {
  CGameMode* mode = this->GetGameMode();
  return mode ? mode->Player() : nullptr;
}

// OFFSET: 0x00AD6490
// FUNCTION: fn_51937
CWorld* CModeMgr::GetWorld() {
  CGameMode* mode = this->GetGameMode();
  return mode ? mode->scene : nullptr;
}

// OFFSET: 0x00AD64E0
// FUNCTION: fn_52134
bool CModeMgr::IsPlayerState(int value) {
  CGameMode* mode = this->GetGameMode();
  if (mode) {
    CPlayer* player = mode->Player();
    if (player) {
      return value == player->render.state;
    }
  }

  return false;
}

// OFFSET: 0x00AD6820
// FUNCTION: fn_17846
void CModeMgr::Run(int mode, const char* name) {
  this->state = mode;
  this->nextState = mode;
  std::strcpy(this->modeName, name);
  std::strcpy(this->nextModeName, name);
  while (this->running && !g_modalImmediate) {
    this->state = this->nextState;
    std::strcpy(this->modeName, this->nextModeName);
    switch (this->state) {
    case MT_LOGIN:
      this->currentMode = new CLoginMode();
      break;
    case MT_GAME:
      this->currentMode = new CGameMode();
      break;
    }

    this->currentMode->Initialize(this->modeName);
    this->currentMode->Run();
    this->currentMode->End();
    delete this->currentMode;
    this->currentMode = nullptr;
  }
}

// OFFSET: 0x00AD66D0
// FUNCTION: fn_17835
void CMode::OnChangeState(int) {
}

// OFFSET: 0x00AD66E0
// FUNCTION: fn_17836
void CMode::End() {
}

// OFFSET: 0x00AD66F0
// FUNCTION: fn_17837
void CMode::Initialize(const char*) {
}

// OFFSET: 0x00AD6700
// FUNCTION: fn_17838
void CMode::OnUpdateEx(int) {
}

// OFFSET: 0x00AD6720
// FUNCTION: fn_17840
void CMode::Update() {
}

// OFFSET: 0x00AD6710
// FUNCTION: fn_17839
int CMode::Run() {
  return 0;
}
