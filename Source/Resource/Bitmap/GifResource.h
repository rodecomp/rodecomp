#ifndef RAGNAROK_SOURCE_RESOURCE_BITMAP_GIFRESOURCE_H
#define RAGNAROK_SOURCE_RESOURCE_BITMAP_GIFRESOURCE_H

#include "Resource/Bitmap/BitmapResource.h"

#include <cstdint>
#include <utility>
#include <vector>
#include <windows.h>

enum GifExtensionLabel : std::uint8_t {
  GIF_EXTENSION_GRAPHIC_CONTROL = 249,
  GIF_EXTENSION_APPLICATION = 255,
};

enum GifPackedFieldFlags : std::uint8_t {
  GIF_COLOR_TABLE_SIZE_MASK = 0x07,
  GIF_COLOR_TABLE_PRESENT = 0x80,
};

class CGifRes : public CBitmapRes {
public:
  using Frame = std::pair<std::uint16_t, std::uint32_t*>;

  CGifRes();
  CGifRes(const char* extension, const char* prefix);
  // INLINED
  ~CGifRes() override = default;
  void OnProcess() override;
  bool IsTransient() override;
  CGifRes* Create() override;
  bool Load(const char* name) override;
  void Unload() override;
  bool Decode(const char* name, const void* data, int bytes, bool iconOnly) override;

  void CreateBlank(int width, int height);
  bool DecodeGif(const void* data, int bytes, bool iconOnly);
  int DecodeLzw(int minimumCodeSize, const unsigned char* input, int inputBytes, unsigned char* output);
  bool AdvanceFrame();

  /* 0124 */ std::vector<Frame> frames;
  /* 0130 */ std::uint16_t loopCount;
  /* 0132 */ std::uint16_t unknown_0132;
  /* 0134 */ std::uint16_t currentFrame;
  /* 0138 */ DWORD lastFrameTime;
  /* 013C */ bool animated;
  /* 013D */ bool frameChanged;
};

#endif
