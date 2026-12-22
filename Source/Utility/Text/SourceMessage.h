#ifndef RAGNAROK_SOURCE_UTILITY_TEXT_SOURCEMESSAGE_H
#define RAGNAROK_SOURCE_UTILITY_TEXT_SOURCEMESSAGE_H

#include <string>

struct SourceMessage {
  /* 0000 */ int line;
  /* 0004 */ std::string file;
  /* 001C */ std::string text;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(SourceMessage) == 0x34);
#endif

const char* FormatSourceMessage(const SourceMessage& message);

#endif
