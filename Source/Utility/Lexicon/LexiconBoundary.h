#ifndef RAGNAROK_SOURCE_UTILITY_LEXICON_LEXICONBOUNDARY_H
#define RAGNAROK_SOURCE_UTILITY_LEXICON_LEXICONBOUNDARY_H

#include <cstdint>

struct LexiconSerializer;

struct LexiconBoundary {
  LexiconBoundary();

  ~LexiconBoundary();

  /* 0000 */ LexiconSerializer* serializer;
  /* 0004 */ std::uint32_t flags[256];

  std::uint32_t GetFlags(unsigned char character) const;
  bool HasFlag(unsigned char character, std::uint32_t mask) const;
  bool InitializeLexicon();
  unsigned int SegmentText(const unsigned char* text, int length, unsigned char* lengths, unsigned int capacity, unsigned int options);
  bool IsBreakForbidden(unsigned char previous, unsigned char current, unsigned char options) const;
  int MatchLexicon(const unsigned char* data, const unsigned char* begin, const unsigned char* text, const unsigned char* end, int options);
};

extern std::uint32_t g_lexiconByteClasses[256];
extern LexiconBoundary g_lexiconBoundary;

#endif
