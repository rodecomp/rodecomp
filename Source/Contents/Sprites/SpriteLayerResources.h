#ifndef RAGNAROK_SOURCE_CONTENTS_SPRITES_SPRITELAYERRESOURCES_H
#define RAGNAROK_SOURCE_CONTENTS_SPRITES_SPRITELAYERRESOURCES_H

class CActRes;
class CSprRes;

struct SpriteLayerResources {
  // INLINED
  SpriteLayerResources() : sprite(nullptr), action(nullptr) {
  }

  // INLINED
  SpriteLayerResources(CSprRes* sprite, CActRes* action) : sprite(sprite), action(action) {
  }

  // INLINED
  ~SpriteLayerResources() {
  }

  /* 0000 */ CSprRes* sprite;
  /* 0004 */ CActRes* action;
};

#endif
