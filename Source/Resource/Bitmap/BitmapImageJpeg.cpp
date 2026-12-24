#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/Bitmap/IJL15Runtime.h"

#include <cstdlib>

// INLINED
inline unsigned long Pack32Bit8888(int a, int r, int g, int b) {
  return ((a & 0xFF) << 24) + ((r & 0xFF) << 16) + ((g & 0xFF) << 8) + (b & 0xFF);
}

// OFFSET: 0x0074BCC0
// FUNCTION: fn_07871
bool CBitmapRes::DecodeJpeg(const void* data, int bytes) {
  constexpr int dibChannelCount = 3;
  IJL15Properties properties = {};
  if (ijlInit(&properties) != 0) {
    return false;
  }

  properties.jpegBytes = const_cast<unsigned char*>(static_cast<const unsigned char*>(data));
  properties.jpegSize = bytes;
  unsigned char* source;

  if (ijlRead(&properties, 1) == 0) {
    this->image.width = properties.jpegWidth;
    this->image.height = properties.jpegHeight;
    source = new unsigned char[this->image.width * this->image.height * dibChannelCount];
    this->image.pixels = new std::uint32_t[this->image.width * this->image.height];
    properties.dibBytes = source;
    properties.dibColor = 2;
    properties.dibWidth = this->image.width;
    properties.dibHeight = this->image.height;
    properties.dibChannels = dibChannelCount;
    properties.dibPadding = 0;

    if (ijlRead(&properties, 3) != 0) {
      delete[] source;
      source = nullptr;
      delete[] this->image.pixels;
      this->image.pixels = nullptr;
      return false;
    }
  }
  ijlFree(&properties);

  std::uint32_t* out;
  int red, green, blue;

  for (int y = 0; y < this->image.height; ++y) {
    const unsigned char* input = source + y * this->image.width * dibChannelCount;
    out = this->image.pixels + this->image.width * y;
    if (!input) {
      return false;
    }

    for (int x = 0; x < this->image.width; ++x) {
      blue = input[0];
      green = input[1];
      red = input[2];
      if (red >= 0xFE && red <= 0xFF && green >= 0 && green <= 3 && blue >= 0xFE && blue <= 0xFF) {
        *out++ = Pack32Bit8888(0, 10, 10, 10);
      } else {
        *out++ = Pack32Bit8888(0xFF, red, green, blue);
      }
      input += dibChannelCount;
    }
  }

  delete[] source;
  this->image.alpha = 0;
  return true;
}
