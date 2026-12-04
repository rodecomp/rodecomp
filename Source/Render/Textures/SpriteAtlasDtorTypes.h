#ifndef RAGNAROK_SOURCE_RENDER_TEXTURES_SPRITEATLASDTORTYPES_H
#define RAGNAROK_SOURCE_RENDER_TEXTURES_SPRITEATLASDTORTYPES_H

#include <cstddef>
#include <cstdint>

struct SpriteRleImage;

struct SpriteAtlasKeyDtor {
  /* 0000 */ const SpriteRleImage* image;
  /* 0004 */ const std::uint32_t* palette;
  bool operator==(const SpriteAtlasKeyDtor&) const = default;
};

struct SpriteAtlasHashDtor {
  std::size_t operator()(const SpriteAtlasKeyDtor& key) const;
};

#endif
