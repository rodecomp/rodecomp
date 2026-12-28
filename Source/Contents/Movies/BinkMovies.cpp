#include "Contents/Movies/BinkMovies.h"
#include "Render/Textures/TextureCache.h"
#include "Client/Mode/CGameMode.h"
#include "Client/Mode/ModeMgr.h"
#include "Contents/World/World.h"
#include "Contents/Actors/Pc.h"
#include "Contents/Sound/SoundMgr.h"
#include "Utility/Math/AffineMatrix.h"

#include <algorithm>
#include <cmath>
#include <new>

// OFFSET: 0x007AFDB0
// FUNCTION: fn_49180
template <>
inline std::list<vector3d>::~list() noexcept {
  this->_Tidy();
}

// OFFSET: 0x007AFAC0
// FUNCTION: fn_46531
NamedBinkMovie::NamedBinkMovie() : decoder(nullptr), radius(150.0f) {
}

// OFFSET: 0x007AFE20
// FUNCTION: fn_46532
NamedBinkMovie::~NamedBinkMovie() {
  this->Close();
}

// INLINED
std::string NamedBinkMovie::Name() const {
  return this->name;
}

// OFFSET: 0x007B03C0
// FUNCTION: fn_51873
bool NamedBinkMovie::Open(std::string fileName, int loop) {
  if (fileName.empty()) {
    return false;
  }

  this->Close();
  this->decoder = new (std::nothrow) BinkMovie;
  if (!this->decoder) {
    return false;
  }

  const std::string path = "video\\" + fileName;
  if (this->decoder->Open(path.c_str(), loop, true) == true) {
    this->name = fileName;
    return true;
  }

  return false;
}

// OFFSET: 0x007AFB50
// FUNCTION: fn_09161
BinkMovies::BinkMovies() = default;

// OFFSET: 0x007AFED0
// FUNCTION: fn_09162
BinkMovies::~BinkMovies() {
  std::for_each(this->m_movies.begin(), this->m_movies.end(), [](NamedBinkMovie* movie) {
    delete movie;
  });
}

// OFFSET: 0x007B00F0
// FUNCTION: fn_09165
NamedBinkMovie* BinkMovies::Get(std::string name, int loop) {
  auto found = std::find_if(this->m_movies.begin(), this->m_movies.end(), [name](NamedBinkMovie* movie) {
    return name.compare(movie->Name()) == 0;
  });
  if (this->m_movies.end() != found) {
    return *found;
  }

  NamedBinkMovie* movie = new (std::nothrow) NamedBinkMovie;
  if (!movie) {
    return nullptr;
  }

  if (!movie->Open(name, loop)) {
    delete movie;
    return nullptr;
  }

  this->m_movies.push_back(movie);
  return movie;
}

// OFFSET: 0x007B0040
// FUNCTION: fn_09164
void NamedBinkMovie::AddPosition(MoviePosition position) {
  this->positions.push_back(position);
}

// OFFSET: 0x007B0670
// FUNCTION: fn_49061
void NamedBinkMovie::Update() {
  if (!this->decoder || this->name.empty()) {
    return;
  }

  if (this->decoder->Update() == true) {
    CTexture* texture = g_texMgr.Load(this->name.c_str(), 0, false, true, false);

    if (texture) {
      this->decoder->CopyTo(texture);
    }
  }

  this->UpdateVolume();
}

// OFFSET: 0x007B04F0
// FUNCTION: fn_09166
void BinkMovies::Update() {
  for (NamedBinkMovie* movie : this->m_movies) {
    if (movie) {
      movie->Update();
    }
  }
}

// OFFSET: 0x007B07C0
// FUNCTION: fn_52264
void NamedBinkMovie::UpdateVolume() {
  if (this->positions.empty()) {
    return;
  }

  CPlayer* player = g_modeMgr.GetGameMode()->scene->player;
  if (player) {
    const float* playerPosition = &player->placement.position.x;
    float nearest = 250.0f;

    for (std::list<MoviePosition>::const_iterator position = this->positions.begin(); position != this->positions.end(); ++position) {
      const float x = position->x - playerPosition[0];
      const float y = position->y - playerPosition[1];
      const float z = position->z - playerPosition[2];
      const float distance = SquareRoot((y * y + x * x) + z * z);
      nearest = std::min(nearest, distance);
    }

    if (this->radius > nearest) {
      BinkSetVolume(
        this->decoder->Handle(), 0, static_cast<int>((static_cast<float>(g_soundMgr->sampleVolume) / this->radius) * (this->radius - nearest)) * 256
      );
    } else {
      BinkSetVolume(this->decoder->Handle(), 0, 0);
    }
  }
}

// OFFSET: 0x007B08D0
// FUNCTION: fn_52265
void NamedBinkMovie::Close() {
  if (this->decoder) {
    delete this->decoder;
    this->decoder = nullptr;
  }
}

// OFFSET: 0x007B0900
// FUNCTION: fn_52154
void BinkMovies::DeleteMovies() {
  std::for_each(this->m_movies.begin(), this->m_movies.end(), [](NamedBinkMovie* movie) {
    delete movie;
  });
}

#include "Contents/Items/ItemInfo.h"

// OFFSET: 0x006D54C0
// FUNCTION: fn_06571
bool ITEM_INFO::operator<(const ITEM_INFO& other) const {
  return this->displayName < other.displayName;
}


#include "Client/Session/Session.h"

// OFFSET: 0x00DE3B10
// FUNCTION: fn_23485
int CSession::FindShopId(std::string name) {
  std::string mapName = name;
  if (mapName.empty()) {
    mapName = this->m_navigationPlayerMap;
  }

  const auto found = this->m_nameToId.find(mapName);
  if (found == this->m_nameToId.end()) {
    return -1;
  }
  return found->second;
}

// OFFSET: 0x00E006E0
// FUNCTION: fn_23643
bool CSession::AddShopName(std::string name, int shopId) {
  if (this->FindShopId(name) != -1) {
    return true;
  }

  this->m_nameToId[name] = shopId;
  return false;
}

