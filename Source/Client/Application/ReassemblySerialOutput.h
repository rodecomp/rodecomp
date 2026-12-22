#ifndef RAGNAROK_SOURCE_CLIENT_APPLICATION_REASSEMBLYSERIALOUTPUT_H
#define RAGNAROK_SOURCE_CLIENT_APPLICATION_REASSEMBLYSERIALOUTPUT_H

class CDCBitmap;

// VTABLE: vt_00243
class CReassemblySerialOutput {
public:
  CReassemblySerialOutput();
  virtual ~CReassemblySerialOutput();

  static bool CreateInstance();
  static void DestroyInstance();

  void Draw(int x, int y);

  /* 0004 */ bool m_isValid;
  /* 0008 */ CDCBitmap* m_bitmap;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CReassemblySerialOutput) == 12);
#endif

extern CReassemblySerialOutput* g_reassemblySerialOutput;

#endif
