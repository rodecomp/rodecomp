#include "Utility/Lexicon/LexiconMatcher.h"
#include "Utility/Lexicon/LexiconBoundary.h"

// OFFSET: 0x00AC48E0
// FUNCTION: fn_17631
int LexiconBoundary::MatchLexicon(const unsigned char* data, const unsigned char*, const unsigned char* text, const unsigned char* end, int) {
  const unsigned char* walk;
  const unsigned char* entry;
  bool failed = false;
  union {
    int offset;
    struct {
      unsigned char b0;
      unsigned char b1;
      unsigned char b2;
      unsigned char b3;
    } offsetBytes;
  };
  unsigned char letter;
  int accepted = 0;
  int count;
  int matched = 0;

  if (*text == 0) {
    return 1000;
  }

  walk = text;
  entry = data;
  offset = 0;

  while (*walk != 0 && walk < end && !failed) {
    if ((*entry & 0x40) != 0) {
      accepted = matched;
      break;
    }

    offsetBytes.b2 = *entry++ & 0x3F;
    offsetBytes.b1 = *entry++;
    offsetBytes.b0 = *entry++;

    if ((count = data[offset]) < 0x20 && data[offset + 1] == *walk) {
      int index;

      ++offset;

      for (index = 0; index < count; index++) {
        if (data[offset++] != *walk) {
          failed = true;
          break;
        } else {
          matched++;
          walk++;
          if (data[offset] < 0x20) {
            if ((data[offset] & 2) != 0) {
              accepted = matched;
            }

            if ((data[offset] & 4) != 0) {
              entry = data + offset + 1;
              break;
            }
            offset++;
          }
        }
      }
    } else if ((letter = data[offset]) < *walk) {
    } else if (letter == *walk) {
      ++matched;
      ++walk;
      if ((data[offset + 1] & 0x80) != 0) {
        accepted = matched;
      }
      entry = data + offset + 1;
    } else {
      failed = true;
      break;
    }
  }

  return accepted;
}
