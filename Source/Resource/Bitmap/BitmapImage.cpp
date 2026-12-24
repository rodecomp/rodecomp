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
        constexpr int tintMinimum = 100;
        constexpr int grayscaleMinimum = 120;
        const int minimum = mode != BITMAP_AUXILIARY_GRAYSCALE ? tintMinimum : grayscaleMinimum;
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
      this->image.auxiliary[this->image.width * y + x] = Color(alpha, red, green, blue);
    }
  }
  return true;
}

// OFFSET: 0x0074A7F0
// FUNCTION: fn_07867
std::uint32_t CBitmapRes::Pixel(int x, int y) const {
  if (x < 0 || x >= this->image.width || y < 0 || y >= this->image.height) {
    constexpr std::uint32_t outOfBoundsColor = 0x00FF0000u;
    return outOfBoundsColor;
  }
  return this->image.pixels[x + y * this->image.width];
}

// OFFSET: 0x0074C540
// FUNCTION: fn_07874
void CBitmapRes::ClearAuxiliary() {
  if (this->image.auxiliary) {
    delete[] this->image.auxiliary;
    this->image.auxiliary = nullptr;
  }
}

// OFFSET: 0x0074AB00
// FUNCTION: fn_07869
bool CBitmapRes::DecodeBitmap(const void* input, int, bool iconOnly) {
  int x;
  int y;
  this->Unload();
  const auto* data = static_cast<const unsigned char*>(input);

  BITMAPINFO infoHeader;
  BITMAPFILEHEADER fileHeader;
  std::memcpy(&fileHeader, data, sizeof(fileHeader));
  char prefix[13];
  std::memcpy(prefix, data, sizeof(prefix) - 1);
  prefix[sizeof(prefix) - 1] = 0;
  RGBQUAD palette[256];
  unsigned char row[4096];
  unsigned char* rgb;

  int readType = 0;
  if (std::strcmp(prefix, "총알이빨토니") == 0) {
    readType = 1;
  } else if (fileHeader.bfType != 0x4D42) {
    return false;
  }
  if (readType) {
    const unsigned char* source = data + 12;
    const std::uint32_t dimensions = (Read32(source) >> 1) - 0x01929300u;
    source += 4;
    infoHeader.bmiHeader.biWidth = (dimensions >> 16) & 0xFFFF;
    infoHeader.bmiHeader.biHeight = dimensions & 0xFFFF;
    --infoHeader.bmiHeader.biHeight;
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

    if (iconOnly && (infoHeader.bmiHeader.biWidth != 24 || infoHeader.bmiHeader.biHeight != 24)) {
      return false;
    }

    this->image.width = infoHeader.bmiHeader.biWidth;
    this->image.height = infoHeader.bmiHeader.biHeight;
    rgb = new unsigned char[infoHeader.bmiHeader.biWidth * infoHeader.bmiHeader.biHeight * 3];
    this->image.pixels = new std::uint32_t[this->image.width * this->image.height];

    if (bits == 8) {
      const std::uint32_t count = Read32(source);
      source += 4;
      unsigned char first[512];
      unsigned char second[512];

      if (count != 0) {
        std::memcpy(first, source, count * 2);
        source += count * 2;
        std::memcpy(second, source, count * 2);
        source += count * 2;
        std::uint32_t i = 0;
        int offset = 0;
        while (i < count) {
          palette[i].rgbGreen = first[offset];
          palette[i].rgbReserved = second[offset];
          offset++;
          palette[i].rgbBlue = first[offset];
          palette[i].rgbRed = second[offset];
          offset++;
          i++;
        }
      } else {
        std::memcpy(first, source, 512);
        source += 512;
        std::memcpy(second, source, 512);
        source += 512;
        int i = 0;
        int offset = 0;
        while (i < 256) {
          palette[i].rgbGreen = first[offset];
          palette[i].rgbReserved = second[offset];
          offset++;
          palette[i].rgbBlue = first[offset];
          palette[i].rgbRed = second[offset];
          offset++;
          i++;
        }
      }

      for (y = this->image.height - 1; y >= 0; --y) {
        const int padded = (this->image.width + 3) & ~3;
        std::memcpy(row, source, padded);
        source += padded;
        unsigned char* pixel = rgb + this->image.width * y * 3;

        for (x = 0; x < this->image.width; ++x) {
          const int index = row[x];
          pixel[0] = palette[index].rgbBlue;
          pixel[1] = palette[index].rgbGreen;
          pixel[2] = palette[index].rgbRed;
          pixel += 3;
        }
      }
    } else if (bits == 24) {
      auto* first = new unsigned char[this->image.width * this->image.height * 3];
      auto* second = new unsigned char[this->image.width * this->image.height * 2];
      unsigned char* pixel = rgb;
      unsigned char* firstTarget = first;
      unsigned char* secondTarget = second;

      for (y = this->image.height - 1; y >= 0; --y) {
        std::memcpy(firstTarget, source, this->image.width * 2);
        firstTarget += this->image.width * 2;
        source += this->image.width * 2;
      }

      for (y = this->image.height - 1; y >= 0; --y) {
        std::memcpy(secondTarget, source, this->image.width);
        secondTarget += this->image.width;
        source += this->image.width;
      }

      readType = 0;
      for (y = 0; y < this->image.height; ++y) {
        for (x = 0; x < this->image.width; ++x) {
          pixel[0] = second[x + y * this->image.width];
          pixel[1] = first[readType++];
          pixel[2] = first[readType++];
          pixel += 3;
        }
      }

      delete[] first;
      delete[] second;
    }
  } else {
    const unsigned char* colors = data + sizeof(BITMAPFILEHEADER);
    std::memcpy(&infoHeader, colors, sizeof(BITMAPINFOHEADER));
    colors += sizeof(BITMAPINFOHEADER);

    if (infoHeader.bmiHeader.biBitCount != 24 && infoHeader.bmiHeader.biBitCount != 8) {
      OutputDebugStringA("Only 16M or 8bit color format supported");
      return false;
    }

    if (iconOnly && (infoHeader.bmiHeader.biWidth != 24 || infoHeader.bmiHeader.biHeight != 24)) {
      return false;
    }

    this->image.height = infoHeader.bmiHeader.biHeight;
    const std::uint32_t stride = (infoHeader.bmiHeader.biWidth + 3) & ~3u;
    this->image.width = infoHeader.bmiHeader.biWidth;
    rgb = new unsigned char[infoHeader.bmiHeader.biHeight * infoHeader.bmiHeader.biWidth * 3];
    this->image.pixels = new std::uint32_t[this->image.width * this->image.height];

    if (infoHeader.bmiHeader.biBitCount == 8) {
      std::uint32_t paletteSize;

      if (infoHeader.bmiHeader.biClrUsed != 0) {
        paletteSize = infoHeader.bmiHeader.biClrUsed * sizeof(RGBQUAD);
        std::memcpy(palette, colors, paletteSize);
      } else {
        std::memcpy(palette, colors, sizeof(palette));
        paletteSize = sizeof(palette);
      }

      if (fileHeader.bfOffBits > static_cast<std::uint32_t>(colors - data) + paletteSize) {
        return false;
      }

      const unsigned char* source = data + fileHeader.bfOffBits;

      for (y = this->image.height - 1; y >= 0; --y) {
        const int padded = (this->image.width + 3) & ~3;
        std::memcpy(row, source, padded);
        source += padded;
        unsigned char* pixel = rgb + this->image.width * y * 3;

        for (x = 0; x < this->image.width; ++x) {
          const int index = row[x];
          pixel[0] = palette[index].rgbBlue;
          pixel[1] = palette[index].rgbGreen;
          pixel[2] = palette[index].rgbRed;
          pixel += 3;
        }
      }
    } else if (infoHeader.bmiHeader.biBitCount == 24) {
      if (fileHeader.bfOffBits > sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER)) {
        return false;
      }

      const unsigned char* source = data + fileHeader.bfOffBits;

      for (y = this->image.height - 1; y >= 0; --y) {
        std::memcpy(rgb + this->image.width * y * 3, source, this->image.width * 3);
        source += this->image.width * 3;

        if (stride - this->image.width != 0) {
          source += this->image.width - stride + 4;
        }
      }
    }
  }

  for (y = 0; y < this->image.height; ++y) {
    const unsigned char* source = rgb + this->image.width * y * 3;

    if (source) {
      std::uint32_t* target = this->image.pixels + this->image.width * y;

      if (target) {
        *target++ = Color(255, source[2], source[1], source[0]);

        for (x = 1; x < this->image.width; ++x) {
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

// OFFSET: 0x0074C300
// FUNCTION: fn_07873
bool CBitmapRes::DecodeTga(const void* input, int) {
  const auto* source = static_cast<const unsigned char*>(input);
  TgaHeader header;
  std::memcpy(&header, source, sizeof(header));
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
  std::uint32_t* row = this->image.pixels + this->image.width * (this->image.height - 1);
  std::uint32_t red = 0;
  std::uint32_t green = 0;
  std::uint32_t blue = 0;
  unsigned char alpha = 255;

  for (int y = 0; y < this->image.height; ++y) {
    for (int x = 0; x < this->image.width;) {
      if (header.imageType == 10) {
        const unsigned char packet = *source++;
        std::uint16_t count = (packet & 127) + 1;
        if (packet & 128) {
          std::memcpy(&blue, source, 1);
          ++source;
          std::memcpy(&green, source, 1);
          ++source;
          std::memcpy(&red, source, 1);
          ++source;
          if (header.bitsPerPixel == 32) {
            std::memcpy(&alpha, source, 1);
            ++source;
          }

          while (count--) {
            row[x++] = Color(alpha, red & 0xFF, green & 0xFF, blue & 0xFF);
          }
        } else {
          while (count--) {
            std::memcpy(&blue, source, 1);
            ++source;
            std::memcpy(&green, source, 1);
            ++source;
            std::memcpy(&red, source, 1);
            ++source;
            if (header.bitsPerPixel == 32) {
              std::memcpy(&alpha, source, 1);
              ++source;
            }
            row[x++] = Color(alpha, red & 0xFF, green & 0xFF, blue & 0xFF);
          }
        }
      } else {
        std::memcpy(&blue, source, 1);
        ++source;
        std::memcpy(&green, source, 1);
        ++source;
        std::memcpy(&red, source, 1);
        ++source;
        if (header.bitsPerPixel == 32) {
          std::memcpy(&alpha, source, 1);
          ++source;
        }
        row[x++] = Color(alpha, red & 0xFF, green & 0xFF, blue & 0xFF);
      }
    }

    row -= this->image.width;
  }

  this->image.alpha = 1;
  return true;
}
