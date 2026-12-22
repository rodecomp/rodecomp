#ifndef RAGNAROK_SOURCE_CONTENTS_MOVIES_OPENINGMOVIE_H
#define RAGNAROK_SOURCE_CONTENTS_MOVIES_OPENINGMOVIE_H

#include "Resource/Audio/BinkRuntime.h"

class COpeningMovie {
public:
  COpeningMovie();
  void WaitMicroseconds(int microseconds);
  int HandleCommand(unsigned short command);
  int Close();
  int Open();
  void Play(int skipSeen);
  void Pause(int pause);
  int LoadMode();
  int SaveMode();

  /* 0000 */ BinkHandle* m_handle;
  /* 0004 */ int unknown_0004;
  /* 0008 */ bool m_playing;
  /* 000C */ int m_mode;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(COpeningMovie) == 0x10);
#endif

#endif
