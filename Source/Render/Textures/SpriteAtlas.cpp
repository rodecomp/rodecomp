#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Render/RenderSystemBase.h"
#include "Render/Textures/SpriteAtlas.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/ResourceMgr.h"

#include <bit>
#include <cstring>
#include <utility>
#include <list>
#include <windows.h>
#include <timeapi.h>

namespace {
  struct CellSize {
    unsigned width;
    unsigned height;
  };

  // STATIC: 0x010DD520
  // STATIC: 0x010DD524
  // GLOBAL: gl_13421
  constexpr CellSize cellSizes[25] = {
    {32, 32},   {32, 64},   {32, 128}, {32, 256}, {32, 512},  {64, 32},   {64, 64},   {64, 128}, {64, 256}, {64, 512},  {128, 32},  {128, 64},  {128, 128},
    {128, 256}, {128, 512}, {256, 32}, {256, 64}, {256, 128}, {256, 256}, {256, 512}, {512, 32}, {512, 64}, {512, 128}, {512, 256}, {512, 512},
  };
}

// OFFSET: 0x0056F280
// FUNCTION: fn_02403
SpriteAtlas::~SpriteAtlas() {
  this->Clear();
  this->ClearSpare();
}

// OFFSET: 0x0056EA60
// FUNCTION: fn_02397
std::size_t SpriteAtlas::Hash::operator()(const Key& key) const {
  std::size_t seed = std::hash<const SpriteRleImage*>{}(key.image);
  seed ^= std::hash<const std::uint32_t*>{}(key.palette) + 0x9E3779B9 + (seed << 6) + (seed >> 2);
  return seed;
}

// OFFSET: 0x0056FB00
// FUNCTION: fn_02407
void SpriteAtlas::Initialize(unsigned spareCount) {
  this->Clear();
  this->ClearSpare();
  this->m_spare.reserve(spareCount);
  for (unsigned i = 0; i < spareCount; ++i) {
    CTexture* texture = g_texMgr.CreateTexture(256, 256, TextureFormat::A1R5G5B5, false, false);
    if (!texture) {
      break;
    }

    texture->Retain();
    this->m_spare.push_back(texture);
  }
}

// OFFSET: 0x0056FD70
// FUNCTION: fn_02411
void SpriteAtlas::Clear() {
  for (int i = 0; i < 25; ++i) {
    std::forward_list<SpriteAtlasPage>& pages = this->m_classes[i];
    for (SpriteAtlasPage& page : pages) {
      this->ReleaseTexture(page.texture);
    }

    pages.clear();
  }

  this->m_lookup.clear();
}

// OFFSET: 0x0056FC40
// FUNCTION: fn_02409
void SpriteAtlas::ClearSpare() {
  for (CTexture*& texture : this->m_spare) {
    texture->Release();
    delete texture;
  }

  this->m_spare.clear();
}

// OFFSET: 0x0056FC90
// FUNCTION: fn_51717
void SpriteAtlas::ReleaseTexture(CTexture* texture) {
  if (texture->refCount == 0) {
    delete texture;
  } else {
    this->m_spare.push_back(texture);
  }
}

// OFFSET: 0x0056FCE0
// FUNCTION: fn_02410
void DecodeSprite(const SpriteRleImage& image, const std::uint32_t* palette, void* pixels, int pitch) {
  constexpr std::uint16_t transparentPixel = 0;
  const auto* input = image.runs;
  auto* output = static_cast<unsigned char*>(pixels);
  int remaining = 0;

  for (int y = 0; y < image.height; ++y) {
    auto* row = output;

    for (int x = 0; x < image.width; ++x) {
      if (remaining) {
        std::memcpy(row + x * sizeof(transparentPixel), &transparentPixel, sizeof(transparentPixel));
        --remaining;
      } else {
        if (*input) {
          const std::uint16_t value = palette[*input];
          std::memcpy(row + x * sizeof(value), &value, sizeof(value));
        } else {
          ++input;
          std::memcpy(row + x * sizeof(transparentPixel), &transparentPixel, sizeof(transparentPixel));
          remaining = static_cast<unsigned>(*input) - 1;
        }

        ++input;
      }
    }

    output += pitch;
  }
}

// OFFSET: 0x0056FBB0
// FUNCTION: fn_02408
CTexture* SpriteAtlas::Find(const SpriteRleImage* image, const std::uint32_t* palette, SpriteAtlasRecord& output) {
  auto found = this->m_lookup.find({image, palette});
  if (found != this->m_lookup.end()) {
    SpriteAtlasRecord& record = *found->second;
    record.lastUsed = timeGetTime();
    record.page->lastUsed = record.lastUsed;
    output = record;
    return record.page->texture;
  }

  return nullptr;
}

// OFFSET: 0x0056F730
// FUNCTION: fn_51714
CTexture* SpriteAtlas::AcquireTexture(unsigned width, unsigned height) {
  constexpr std::uint32_t spareTextureExtent = 256;
  if (width <= spareTextureExtent && height <= spareTextureExtent) {
    if (this->m_spare.empty()) {
      return g_texMgr.CreateTexture(spareTextureExtent, spareTextureExtent, TextureFormat::A1R5G5B5, false, false);
    }

    CTexture* texture = this->m_spare.back();
    this->m_spare.pop_back();
    return texture;
  }

  return g_texMgr.CreateTexture(width, height, TextureFormat::A1R5G5B5, false, false);
}

// OFFSET: 0x0056F830
// FUNCTION: fn_02406
SpriteAtlasPage* SpriteAtlas::Allocate(unsigned category, unsigned width, unsigned height) {
  std::forward_list<SpriteAtlasPage>& pages = this->m_classes[category];
  pages.emplace_front();
  SpriteAtlasPage& page = pages.front();
  CTexture* texture = this->AcquireTexture(width, height);
  page.texture = texture;
  texture->Fill(nullptr, 0);
  const std::uint32_t cellWidth = cellSizes[category].width;
  const std::uint32_t cellHeight = cellSizes[category].height;
  page.cellWidth = cellWidth;
  page.cellHeight = cellHeight;
  const int columns = width / cellWidth;
  const int rows = height / cellHeight;
  page.records.resize(columns * rows);
  for (int y = 0; y < rows; ++y) {
    for (int x = 0; x < columns; ++x) {
      SpriteAtlasRecord& record = page.records[x + y * columns];
      record.x = x * page.cellWidth;
      record.y = y * page.cellHeight;
      record.u0 = static_cast<float>(record.x) / static_cast<float>(width);
      record.v0 = static_cast<float>(record.y) / static_cast<float>(height);
      record.page = &page;
    }
  }

  page.lastUsed = 0;
  return &page;
}

// OFFSET: 0x0056F410
// FUNCTION: fn_02404
CTexture* SpriteAtlas::Insert(const SpriteRleImage* image, const std::uint32_t* palette, SpriteAtlasRecord& output) {
  const std::uint32_t threshold = timeGetTime() - (g_resourceReuseDelay >> 2);
  float width = 256.0f;
  float height = 256.0f;
  if (image->width > 256) {
    width = (image->width / 256 + 1) * 256.0f;
  }

  if (image->height > 256) {
    height = (image->height / 256 + 1) * 256.0f;
  }

  int sector;
  int offset;
  if (image->width <= 32) {
    sector = 0;
  } else if (image->width <= 64) {
    sector = 5;
  } else if (image->width <= 128) {
    sector = 10;
  } else if (image->width <= 256) {
    sector = 15;
  } else {
    sector = 20;
  }

  if (image->height <= 32) {
    offset = 0;
  } else if (image->height <= 64) {
    offset = 1;
  } else if (image->height <= 128) {
    offset = 2;
  } else if (image->height <= 256) {
    offset = 3;
  } else {
    offset = 4;
  }

  const int category = sector + offset;
  SpriteAtlasRecord* selected = nullptr;
  bool found = false;

  for (SpriteAtlasPage& candidate : this->m_classes[category]) {
    for (SpriteAtlasRecord& record : candidate.records) {
      if (record.lastUsed < threshold) {
        selected = &record;
        found = true;
        break;
      }
    }

    if (found) {
      break;
    }
  }

  if (found) {
    this->m_lookup.erase({selected->image, selected->palette});
  } else {
    selected = &this->Allocate(category, static_cast<unsigned>(width), static_cast<unsigned>(height))->records[0];
  }

  SpriteAtlasRecord& record = *selected;
  record.image = image;
  record.palette = palette;
  if (g_serviceType != ServiceGermany) {
    record.u1 = static_cast<float>(record.x + image->width) / width;
    record.v1 = static_cast<float>(record.y + image->height) / height;
  } else {
    if (image->width > 64) {
      record.u1 = static_cast<float>(record.x + image->width) / width - 0.005f;
    } else {
      record.u1 = static_cast<float>(record.x + image->width) / width;
    }

    if (image->height > 64) {
      record.v1 = static_cast<float>(record.y + image->height) / height - 0.005f;
    } else {
      record.v1 = static_cast<float>(record.y + image->height) / height;
    }
  }

  SpriteAtlasPage* page = record.page;
  page->texture->UploadSprite(record.x, record.y, page->cellWidth, page->cellHeight, image, palette);
  record.lastUsed = timeGetTime();
  page->lastUsed = record.lastUsed;
  this->m_lookup.insert({Key{record.image, record.palette}, &record});
  record.u1 -= 0.5 / page->texture->Width();
  record.v1 -= 0.5 / page->texture->Height();
  output = record;

  return page->texture;
}

// OFFSET: 0x0056FE60
// FUNCTION: fn_02412
void SpriteAtlas::ClearExpired() {
  const std::uint32_t threshold = timeGetTime() - g_resourceReuseDelay;
  for (int index = 0; index < 25; ++index) {
    std::forward_list<SpriteAtlasPage>& pages = this->m_classes[index];
    auto previous = pages.before_begin();
    for (auto it = pages.begin(); it != pages.end();) {
      if (it->lastUsed < threshold) {
        for (const SpriteAtlasRecord& record : it->records) {
          this->m_lookup.erase({record.image, record.palette});
        }

        this->ReleaseTexture(it->texture);

        it = pages.erase_after(previous);
      } else {
        previous = it;
        ++it;
      }
    }
  }
}
