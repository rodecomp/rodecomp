#include "Utility/Cipher/Rc4.h"

#include <cstdint>

#define RC4_STEP (x = (x + 1) & 0xFF, tx = d[x], y = (tx + y) & 0xFF, ty = d[y], d[y] = tx, d[x] = ty, d[(tx + ty) & 0xFF])

#define RC4_LOOP(in, out, i) \
  x = (x + 1) & 0xFF;        \
  tx = d[x];                 \
  y = (tx + y) & 0xFF;       \
  d[x] = ty = d[y];          \
  d[y] = tx;                 \
  (out)[i] = d[(tx + ty) & 0xFF] ^ (in)[i];

#define RC4_KEY_LOOP(n)                    \
  {                                        \
    value = d[n];                            \
    id2 = (data[id1] + value + id2) & 0xFF;  \
    if (++id1 == length) {                 \
      id1 = 0;                             \
    }                                      \
    d[n] = d[id2];                         \
    d[id2] = value;                          \
  }

// OFFSET: 0x0076E270
// FUNCTION: fn_51974
void RC4(RC4_KEY* key, std::size_t length, const unsigned char* input, unsigned char* output) {
  unsigned int* d;
  unsigned int x;
  unsigned int y;
  unsigned int tx;
  unsigned int ty;
  int i;

  x = key->x;
  y = key->y;
  d = key->data;

  if (((reinterpret_cast<std::size_t>(input) & (sizeof(std::uint32_t) - 1)) | (reinterpret_cast<std::size_t>(output) & (sizeof(std::uint32_t) - 1))) == 0) {
    std::uint32_t inputChunk;
    std::uint32_t pad;

    for (; length & (0 - sizeof(std::uint32_t)); length -= sizeof(std::uint32_t)) {
      inputChunk = *reinterpret_cast<const std::uint32_t*>(input);
      pad = RC4_STEP;
      pad |= RC4_STEP << 8;
      pad |= RC4_STEP << 16;
      pad |= RC4_STEP << 24;
      *reinterpret_cast<std::uint32_t*>(output) = pad ^ inputChunk;
      input += sizeof(std::uint32_t);
      output += sizeof(std::uint32_t);
    }

    if (length) {
      std::uint32_t mask = static_cast<std::uint32_t>(-1);
      std::uint32_t outputChunk;

      inputChunk = *reinterpret_cast<const std::uint32_t*>(input);
      outputChunk = *reinterpret_cast<const std::uint32_t*>(output);
      pad = 0;
      i = 0;
      mask >>= (sizeof(std::uint32_t) - length) << 3;
      switch (length & (sizeof(std::uint32_t) - 1)) {
      case 7:
        pad = RC4_STEP << i;
        i += 8;
        [[fallthrough]];
      case 6:
        pad |= RC4_STEP << i;
        i += 8;
        [[fallthrough]];
      case 5:
        pad |= RC4_STEP << i;
        i += 8;
        [[fallthrough]];
      case 4:
        pad |= RC4_STEP << i;
        i += 8;
        [[fallthrough]];
      case 3:
        pad |= RC4_STEP << i;
        i += 8;
        [[fallthrough]];
      case 2:
        pad |= RC4_STEP << i;
        i += 8;
        [[fallthrough]];
      case 1:
        pad |= RC4_STEP << i;
      }
      outputChunk &= ~mask;
      outputChunk |= (pad ^ inputChunk) & mask;
      *reinterpret_cast<std::uint32_t*>(output) = outputChunk;
    }

    key->x = x;
    key->y = y;
    return;
  }

  i = static_cast<int>(length >> 3);
  if (i) {
    for (;;) {
      RC4_LOOP(input, output, 0)
      RC4_LOOP(input, output, 1)
      RC4_LOOP(input, output, 2)
      RC4_LOOP(input, output, 3)
      RC4_LOOP(input, output, 4)
      RC4_LOOP(input, output, 5)
      RC4_LOOP(input, output, 6)
      RC4_LOOP(input, output, 7)
      input += 8;
      output += 8;
      if (--i == 0) {
        break;
      }
    }
  }

  i = static_cast<int>(length) & 7;
  if (i) {
    for (;;) {
      RC4_LOOP(input, output, 0)
      if (--i == 0) {
        break;
      }
      RC4_LOOP(input, output, 1)
      if (--i == 0) {
        break;
      }
      RC4_LOOP(input, output, 2)
      if (--i == 0) {
        break;
      }
      RC4_LOOP(input, output, 3)
      if (--i == 0) {
        break;
      }
      RC4_LOOP(input, output, 4)
      if (--i == 0) {
        break;
      }
      RC4_LOOP(input, output, 5)
      if (--i == 0) {
        break;
      }
      RC4_LOOP(input, output, 6)
      if (--i == 0) {
        break;
      }
    }
  }

  key->x = x;
  key->y = y;
}

// OFFSET: 0x0076E9F0
// FUNCTION: fn_51976
void RC4_set_key(RC4_KEY* key, int length, const unsigned char* data) {
  unsigned int value;
  unsigned int* d = key->data;
  int id1;
  int id2;

  for (unsigned int i = 0; i < 256; ++i) {
    d[i] = i;
  }

  key->x = 0;
  key->y = 0;
  id1 = id2 = 0;

  for (unsigned int i = 0; i < 256; i += 4) {
    RC4_KEY_LOOP(i + 0)
    RC4_KEY_LOOP(i + 1)
    RC4_KEY_LOOP(i + 2)
    RC4_KEY_LOOP(i + 3)
  }
}

#undef RC4_STEP
#undef RC4_LOOP
#undef RC4_KEY_LOOP
