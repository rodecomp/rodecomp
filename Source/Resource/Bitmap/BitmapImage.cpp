#include "Resource/Bitmap/BitmapResource.h"

#include <cstdlib>
#include <cstring>
#include <windows.h>

namespace {
  enum PackedBitmapFormat : unsigned char {
    PACKED_BITMAP_RGB24 = 0,
    PACKED_BITMAP_INDEXED8 = 1,
  };

  enum BitmapAuxiliaryMode : int {
    BITMAP_AUXILIARY_GRAYSCALE = 1,
    BITMAP_AUXILIARY_RED_TINT = 2,
    BITMAP_AUXILIARY_GREEN_TINT = 3,
    BITMAP_AUXILIARY_BLUE_TINT = 4,
  };

  // INLINED
  std::uint16_t Read16(const unsigned char* data) {
    std::uint16_t value;
    std::memcpy(&value, data, sizeof(value));
    return value;
  }

  // INLINED
  std::uint32_t Read32(const unsigned char* data) {
    std::uint32_t value;
    std::memcpy(&value, data, sizeof(value));
    return value;
  }

  // INLINED
  std::uint32_t Color(unsigned alpha, unsigned red, unsigned green, unsigned blue) {
    return (((((alpha << 8) + red) << 8) + green) << 8) + blue;
  }

  // INLINED
  template <typename Count>
  __forceinline void ReadPalette(RGBQUAD* palette, unsigned char* first, unsigned char* second, const unsigned char*& source, Count count) {
    std::memcpy(first, source, count * 2);
    source += count * 2;
    std::memcpy(second, source, count * 2);
    source += count * 2;

    int offset = 0;
    for (Count i = 0; i < count; ++i) {
      palette[i].rgbGreen = first[offset];
      palette[i].rgbReserved = second[offset];
      palette[i].rgbBlue = first[offset + 1];
      palette[i].rgbRed = second[offset + 1];
      offset += 2;
    }
  }

  // INLINED
  __forceinline void DecodeIndexedRows(const BitmapImage& image, unsigned char* rgb, const unsigned char* source, const RGBQUAD* palette, unsigned char* row) {
    for (int y = image.height - 1; y >= 0; --y) {
      const std::uint32_t stride = (image.width + 3) & ~3u;
      std::memcpy(row, source, stride);
      source += stride;
      unsigned char* pixel = rgb + image.width * y * 3;

      for (int x = 0; x < image.width; ++x) {
        const unsigned char index = row[x];
        pixel[0] = palette[index].rgbBlue;
        pixel[1] = palette[index].rgbGreen;
        pixel[2] = palette[index].rgbRed;
        pixel += 3;
      }
    }
  }
}

// OFFSET: 0x0074A680
// FUNCTION: fn_07866
bool CBitmapRes::CreateAuxiliary(int mode) {
  if (!this->image.pixels || this->image.auxiliary) {
    return false;
  }

  this->image.auxiliary = new std::uint32_t[this->image.width * this->image.height];
  std::memset(this->image.auxiliary, 255, 4u * this->image.width * this->image.height);
  for (int y = 0; y < this->image.height; ++y) {
    for (int x = 0; x < this->image.width; ++x) {
      const std::uint32_t value = this->image.pixels[this->image.width * y + x];
      unsigned red = (value >> 16) & 255;
      unsigned green = (value >> 8) & 255;
      const unsigned alpha = value >> 24;
      unsigned blue = value & 255;
      if (red != 255 || blue != 255 || green != 0) {
        int intensity = (red + green + blue) / 3;
        const int minimum = mode != BITMAP_AUXILIARY_GRAYSCALE ? 100 : 120;
        if (intensity < minimum) {
          intensity = minimum;
        }
        red = intensity;
        green = intensity;
        blue = intensity;
        if (mode == BITMAP_AUXILIARY_RED_TINT) {
          red = 200;
        } else if (mode == BITMAP_AUXILIARY_GREEN_TINT) {
          green = 200;
        } else if (mode == BITMAP_AUXILIARY_BLUE_TINT) {
          blue = 200;
        }
      }
      static_cast<std::uint32_t*>(this->image.auxiliary)[this->image.width * y + x] = Color(alpha, red, green, blue);
    }
  }
  return true;
}

// OFFSET: 0x0074A7F0
// FUNCTION: fn_07867
std::uint32_t CBitmapRes::Pixel(int x, int y) const {
  if (x < 0 || x >= this->image.width || y < 0 || y >= this->image.height) {
    return 0x00FF0000;
  }
  return this->image.pixels[x + y * this->image.width];
}

// OFFSET: 0x0074C540
// FUNCTION: fn_07874
void CBitmapRes::ClearAuxiliary() {
  if (this->image.auxiliary) {
    delete[] static_cast<std::uint32_t*>(this->image.auxiliary);
    this->image.auxiliary = nullptr;
  }
}

// OFFSET: 0x0074AB00
// FUNCTION: fn_07869
bool CBitmapRes::DecodeBitmap(const void* input, int, bool iconOnly) {
  this->Unload();
  const auto* data = static_cast<const unsigned char*>(input);

  BITMAPFILEHEADER fileHeader;
  std::memcpy(&fileHeader, data, sizeof(fileHeader));
  char prefix[13];
  std::memcpy(prefix, &fileHeader, sizeof(prefix) - 1);
  prefix[sizeof(prefix) - 1] = 0;
  RGBQUAD palette[256];
  unsigned char row[4096];
  unsigned char* rgb;

  if (std::strcmp(prefix, "총알이빨토니") == 0) {
    const unsigned char* source = data + 12;
    const std::uint32_t dimensions = (Read32(source) >> 1) - 0x01929300u;
    source += 4;
    const int width = HIWORD(dimensions);
    const int height = LOWORD(dimensions) - 1;
    const unsigned char format = *source++;
    WORD bits;

    switch (format) {
    case PACKED_BITMAP_RGB24:
      bits = 24;
      break;
    case PACKED_BITMAP_INDEXED8:
      bits = 8;
      break;
    default:
      OutputDebugStringA("Only 16M or 8bit color format supported");
      return false;
    }

    if (iconOnly && (width != 24 || height != 24)) {
      return false;
    }

    this->image.height = height;
    this->image.width = width;
    rgb = new unsigned char[width * height * 3];
    this->image.pixels = new std::uint32_t[this->image.width * this->image.height];

    if (bits == 8) {
      const std::uint32_t count = Read32(source);
      source += 4;
      unsigned char first[512];
      unsigned char second[512];

      if (count != 0) {
        ReadPalette(palette, first, second, source, count);
      } else {
        ReadPalette(palette, first, second, source, 256);
      }

      DecodeIndexedRows(this->image, rgb, source, palette, row);
    } else if (bits == 24) {
      auto* first = new unsigned char[this->image.width * this->image.height * 3];
      auto* second = new unsigned char[this->image.width * this->image.height * 2];
      unsigned char* pixel = rgb;
      unsigned char* firstTarget = first;
      unsigned char* secondTarget = second;

      for (int y = this->image.height - 1; y >= 0; --y) {
        std::memcpy(firstTarget, source, this->image.width * 2);
        firstTarget += this->image.width * 2;
        source += this->image.width * 2;
      }

      for (int y = this->image.height - 1; y >= 0; --y) {
        std::memcpy(secondTarget, source, this->image.width);
        secondTarget += this->image.width;
        source += this->image.width;
      }

      int index = 0;
      for (int y = 0; y < this->image.height; ++y) {
        for (int x = 0; x < this->image.width; ++x) {
          pixel[0] = *(second + this->image.width * y + x);
          pixel[1] = first[index];
          pixel[2] = first[index + 1];
          index += 2;
          pixel += 3;
        }
      }

      delete[] first;
      delete[] second;
    }
  } else {
    if (fileHeader.bfType != 0x4D42) {
      return false;
    }

    BITMAPINFOHEADER infoHeader;
    const unsigned char* colors = data + sizeof(BITMAPFILEHEADER);
    std::memcpy(&infoHeader, colors, sizeof(infoHeader));
    colors += sizeof(infoHeader);

    if (infoHeader.biBitCount != 24 && infoHeader.biBitCount != 8) {
      OutputDebugStringA("Only 16M or 8bit color format supported");
      return false;
    }

    if (iconOnly && (infoHeader.biWidth != 24 || infoHeader.biHeight != 24)) {
      return false;
    }

    this->image.height = infoHeader.biHeight;
    const std::uint32_t stride = (infoHeader.biWidth + 3) & ~3u;
    this->image.width = infoHeader.biWidth;
    rgb = new unsigned char[infoHeader.biHeight * infoHeader.biWidth * 3];
    this->image.pixels = new std::uint32_t[this->image.width * this->image.height];

    if (infoHeader.biBitCount == 8) {
      std::uint32_t paletteSize;

      if (infoHeader.biClrUsed != 0) {
        paletteSize = infoHeader.biClrUsed * sizeof(RGBQUAD);
        std::memcpy(palette, colors, paletteSize);
      } else {
        std::memcpy(palette, colors, sizeof(palette));
        paletteSize = sizeof(palette);
      }

      if (fileHeader.bfOffBits > static_cast<std::uint32_t>(colors - data) + paletteSize) {
        return false;
      }

      DecodeIndexedRows(this->image, rgb, data + fileHeader.bfOffBits, palette, row);
    } else if (infoHeader.biBitCount == 24) {
      if (fileHeader.bfOffBits > sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER)) {
        return false;
      }

      const unsigned char* source = data + fileHeader.bfOffBits;

      for (int y = this->image.height - 1; y >= 0; --y) {
        std::memcpy(rgb + this->image.width * y * 3, source, this->image.width * 3);
        source += this->image.width * 3;

        if (stride - this->image.width != 0) {
          source += this->image.width - stride + 4;
        }
      }
    }
  }

  for (int y = 0; y < this->image.height; ++y) {
    const unsigned char* source = rgb + this->image.width * y * 3;

    if (source) {
      std::uint32_t* target = this->image.pixels + this->image.width * y;

      if (target) {
        *target++ = Color(255, source[2], source[1], source[0]);

        for (int x = 1; x < this->image.width; ++x) {
          source += 3;
          *target++ = Color(255, source[2], source[1], source[0]);
        }
      }
    }
  }

  if (rgb) {
    delete[] rgb;
  }

  this->image.alpha = 0;
  return true;
}

#pragma pack(push, 1)
struct TgaHeader {
  /* 0000 */ std::uint8_t idLength;
  /* 0001 */ std::uint8_t colorMapType;
  /* 0002 */ std::uint8_t imageType;
  /* 0003 */ std::uint16_t colorMapStart;
  /* 0005 */ std::uint16_t colorMapLength;
  /* 0007 */ std::uint8_t colorMapDepth;
  /* 0008 */ std::uint16_t xOrigin;
  /* 000A */ std::uint16_t yOrigin;
  /* 000C */ std::uint16_t width;
  /* 000E */ std::uint16_t height;
  /* 0010 */ std::uint8_t bitsPerPixel;
  /* 0011 */ std::uint8_t descriptor;
};
#pragma pack(pop)

struct TgaPixel {
  /* 0000 */ std::uint8_t blue;
  /* 0001 */ std::uint8_t green;
  /* 0002 */ std::uint8_t red;
  /* 0003 */ std::uint8_t alpha;
};

// OFFSET: 0x0074C300
// FUNCTION: fn_07873
bool CBitmapRes::DecodeTga(const void* input, int) {
  const auto* source = static_cast<const unsigned char*>(input);
  const TgaHeader header = *static_cast<const TgaHeader*>(input);
  source += sizeof(header);
  if (header.colorMapType != 0 || (header.imageType != 10 && header.imageType != 2)) {
    return false;
  }

  if (header.idLength) {
    source += header.idLength;
  }

  this->image.width = header.width;
  this->image.height = header.height;
  this->image.pixels = new std::uint32_t[this->image.width * this->image.height];
  std::uint32_t* row = this->image.pixels + (this->image.height - 1) * this->image.width;
  TgaPixel pixel = {};
  pixel.alpha = 255;
  // INLINED
  auto read = [&source, &pixel](std::uint8_t bitsPerPixel) {
    pixel.blue = *source++;
    pixel.green = *source++;
    pixel.red = *source++;
    if (bitsPerPixel == 32) {
      pixel.alpha = *source++;
    }

    return Color(pixel.alpha, pixel.red, pixel.green, pixel.blue);
  };

  for (int y = 0; y < this->image.height; ++y) {
    int x = 0;

    while (x < this->image.width) {
      if (header.imageType == 10) {
        const unsigned char packet = *source++;
        std::uint16_t count = (packet & 127) + 1;
        if (packet & 128) {
          const std::uint32_t value = read(header.bitsPerPixel);

          while (count--) {
            row[x++] = value;
          }
        } else {
          while (count--) {
            row[x++] = read(header.bitsPerPixel);
          }
        }
      } else {
        row[x++] = read(header.bitsPerPixel);
      }
    }

    row -= this->image.width;
  }

  this->image.alpha = 1;
  return true;
}
