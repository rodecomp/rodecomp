#include "Client/Input/VietnameseIme.h"
#include "Client/Input/VietnameseInput.h"
#include "Client/Application/ApplicationWindow.h"

// OFFSET: 0x00AFB740
// FUNCTION: fn_52001
CVietnameseIme::CVietnameseIme(HWND window) {
  this->m_window = window;
  this->m_input = nullptr;
  this->m_lastCharacter = 0;
  this->m_enabled = 0;
}

// OFFSET: 0x00AFB760
// FUNCTION: fn_52003
CVietnameseIme::CVietnameseIme() {
  this->m_window = nullptr;
  this->m_input = nullptr;
  this->m_lastCharacter = 0;
  this->m_enabled = 0;
}

// OFFSET: 0x00AFB780
// FUNCTION: fn_18306
void ImeHelperNoop() {
}

// OFFSET: 0x00AFB790
// FUNCTION: fn_51161
int CVietnameseIme::ChangeMode(int type) {
  if (this->m_input) {
    return this->m_input->ChangeMode(type);
  }

  return 0;
}

// OFFSET: 0x00AFB7B0
// FUNCTION: fn_51162
void CVietnameseIme::ReplaceCharacter(int character) {
  if (this->m_lastBytes[1]) {
    SendMessageA(this->m_window, WM_USER + 100, 8, 1);
  }

  SendMessageA(this->m_window, WM_USER + 100, 8, 1);
  this->OutputCharacter(character);
}

// OFFSET: 0x00AFB800
// FUNCTION: fn_51163
void CVietnameseIme::ReplaceComposed(int character) {
  if (this->m_lastBytes[1]) {
    SendMessageA(this->m_window, WM_USER + 100, 8, 1);
  }

  SendMessageA(this->m_window, WM_USER + 100, 8, 1);
  this->OutputCharacter(character);
}

// OFFSET: 0x00AFB850
// FUNCTION: fn_51164
void CVietnameseIme::Release() {
  if (this->m_input) {
    this->m_input->Release();
    delete this->m_input;
  }
}

// OFFSET: 0x00AFB870
// FUNCTION: fn_51165
std::uint16_t CVietnameseIme::ComposeKey(char key, int) {
  unsigned short output = 0xFFFF;
  int replaced = 1;
  const int state = this->m_input->Compose(key, &output, &replaced);
  if (state == VIETNAMESE_COMPOSE_MODIFYING) {
    if (replaced == 1) {
      this->OutputCharacter(output);
    } else {
      this->ReplaceCharacter(output);
    }
  } else if (state != VIETNAMESE_COMPOSE_BASE_PENDING) {
    if (state == VIETNAMESE_COMPOSE_IDLE) {
      this->ReplaceComposed(output);
      this->OutputCharacter(key);
    }
  }

  return this->m_result;
}

// OFFSET: 0x00AFB970
// FUNCTION: fn_51166
int CVietnameseIme::Initialize(HWND__* window, int language, int type) {
  this->m_window = window;
  if (language == 102) {
    if (this->m_input) {
      delete this->m_input;
    }
    this->m_input = new CVietnameseInput;
  }

  if (this->m_input) {
    return this->m_input->SetMode(type);
  }

  return 0;
}

// OFFSET: 0x00AFBA20
// FUNCTION: fn_51167
int CVietnameseIme::ProcessKey(char key) {
  if (this->m_enabled && this->m_input->IsComposeKey(key)) {
    return 1;
  }

  this->OutputCharacter(key);
  return 0;
}

// OFFSET: 0x00AFBA70
// FUNCTION: fn_51168
void CVietnameseIme::OutputCharacter(int character) {
  SendMessageA(this->m_window, WM_USER + 100, character, 1);
  this->m_lastCharacter = character;
}

// OFFSET: 0x00AFBAA0
// FUNCTION: fn_51169
void CVietnameseIme::OnKeyDown(int key) {
  switch (key) {
  case VK_CONTROL:
    this->m_controlDown = 1;
    break;
  case VK_MENU:
    this->m_altDown = 1;
    break;
  }
}

// OFFSET: 0x00AFBAD0
// FUNCTION: fn_51170
void CVietnameseIme::OnKeyUp(int key) {
  if (this->m_controlDown && this->m_altDown) {
    this->m_enabled = !this->m_enabled;
  }

  switch (key) {
  case VK_CONTROL:
    this->m_controlDown = 0;
    break;
  case VK_MENU:
    this->m_altDown = 0;
    break;
  }
}

// OFFSET: 0x00AFBB10
// FUNCTION: fn_51172
void CVietnameseIme::Reset() {
  if (this->m_input) {
    this->m_input->Reset(1);
  }
}

// OFFSET: 0x00AFBB20
// FUNCTION: fn_18307
TELEXInputMode::TELEXInputMode() {
}

// OFFSET: 0x00AFC1F0
// FUNCTION: fn_18317
VNIInputMode::VNIInputMode() {
}

