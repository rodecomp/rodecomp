#include "Utility/Lexicon/LexiconBoundary.h"

#include "Utility/Lexicon/LexiconMatcher.h"
#include "Utility/Lexicon/LexiconSerializer.h"
#include "File/File.h"

#include <cstdio>
#include <cstring>

// GLOBAL: gl_30412
static std::uint32_t thaiUnicodeTypes[96] = {
  0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x111, 0x111,
  0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x91, 0x11, 0x91, 0x11, 0x91,
  0x11, 0x11, 0x11, 0x11, 0x111, 0x11, 0x111, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1010,
  0x10, 0x290, 0x10, 0x10, 0x290, 0x290, 0x290, 0x290, 0x310, 0x310, 0x310, 0x1000, 0x1000, 0x0, 0x0, 0x10,
  0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x2010, 0x410, 0x410, 0x410, 0x410, 0x410, 0x2010, 0x10, 0x10,
  0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x12, 0x1010, 0x1010, 0x310, 0x310, 0x310, 0x20,
};

// GLOBAL: gl_24545
std::uint32_t g_lexiconByteClasses[256] = {
  0,        0,        0,         0,        0,        0,        0,        0,        0,        0,         0,         0,        0,        0,        0,
  0,        0,        0,         0,        0,        0,        0,        0,        0,        0,         0,         0,        0,        0,        0,
  0,        0,        0x1000000, 0x400,    0x400,    0x400,    0x400,    0x400,    0x400,    0x400,     0x10,      0x20,     0x400,    0x400,    0x400,
  0x400,    0x404,    0x400,     0x10002,  0x10002,  0x10002,  0x10002,  0x10002,  0x10002,  0x10002,   0x10002,   0x10002,  0x10002,  0x400,    0x400,
  0x10,     0x400,    0x20,      0x40,     0x400,    0x100002, 0x100002, 0x100002, 0x100002, 0x100002,  0x100002,  0x100002, 0x100002, 0x100002, 0x100002,
  0x100002, 0x100002, 0x100002,  0x100002, 0x100002, 0x100002, 0x100002, 0x100002, 0x100002, 0x100002,  0x100002,  0x100002, 0x100002, 0x100002, 0x100002,
  0x100002, 0x10,     0x400,     0x20,     0x400,    0x400,    0x400,    0x200002, 0x200002, 0x200002,  0x200002,  0x200002, 0x200002, 0x200002, 0x200002,
  0x200002, 0x200002, 0x200002,  0x200002, 0x200002, 0x200002, 0x200002, 0x200002, 0x200002, 0x200002,  0x200002,  0x200002, 0x200002, 0x200002, 0x200002,
  0x200002, 0x200002, 0x200002,  0x10,     0x400,    0x20,     0x400,    0,        0x20001,  0x101,     0x101,     0x101,    0x101,    0x400,    0x8101,
  0x8101,   0x8101,   0x8101,    0x4101,   0x8101,   0x8101,   0x8101,   0x8101,   0x4101,   0x20001,   0x414,     0x424,    0x414,    0x424,    0x400,
  0x400,    0x400,    0x4101,    0x4101,   0x4101,   0x8101,   0x8101,   0x8101,   0x8101,   0x4101,    0x1000000, 0x20001,  0x20001,  0x20001,  0x20001,
  0x20001,  0x20001,  0x20001,   0x20001,  0x20001,  0x20001,  0x20001,  0x20001,  0x20001,  0x20001,   0x20001,   0x20001,  0x20001,  0x20001,  0x20001,
  0x20001,  0x20001,  0x20001,   0x20001,  0x20001,  0x20001,  0x20001,  0x20001,  0x20001,  0x20001,   0x20001,   0x20001,  0x20001,  0x20001,  0x20001,
  0x20001,  0x20001,  0x20001,   0x20001,  0x20001,  0x20001,  0x20001,  0x20001,  0x20001,  0x20001,   0x20001,   0x20001,  0x201,    0x2001,   0x4101,
  0x2001,   0x2001,   0x101,     0x101,    0x101,    0x101,    0x101,    0x101,    0x4101,   0x2000000, 0x400,     0,        0,        0x400,    0x1001,
  0x1001,   0x1001,   0x1001,    0x1001,   0x2001,   0x1,      0x4101,   0x8101,   0x8101,   0x8101,    0x8101,    0x4101,   0x4101,   0x4101,   0x400,
  0x10001,  0x10001,  0x10001,   0x10001,  0x10001,  0x10001,  0x10001,  0x10001,  0x10001,  0x400,     0x400,     0x101,    0x101,    0x101,    0,
  0,
};

struct ThaiUnicodeTypes {
  void Initialize();
  bool IsThai(unsigned int ch) const;
  std::uint32_t Type(unsigned char ch) const;

  /* 0000 */ std::uint32_t types[96];
};

// OFFSET: 0x00AC4B50
// FUNCTION: fn_51576
void ThaiUnicodeTypes::Initialize() {
  std::memcpy(this->types, thaiUnicodeTypes, sizeof(this->types));
}

// OFFSET: 0x00AC4C00
// FUNCTION: fn_51584
bool ThaiUnicodeTypes::IsThai(unsigned int ch) const {
  return (ch & 0xFF00) == 0x0E00;
}

// OFFSET: 0x00AC4D20
// FUNCTION: fn_51614
std::uint32_t ThaiUnicodeTypes::Type(unsigned char ch) const {
  return thaiUnicodeTypes[ch];
}

// INLINED
static std::uint32_t CharacterType(const std::uint32_t* table, unsigned char ch) {
  return table[ch];
}

// INLINED
static bool HaveType(const std::uint32_t* table, unsigned char ch, std::uint32_t type) {
  return (table[ch] & type) != 0;
}

// OFFSET: 0x00AC4E90
// FUNCTION: fn_52727
std::uint32_t LexiconBoundary::GetFlags(unsigned char character) const {
  return this->flags[character];
}

// OFFSET: 0x00AC4EA0
// FUNCTION: fn_17634
bool LexiconBoundary::Matches(unsigned char previous, unsigned char current, unsigned char options) const {
  if (previous == 0xDD) {
    return true;
  }

  if (HaveType(this->flags, previous, 0x1) && HaveType(this->flags, current, 0x2100)) {
    return true;
  }

  if (current == 32) {
    return true;
  } else if (previous == 32) {
    return false;
  }

  if ((options & 2) != 0) {
    if ((HaveType(this->flags, previous, 0x470) ? 1 : 0) != (HaveType(this->flags, current, 0x470) ? 1 : 0)) {
      return false;
    }

    return (HaveType(this->flags, previous, 0x1000) && HaveType(this->flags, current, 0x1)) ||
           (HaveType(this->flags, previous, 0x470) && HaveType(this->flags, current, 0x470)) ||
           (HaveType(this->flags, previous, 0x2) && HaveType(this->flags, current, 0x2));
  } else {
    if (HaveType(this->flags, current, 0x10) && !HaveType(this->flags, previous, 0x10)) {
      return false;
    }

    return HaveType(this->flags, current, 0x60) || HaveType(this->flags, current, 0x40) || HaveType(this->flags, previous, 0x10) ||
           (HaveType(this->flags, previous, 0x1000) && HaveType(this->flags, current, 0x1)) ||
           (HaveType(this->flags, previous, 0x400) && HaveType(this->flags, current, 0x10002)) || HaveType(this->flags, current, 0x400);
  }

  return false;
}

// OFFSET: 0x00AC3D50
// FUNCTION: fn_45867
LexiconSerializer::LexiconSerializer() {
  this->root = nullptr;
  this->wordCount = 0;
  this->serializedSize = 0;
  this->nodeCount = 0;
  this->buffer = nullptr;
  std::memset(&this->header, 0, sizeof(this->header));
}

// OFFSET: 0x00AC3E30
// FUNCTION: fn_45871
LexiconSerializer::~LexiconSerializer() {
  if (this->buffer != nullptr) {
    delete this->buffer;
  }
  this->Destroy(this->root);
}

// OFFSET: 0x00AC3D30
// FUNCTION: fn_17627
LexiconBoundary::LexiconBoundary() {
  this->serializer = nullptr;
}

// OFFSET: 0x00AC3D90
// FUNCTION: fn_45870
LexiconBoundary::~LexiconBoundary() {
  delete this->serializer;
}

// OFFSET: 0x00AC4A20
// FUNCTION: fn_51941
bool LexiconBoundary::HasFlag(unsigned char character, std::uint32_t mask) const {
  return (this->flags[character] & mask) != 0;
}

// OFFSET: 0x00AC4A40
// FUNCTION: fn_17632
bool LexiconBoundary::InitializeLexicon() {
  delete this->serializer;
  this->serializer = new LexiconSerializer;
  this->serializer->Load("..\\ftwrk.lex");
  std::memcpy(this->flags, g_lexiconByteClasses, sizeof(this->flags));
  return this->serializer != nullptr;
}

// OFFSET: 0x00AC4050
// FUNCTION: fn_48972
unsigned int LexiconBoundary::SegmentText(const unsigned char* text, int length, unsigned char* lengths, unsigned int capacity, unsigned int options) {
  const unsigned char* data = this->serializer->buffer;
  const unsigned char* start = text;
  const unsigned char* end;
  unsigned char positions[100];
  unsigned char count, output, run;
  const unsigned char* entry;
  const unsigned char* scan;
  union {
    int offset;
    struct {
      unsigned char b0;
      unsigned char b1;
      unsigned char b2;
      unsigned char b3;
    } offsetBytes;
  } node;
  unsigned char letter;
  bool failed;
  int size;
  int index;
  unsigned int type;
  unsigned char ch;
  unsigned int thaiMask, punctuationMask, wordMask;
  const bool split = (options & 2) ? true : false;

  if (!this->serializer->buffer) {
    this->InitializeLexicon();
    data = this->serializer->buffer;
    if (!data) {
      return 0;
    }
  }

  if (capacity == 0 || !start || !lengths) {
    return 0;
  }

  const int textLength = length ? length : static_cast<int>(std::strlen(reinterpret_cast<const char*>(text)));
  end = text + textLength;

  lengths[0] = output = 0;
  node.offset = 0;

  if (split) {
    wordMask = 0x2;
    punctuationMask = 0x400 | 0x10 | 0x20 | 0x40;
    thaiMask = 0x1;
  } else {
    wordMask = 0x2 | 0x400;
    punctuationMask = 0x10 | 0x20 | 0x40;
    thaiMask = 0x1;
  }

  scan = start;
  while (*scan && *start && start < end && output < capacity) {
    positions[0] = count = run = node.offset = 0;
    failed = false;
    entry = data;
    scan = start;

  nextCharacter:
    while ((ch = *scan) && !failed) {
      type = CharacterType(this->flags, ch);
      if ((type & thaiMask) || (*scan == '.' && run != 0 && *(scan - 1) > 0x7F)) {
        goto matchThai;
      } else if (type & wordMask) {
        if (run) {
          goto storeLength;
        }
        if (lengths[output]) {
          lengths[++output] = 0;
        }
        do {
          ++scan;
          ++run;
        } while (scan < end && HaveType(this->flags, *scan, wordMask));
        goto collectSpaces;
      } else if (type & punctuationMask) {
        const unsigned int current = type;
        if (run) {
          goto storeLength;
        }
        if (lengths[output]) {
          lengths[++output] = 0;
        }
        do {
          ++scan;
          ++run;
        } while (scan < end && HaveType(this->flags, *scan, current));
        goto collectSpaces;
      } else if (type & 0x10) {
        if (run) {
          goto storeLength;
        }
        if (lengths[output]) {
          lengths[++output] = 0;
        }
        do {
          ++scan;
          ++run;
        } while (scan < end && HaveType(this->flags, *scan, 0x10));
        goto nextCharacter;
      } else if (type & 0x20) {
        while (scan < end && (0x20 & CharacterType(this->flags, *scan))) {
          ++scan;
          ++run;
        }
        goto collectSpaces;
      } else if (ch == ' ') {
        ++scan;
        ++run;
        if (*scan == 0xE6 && scan > text + 1 && (CharacterType(this->flags, *(scan - 2)) & 0x1)) {
          ++scan;
          ++run;
        }
      collectSpaces:
        while (*scan == ' ') {
          ++scan;
          ++run;
        }
        if (run) {
          goto storeLength;
        }
      } else if (ch == 0xE6) {
        ++scan;
        ++run;
        goto collectSpaces;
      } else if (ch < 0x20) {
        if (run) {
          goto storeLength;
        }
        if (lengths[output]) {
          lengths[++output] = 0;
        }
        if (*scan == '\r' && scan + 1 < end && *(scan + 1) == '\n') {
          scan += 2;
          run += 2;
        } else {
          scan++;
          run++;
        }
        if (run) {
          goto storeLength;
        }
      } else {
        scan++;
        run++;
        goto nextCharacter;
      }

    matchThai:
      if (*entry & 0x40) {
        break;
      }

      node.offsetBytes.b2 = *entry++ & 0x3F;
      node.offsetBytes.b1 = *entry++;
      node.offsetBytes.b0 = *entry++;
      if ((size = data[node.offset]) < 0x20 && data[node.offset + 1] == *scan) {
        ++node.offset;
        for (index = 0; index < size; index++) {
          if (data[node.offset++] != *scan) {
            failed = true;
            break;
          } else {
            run++;
            scan++;
            const unsigned char mark = data[node.offset];
            if (mark < 0x20) {
              if ((mark & 2) && !HaveType(this->flags, *scan, 0x100)) {
                positions[count++] = run;
                positions[count] = 0;
              }
              if (mark & 4) {
                entry = data + node.offset + 1;
                break;
              }
              node.offset++;
            }
          }
        }
      } else if ((letter = data[node.offset]) < *scan) {
      } else if (letter == *scan) {
        ++run;
        ++scan;
        if ((data[node.offset + 1] & 0x80) && !HaveType(this->flags, *scan, 0x100)) {
          positions[count++] = run;
          positions[count] = 0;
        }
        entry = data + node.offset + 1;
      } else {
        break;
      }
    }

    if (count) {
      int weight, candidate = count;
      int longest, best, chosen;
      longest = best = chosen = 0;

      if (count == 1 && this->MatchLexicon(data, start, start + positions[0], end, 0) == 0) {
        best = positions[0];
        for (candidate = 1; candidate < positions[count - 1]; candidate++) {
          const unsigned char* const candidateEnd = start + candidate;
          weight = this->MatchLexicon(data, start, candidateEnd, end, 0);
          if (weight + candidate > best) {
            positions[0] = static_cast<unsigned char>(candidate);
            chosen = 0;
            break;
          }
        }
      } else {
        for (candidate = count - 1; candidate >= 0; candidate--) {
          weight = this->MatchLexicon(data, start, start + positions[candidate], end, 0);
          if (
            weight + positions[candidate] > best ||
            (weight + positions[candidate] == best && (weight > positions[candidate] ? weight : positions[candidate]) <= longest)
          ) {
            best = (weight > 1 ? weight : 1) + positions[candidate];
            longest = (weight > positions[candidate] ? weight : positions[candidate]);
            chosen = candidate;
          }
        }
      }

      run = positions[chosen];
    } else {
      run = 1;
    }

    if (run == 1) {
      if (HaveType(this->flags, *start, 0x1) && start + 1 < end && *(start + 1) != 0xEC) {
        scan = start + 1;
        while (scan < end && HaveType(this->flags, *scan, 0x100 | 0x2000)) {
          ++scan;
          ++run;
        }
      } else if (*start == '\r' && start + 1 < end && *(start + 1) == '\n') {
        run = 2;
      }
    }

  storeLength:
    if (start > text && this->Matches(*(start - 1), *start, static_cast<unsigned char>(options))) {
      if (output && lengths[output] == 0) {
        lengths[output - 1] += run;
      } else {
        lengths[output] += run;
      }
    } else if (start > text && (CharacterType(this->flags, *(start - 1)) & CharacterType(this->flags, *start)) &&
               ((run == 1 && !HaveType(this->flags, *start, 0x10) &&
                 !(HaveType(this->flags, *start, 0x1000) && start + 1 < end && HaveType(this->flags, *(start + 1), 0x1))) ||
                (lengths[output] == 1 || (output && lengths[output] == 0 && lengths[output - 1] == 1)))) {
      unsigned char& current = lengths[output];
      if (current) {
        current += run;
      } else {
        lengths[output - 1] += run;
      }
    } else {
      if (lengths[output]) {
        ++output;
      }
      lengths[output] = run;
    }

    start += run;
    scan = start;

    if (output == capacity) {
      lengths[output] = 0;
      break;
    }
  }

  if (lengths[output]) {
    ++output;
  }
  unsigned char* const last = lengths + output;
  *last = 0;

  return static_cast<unsigned int>(last - lengths);
}

// OFFSET: 0x00AC3FF0
// FUNCTION: fn_17630
void LexiconSerializer::Destroy(LexiconNode* node) {
  if (node != nullptr) {
    this->Destroy(node->child);
    this->Destroy(node->sibling);
    delete node;
  }
}

// OFFSET: 0x00AC3FC0
// FUNCTION: fn_45868
unsigned char LexiconSerializer::UnbranchedLength(const LexiconNode* node) const {
  unsigned char length = 0;
  for (; node != nullptr && node->sibling == nullptr; node = node->child) {
    ++length;
  }
  return length;
}

// OFFSET: 0x00AC4030
// FUNCTION: fn_45869
int LexiconSerializer::SiblingCount(const LexiconNode* node) const {
  int count = 0;
  for (; node != nullptr; node = node->sibling) {
    ++count;
  }
  return count;
}

// OFFSET: 0x00AC4B70
// FUNCTION: fn_51580
__forceinline std::uint32_t LexiconSerializer::InsertSubWord(LexiconNode* node, unsigned char length, std::uint32_t start) {
  LexiconNode* walk = node;
  unsigned char index;
  std::uint32_t next = start;
  bool endWord = false;

  this->buffer[next++] = length;

  for (index = 0; index < length; index++) {
    this->buffer[next++] = walk->value;
    if ((endWord = walk->terminal) == true) {
      this->buffer[next++] = 2;
    }
    walk = walk->child;
  }
  if (walk) {
    if (static_cast<unsigned int>(this->buffer[next - 1]) < 0x20) {
      this->buffer[next - 1] |= 4;
    } else {
      this->buffer[next++] = 4;
    }
    next = this->Serialize(walk, next, endWord);
  }
  return next;
}

// OFFSET: 0x00AC4C20
// FUNCTION: fn_51588
void LexiconSerializer::Serialize() {
  if (this->buffer == nullptr) {
    this->buffer = new unsigned char[this->nodeCount * 10];
    if (this->buffer != nullptr) {
      this->serializedSize = this->Serialize(this->root, 0, false);
    }
  }
}

// OFFSET: 0x00AC4C60
// FUNCTION: fn_51878
bool LexiconSerializer::Contains(const char* text) const {
  const unsigned char* entry = this->buffer;
  const unsigned char* word = reinterpret_cast<const unsigned char*>(text);
  union {
    int offset;
    struct {
      unsigned char b0;
      unsigned char b1;
      unsigned char b2;
      unsigned char b3;
    } offsetBytes;
  } next;
  next.offset = 0;
  unsigned char index;
  unsigned char length;

  while (*word) {
  nextEntry:
    if (*entry & 0x40) {
      break;
    }

    next.offsetBytes.b2 = *entry++ & 0x3F;
    next.offsetBytes.b1 = *entry++;
    next.offsetBytes.b0 = *entry++;
    if ((length = this->buffer[next.offset]) < 0x20 && this->buffer[next.offset + 1] == *word) {
      next.offset++;
      for (index = 0; index < length; index++) {
        if (this->buffer[next.offset++] != *word) {
          return false;
        }

        word++;
        if (!*word) {
          return this->buffer[next.offset] < 0x20 && (this->buffer[next.offset] & 2);
        } else if (this->buffer[next.offset] < 0x20) {
          if (this->buffer[next.offset] & 4) {
            entry = this->buffer + next.offset + 1;
            goto nextEntry;
          } else {
            next.offset++;
          }
        }
      }
      return false;
    } else if (this->buffer[next.offset] == *word) {
      word++;
      if (!*word && (this->buffer[next.offset + 1] & 0x80)) {
        return true;
      }
      entry = this->buffer + next.offset + 1;
    }
  }

  return false;
}

// OFFSET: 0x00AC4D40
// FUNCTION: fn_17633
std::uint32_t LexiconSerializer::Serialize(LexiconNode* node, std::uint32_t offset, bool terminal) {
  std::uint32_t next, current;
  union {
    std::uint32_t value;
    struct {
      unsigned char b0;
      unsigned char b1;
      unsigned char b2;
      unsigned char b3;
    } bytes;
  } diff;
  int index, count = this->SiblingCount(node);
  LexiconNode* walk = node;

  current = offset;
  next = offset + 1 + 3 * count;

  for (index = 0; index < count; index++) {
    diff.value = next;
    this->buffer[current++] = (diff.bytes.b2 | (terminal ? 0x80 : 0));
    this->buffer[current++] = diff.bytes.b1;
    this->buffer[current++] = diff.bytes.b0;
    unsigned char subWordLength = this->UnbranchedLength(walk);
    if (subWordLength > 1) {
      next = this->InsertSubWord(walk, subWordLength, next);
    } else {
      this->buffer[next++] = walk->value;

      if (walk->child) {
        next = this->Serialize(walk->child, next, walk->terminal);
      } else {
        this->buffer[next++] = (0x40 | 0x80);
      }
    }

    walk = walk->sibling;
  }

  this->buffer[current++] = (0x40 | (terminal ? 0x80 : 0));
  return next;
}

// OFFSET: 0x00AC4FA0
// FUNCTION: fn_17635
bool LexiconSerializer::Load(const char* path) {
  bool result = false;
  CFile file;
  if (file.Open(path, 0, true, false)) {
    if (file.Read(&this->header, sizeof(this->header)) && this->header.total == this->header.nodeCount + this->header.wordCount * 2) {
      this->buffer = new unsigned char[this->header.size];
      if (this->buffer && file.Read(this->buffer, this->header.size)) {
        result = true;
        this->wordCount = this->header.wordCount;
        this->nodeCount = this->header.nodeCount;
        this->serializedSize = this->header.size;
        this->header.loaded = result;
      }
    }

    if (!result) {
      if (this->buffer) {
        delete this->buffer;
        this->buffer = nullptr;
      }

      this->header.loaded = result;
    }
  } else {
    result = false;
  }

  return result;
}

// OFFSET: 0x00AC5160
// FUNCTION: fn_52140
bool LexiconSerializer::Save(const char* path) {
  this->header.marker = 0xFF;
  this->header.majorVersion = 2;
  this->header.minorVersion = 2;
  this->header.wordCount = this->wordCount;
  this->header.nodeCount = this->nodeCount;
  this->header.total = this->nodeCount + this->wordCount * 2;
  this->header.size = this->serializedSize;
  this->header.loaded = true;

  FILE* file = std::fopen(path, "a+b");
  if (file == nullptr) {
    return false;
  }

  if (std::fwrite(&this->header, 1, sizeof(this->header), file) != sizeof(this->header) ||
      std::fwrite(this->buffer, 1, this->serializedSize, file) != this->serializedSize) {
    std::fclose(file);
    return false;
  }

  std::fclose(file);
  return true;
}
