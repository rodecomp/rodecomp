#include "Client/Application/GitRevisionOutput.h"
#include "Render/DeviceContext/DCBitmap.h"
#include "Render/Text/TextContext.h"

#include <cstring>
#include <new>

// GLOBAL: gl_30462
CGitRevisionOutput* g_gitRevisionOutput;

constexpr int REVISION_BITMAP_WIDTH = 310;
constexpr int REVISION_BITMAP_HEIGHT = 15;

// OFFSET: 0x00642580
// FUNCTION: fn_52136
CGitRevisionOutput::CGitRevisionOutput() : m_bitmap(nullptr) {
  this->m_isValid = false;
  this->m_bitmap = CreateBitmapDC(REVISION_BITMAP_WIDTH, REVISION_BITMAP_HEIGHT, false);
  this->m_bitmap->Fill(nullptr, 0xFFFF00FF);

  TextContext context(*this->m_bitmap);
  context.SetFont(0, 12, 0, 0);
  context.SetBackgroundMode(TRANSPARENT);

  char revision[MAX_PATH];
  memset(revision, 0, sizeof(revision));
  strncpy_s(revision, sizeof(revision), "f1ba2ef88470b435d29c2af87cc553e4d6cf0b8c", sizeof(revision));

  context.SetColor(RGB(0, 0, 0));
  for (int x = -2; x <= 2; ++x) {
    for (int y = -2; y <= 2; ++y) {
      context.Draw(x + 1, y + 1, revision, static_cast<int>(std::strlen(revision)));
    }
  }

  context.SetColor(RGB(255, 255, 255));
  context.Draw(1, 1, revision, static_cast<int>(std::strlen(revision)));
  this->m_isValid = true;
}

// OFFSET: 0x00642710
// FUNCTION: fn_52689
CGitRevisionOutput::~CGitRevisionOutput() {
  if (this->m_bitmap) {
    delete this->m_bitmap;
    this->m_bitmap = nullptr;
  }
}

// OFFSET: 0x00642770
// FUNCTION: fn_52137
bool CGitRevisionOutput::CreateInstance() {
  if (g_gitRevisionOutput) {
    return false;
  }

  g_gitRevisionOutput = new (std::nothrow) CGitRevisionOutput;
  if (!g_gitRevisionOutput) {
    return false;
  }

  if (!g_gitRevisionOutput->m_isValid) {
    delete g_gitRevisionOutput;
    g_gitRevisionOutput = nullptr;
    return false;
  }

  return true;
}

// OFFSET: 0x00642960
// FUNCTION: fn_52138
void CGitRevisionOutput::DestroyInstance() {
  if (g_gitRevisionOutput) {
    delete g_gitRevisionOutput;
    g_gitRevisionOutput = nullptr;
  }
}

// OFFSET: 0x00642980
// FUNCTION: fn_52139
void CGitRevisionOutput::Draw(int x, int y) {
  if (this) {
    this->m_bitmap->Draw(x, y, REVISION_BITMAP_WIDTH, REVISION_BITMAP_HEIGHT, 0xFFFFFFFF);
  }
}
