#include "Utility/Lexicon/LexiconBoundary.h"

#include "Utility/Lexicon/LexiconSerializer.h"
#include "File/File.h"

#include <cstring>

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

// INLINED
static bool HaveType(const std::uint32_t* table, unsigned char ch, std::uint32_t type) {
  return table[ch] & type ? true : false;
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

// INLINED
LexiconBoundary::LexiconBoundary() {
  this->serializer = nullptr;
}

// OFFSET: 0x00AC3D90
// FUNCTION: fn_45870
LexiconBoundary::~LexiconBoundary() {
  delete this->serializer;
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

// INLINED
static __forceinline std::uint32_t InsertSubWord(LexiconSerializer* lexicon, LexiconNode* node, unsigned char length, std::uint32_t start) {
  LexiconNode* walk = node;
  unsigned char index;
  std::uint32_t next = start;
  bool endWord = false;

  lexicon->buffer[next++] = length;

  for (index = 0; index < length; index++) {
    lexicon->buffer[next++] = walk->value;
    if ((endWord = walk->terminal) == true) {
      lexicon->buffer[next++] = 2;
    }
    walk = walk->child;
  }
  if (walk) {
    if (static_cast<unsigned int>(lexicon->buffer[next - 1]) < 0x20) {
      lexicon->buffer[next - 1] |= 4;
    } else {
      lexicon->buffer[next++] = 4;
    }
    next = lexicon->Serialize(walk, next, endWord);
  }
  return next;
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
      next = InsertSubWord(this, walk, subWordLength, next);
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
