#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/Bitmap/IJL15Runtime.h"

#include <cstdlib>

// OFFSET: 0x0074BCC0
// FUNCTION: fn_07871
bool CBitmapRes::DecodeJpeg(const void* data, int bytes) {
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
    source = new unsigned char[this->image.width * this->image.height * 3];
    this->image.pixels = new std::uint32_t[this->image.width * this->image.height];
    properties.dibBytes = source;
    properties.dibColor = 2;
    properties.dibWidth = this->image.width;
    properties.dibHeight = this->image.height;
    properties.dibChannels = 3;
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

  for (int y = 0; y < this->image.height; ++y) {
    const unsigned char* input = source + y * this->image.width * 3;
    std::uint32_t* out = this->image.pixels + this->image.width * y;
    if (!input) {
      return false;
    }

    for (int x = 0; x < this->image.width; ++x) {
      unsigned char blue = input[0];
      unsigned char green = input[1];
      int red = input[2];
      if (red >= 0xFE && red <= 0xFF && green >= 0 && green <= 3 && blue >= 0xFE && blue <= 0xFF) {
        *out++ = 0x000A0A0Au;
      } else {
        *out++ = (0xFFu << 24) + (red << 16) + (green << 8) + blue;
      }
      input += 3;
    }
  }

  delete[] source;
  this->image.alpha = 0;
  return true;
}
