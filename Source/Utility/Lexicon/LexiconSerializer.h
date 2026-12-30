#ifndef RAGNAROK_SOURCE_UTILITY_LEXICON_LEXICONSERIALIZER_H
#define RAGNAROK_SOURCE_UTILITY_LEXICON_LEXICONSERIALIZER_H

#include <cstdint>

struct LexiconNode {
  /* 0000 */ unsigned char value;
  /* 0001 */ bool terminal;
  /* 0002 */ unsigned char padding_0002[2];
  /* 0004 */ LexiconNode* sibling;
  /* 0008 */ LexiconNode* child;
};

struct LexiconHeader {
  /* 0000 */ unsigned char padding_0000[0x100];
  /* 0100 */ unsigned char marker;
  /* 0101 */ unsigned char majorVersion;
  /* 0102 */ unsigned char minorVersion;
  /* 0103 */ unsigned char padding_0103;
  /* 0104 */ std::uint32_t wordCount;
  /* 0108 */ std::uint32_t nodeCount;
  /* 010C */ std::uint32_t total;
  /* 0110 */ std::uint32_t size;
  /* 0114 */ unsigned char loaded;
};

struct LexiconSerializer {
  LexiconSerializer();
  ~LexiconSerializer();

  /* 0000 */ LexiconNode* root;
  /* 0004 */ int wordCount;
  /* 0008 */ int nodeCount;
  /* 000C */ std::uint32_t serializedSize;
  /* 0010 */ unsigned char* buffer;
  /* 0014 */ LexiconHeader header;

  bool Load(const char* path);
  bool Save(const char* path);
  bool Insert(const unsigned char* word, unsigned int length);
  void Destroy(LexiconNode* node);
  unsigned char UnbranchedLength(const LexiconNode* node) const;
  int SiblingCount(const LexiconNode* node) const;
  std::uint32_t SerializeUnbranched(LexiconNode* node, unsigned char length, std::uint32_t start);
  void Serialize();
  bool Contains(const char* text) const;
  std::uint32_t Serialize(LexiconNode* node, std::uint32_t offset, bool terminal);
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(LexiconNode) == 12);
static_assert(sizeof(LexiconHeader) == 0x118);
static_assert(sizeof(LexiconSerializer) == 300);
#endif

#endif
