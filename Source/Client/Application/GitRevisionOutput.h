#ifndef RAGNAROK_SOURCE_CLIENT_APPLICATION_GITREVISIONOUTPUT_H
#define RAGNAROK_SOURCE_CLIENT_APPLICATION_GITREVISIONOUTPUT_H

#include "Render/DeviceContext/DCBitmap.h"

// VTABLE: vt_00293
class CGitRevisionOutput {
public:
  CGitRevisionOutput();
  // INLINED
  virtual ~CGitRevisionOutput() {
    if (this->m_bitmap) {
      delete this->m_bitmap;
      this->m_bitmap = nullptr;
    }
  }

  static bool CreateInstance();
  static void DestroyInstance();

  void Draw(int x, int y);

  /* 0004 */ bool m_isValid;
  /* 0008 */ CDCBitmap* m_bitmap;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CGitRevisionOutput) == 12);
#endif

extern CGitRevisionOutput* g_gitRevisionOutput;

#endif
