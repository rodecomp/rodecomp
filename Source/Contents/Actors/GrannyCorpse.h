#ifndef RAGNAROK_SOURCE_CONTENTS_ACTORS_GRANNYCORPSE_H
#define RAGNAROK_SOURCE_CONTENTS_ACTORS_GRANNYCORPSE_H

#include "Contents/Actors/GameObject.h"
#include "Render/Renderer.h"
#include "Resource/Models/GrannyModelResource.h"

class CGrannyCorpse3d : public CGameObject {
public:
  explicit CGrannyCorpse3d(const char* name);
  ~CGrannyCorpse3d() override;
  bool OnProcess() override;
  void Render(int argument) override;
  bool UpdateAnimation();
  void Load();
  void Unload();

  /* 0010 */ vector3d position;
  /* 001C */ C3dGrannyModelRes* model;
  /* 0020 */ granny_model_instance* instance;
  /* 0024 */ granny_control* control;
  /* 0028 */ RenderCommand* commands[30];
  /* 00A0 */ GrannyPNT332Vertex* vertices[30];
  /* 0118 */ granny_system_clock clock;
  /* 0128 */ granny_system_clock startClock;
  /* 0138 */ float animationTime;
  /* 013C */ unsigned char padding_013C[4];
  /* 0140 */ int tick;
  /* 0144 */ float angle;
  /* 0148 */ unsigned char alpha;
  /* 0149 */ unsigned char padding_0149[3];
  /* 014C */ unsigned brightness;
  /* 0150 */ char name[0x108];
};

#endif
