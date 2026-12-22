#include "Client/Application/ReassemblySerialOutput.h"
#include "Render/DeviceContext/DCBitmap.h"
#include "Render/Text/TextContext.h"

#include <cstring>
#include <new>

// GLOBAL: gl_30453
CReassemblySerialOutput* g_reassemblySerialOutput;

constexpr int SERIAL_BITMAP_WIDTH = 310;
constexpr int SERIAL_BITMAP_HEIGHT = 15;

// OFFSET: 0x00611B90
// FUNCTION: fn_51969
CReassemblySerialOutput::CReassemblySerialOutput() : m_bitmap(nullptr) {
  this->m_isValid = false;
  this->m_bitmap = CreateBitmapDC(SERIAL_BITMAP_WIDTH, SERIAL_BITMAP_HEIGHT, false);
  this->m_bitmap->Fill(nullptr, 0xFFFF00FF);

  TextContext context(*this->m_bitmap);
  const char* const serial = "XXXXXXX-XXXXXXX-XXXXXXX-XXXXXXX-XXXXXXX";
  const int length = static_cast<int>(std::strlen(serial));
  context.SetFont(0, 12, 0, 0);
  context.SetBackgroundMode(TRANSPARENT);
  context.SetColor(RGB(0, 0, 0));
  for (int x = -2; x <= 2; ++x) {
    for (int y = -2; y <= 2; ++y) {
      context.Draw(x + 1, y + 1, serial, length);
    }
  }

  context.SetColor(RGB(255, 255, 255));
  context.Draw(1, 1, serial, length);
  this->m_isValid = true;
}

// OFFSET: 0x00611CA0
// FUNCTION: fn_51963
CReassemblySerialOutput::~CReassemblySerialOutput() {
  if (this->m_bitmap) {
    delete this->m_bitmap;
    this->m_bitmap = nullptr;
  }
}

// OFFSET: 0x00611D00
// FUNCTION: fn_51964
bool CReassemblySerialOutput::CreateInstance() {
  if (g_reassemblySerialOutput) {
    return false;
  }

  g_reassemblySerialOutput = new (std::nothrow) CReassemblySerialOutput;
  if (!g_reassemblySerialOutput) {
    return false;
  }

  if (!g_reassemblySerialOutput->m_isValid) {
    delete g_reassemblySerialOutput;
    g_reassemblySerialOutput = nullptr;
    return false;
  }

  return true;
}

// OFFSET: 0x00611E80
// FUNCTION: fn_51965
void CReassemblySerialOutput::DestroyInstance() {
  if (g_reassemblySerialOutput) {
    delete g_reassemblySerialOutput;
    g_reassemblySerialOutput = nullptr;
  }
}

// OFFSET: 0x00611EA0
// FUNCTION: fn_51966
void CReassemblySerialOutput::Draw(int x, int y) {
  if (this) {
    this->m_bitmap->Draw(x, y, SERIAL_BITMAP_WIDTH, SERIAL_BITMAP_HEIGHT, 0xFFFFFFFF);
  }
}
