#ifndef RAGNAROK_SOURCE_CONTENTS_TABLES_FORBIDDENWORDS_H
#define RAGNAROK_SOURCE_CONTENTS_TABLES_FORBIDDENWORDS_H

#include <string>
#include <vector>

struct ForbiddenWord {
  /* 0000 */ const char* text;

  // INLINED
  explicit ForbiddenWord(const char* value) : text(value) {}

  explicit ForbiddenWord(char* value);

  // INLINED
  ForbiddenWord(const ForbiddenWord& other) noexcept : text(other.text) {}
};

struct ForbiddenWords {
  /* 0000 */ std::vector<ForbiddenWord> words;

  ForbiddenWords();
  ~ForbiddenWords();
  bool Load(const char* name);
  void Add(char* token);
  bool Allows(const char* text) const;
  bool Contains(const char* text) const;
  bool CheckAndMask(char* text) const;
  void Mask(char* text, std::string* value = nullptr) const;
};

static_assert(sizeof(ForbiddenWords) == 0xC);

extern ForbiddenWords g_forbiddenWords;

#endif
