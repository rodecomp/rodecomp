#include "Client/Application/ErrorDialog.h"
#include "File/File.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Resource/Models/AnimatedModelResource.h"
#include "Resource/Models/GrannyModelResource.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/ResourceByteReader.h"
#include "Resource/ResourceMgr.h"

#include <cstdlib>
#include <cstring>
#include <string>

// GLOBAL: gl_24742
GrannyAnimationLibrary g_grannyAnimationLibrary;

// INLINED
AnimatedModelFrame::AnimatedModelFrame() : vertices(nullptr), textureVertices(nullptr) {
}

// OFFSET: 0x00756680
// FUNCTION: fn_07994
AnimatedModelFrame::~AnimatedModelFrame() {
  if (this->vertices) {
    delete[] this->vertices;
  }

  if (this->textureVertices) {
    delete[] this->textureVertices;
  }
}

// OFFSET: 0x00759270
// FUNCTION: fn_45852
void AnimatedModelFrame::AllocateVertices(int count) {
  this->vertices = new AnimatedModelVertex[count];
}

// OFFSET: 0x00759200
// FUNCTION: fn_45851
void AnimatedModelFrame::AllocateTextureVertices(int count) {
  this->textureVertices = new ModelTextureVertex[count];
}

// OFFSET: 0x00755230
// FUNCTION: fn_45861
AnimatedModelNode::AnimatedModelNode() {
  this->textures = nullptr;
  this->parent = nullptr;
  this->model = nullptr;
  this->vertexCount = 0;
  this->faceCount = 0;
  this->frames = nullptr;
  this->faceColors = nullptr;
  this->faces = nullptr;
}

// OFFSET: 0x0075C920
// FUNCTION: fn_45848
void AnimatedModelNode::ReleaseGeometry() {
  if (this->frames) {
    delete[] this->frames;
    this->frames = nullptr;
  }

  if (this->faces) {
    delete[] this->faces;
    this->faces = nullptr;
  }

  if (this->faceColors) {
    delete[] this->faceColors;
    this->faceColors = nullptr;
  }

  if (this->textures) {
    for (int index = 0; index < this->textureCount; ++index) {
      this->textures[index]->Release();
      g_texMgr.Remove(this->textures[index]);
    }

    delete[] this->textures;
    this->textures = nullptr;
  }
}

// OFFSET: 0x00756540
// FUNCTION: fn_45847
AnimatedModelNode::~AnimatedModelNode() {
  this->ReleaseGeometry();
}

// OFFSET: 0x007550E0
// FUNCTION: fn_07979
C3dAnimModelRes::C3dAnimModelRes() {
  this->recordCount = 0;
  this->records = nullptr;
  this->frameCount = 0;
  this->animationLength = 0;
  this->speed = 1.0f;
  this->shade = ANIMATED_MODEL_SHADE_SMOOTH;
  this->origin.x = 0.0f;
  this->origin.y = 0.0f;
  this->origin.z = 0.0f;
  this->unknown_0150 = 0;
  this->alpha = 255;
}

// OFFSET: 0x00756480
// FUNCTION: fn_07993
C3dAnimModelRes::~C3dAnimModelRes() {
  this->Unload();
}

// OFFSET: 0x00756D60
// FUNCTION: fn_07997
AnimatedModelRecord::~AnimatedModelRecord() {
  delete[] this->names;
}

// OFFSET: 0x007521F0
// FUNCTION: fn_07956
C3dAnimModelRes* C3dAnimModelRes::Create() {
  return new C3dAnimModelRes;
}

// OFFSET: 0x0075C710
// FUNCTION: fn_08023
void C3dAnimModelRes::Unload() {
  if (this->records) {
    delete[] this->records;
    this->records = nullptr;
    this->recordCount = 0;
  }

  for (std::list<AnimatedModelNode*>::iterator it = this->nodes.begin(); it != this->nodes.end(); ++it) {
    delete *it;
  }

  this->nodes.erase(this->nodes.begin(), this->nodes.end());
}

// OFFSET: 0x00752390
// FUNCTION: fn_07958
bool C3dAnimModelRes::Load(const char* name) {
  CFile file;

  if (!file.Open(name, 0, true, false)) {
    return false;
  }

  char magic[5];
  unsigned char major;
  unsigned char minor;
  file.Read(magic, 4);
  magic[4] = 0;
  file.Read(&major, 1);
  file.Read(&minor, 1);

  if (major == 1 && minor >= 2) {
    file.Read(&this->speed, 4);
    file.Read(&this->origin, 12);
  }

  if (major == 1 && minor == 3) {
    file.Read(&this->alpha, 4);
  }

  file.Read(&this->shade, 4);
  file.Read(&this->frameCount, 4);
  file.Read(&this->animationLength, 4);
  unsigned char reserved[16];
  file.Read(reserved, sizeof(reserved));
  int textureCount;
  file.Read(&textureCount, 4);
  std::string* names = new std::string[textureCount];
  char field[40];

  for (int index = 0; index < textureCount; ++index) {
    file.Read(field, sizeof(field));
    names[index] = std::string(field);
  }

  std::string rootName;
  file.Read(field, sizeof(field));
  rootName = std::string(field);
  int nodeCount;
  file.Read(&nodeCount, 4);

  for (int index = 0; index < nodeCount; ++index) {
    AnimatedModelNode* node = new AnimatedModelNode;
    node->model = this;
    node->frames = new AnimatedModelFrame[this->frameCount];
    std::uint32_t header;
    file.Read(&header, 4);

    if (header != 0x12345678u) {
      ShowErrorDialog("data corrupt", 0);
      return false;
    }
    file.Read(field, sizeof(field));
    node->name = std::string(field);
    file.Read(field, sizeof(field));
    node->parentName = std::string(field);
    file.Read(&node->textureCount, 4);
    node->textures = new CTexture*[node->textureCount];

    for (int texture = 0; texture < node->textureCount; ++texture) {
      int id;
      file.Read(&id, 4);
      const std::string textureName = names[id];
      node->textures[texture] = g_texMgr.Load(textureName.c_str(), 0, false, true, false);
      node->textures[texture]->Retain();
    }

    file.Read(&node->vertexCount, 4);

    for (int frameIndex = 0; frameIndex < this->frameCount; ++frameIndex) {
      AnimatedModelFrame& frame = node->frames[frameIndex];
      frame.AllocateVertices(node->vertexCount);
      file.Read(node->frames[frameIndex].vertices, node->vertexCount * 12);
    }

    file.Read(&node->textureVertexCount, 4);
    file.Read(&node->sharedTextureVertices, 4);

    if (node->sharedTextureVertices) {
      AnimatedModelFrame& frame = node->frames[0];
      frame.AllocateTextureVertices(node->textureVertexCount);
      file.Read(node->frames[0].textureVertices, node->textureVertexCount * 12);
    } else {
      for (int frameIndex = 0; frameIndex < this->frameCount; ++frameIndex) {
        AnimatedModelFrame& frame = node->frames[frameIndex];
        frame.AllocateTextureVertices(node->textureVertexCount);
        file.Read(node->frames[frameIndex].textureVertices, node->textureVertexCount * 12);
      }
    }

    file.Read(&node->faceCount, 4);
    node->faceColors = new AnimatedModelFaceLight[node->faceCount];
    node->faces = new AnimatedModelFace[node->faceCount];
    file.Read(node->faces, node->faceCount * 24);
    this->nodes.push_back(node);
    std::uint32_t footer;
    file.Read(&footer, 4);

    if (footer != 0x12345678u) {
      ShowErrorDialog("data corrupt", 0);
      return false;
    }
  }

  file.Close();
  delete[] names;

  for (std::list<AnimatedModelNode*>::iterator it = this->nodes.begin(); it != this->nodes.end(); ++it) {
    if (!(*it)->parentName.empty()) {
      AnimatedModelNode* parent = FindNode((*it)->parentName.c_str());
      (*it)->parent = parent;
      parent->children.push_back(*it);
    }
  }

  this->rootNames.push_back(rootName.c_str());
  return true;
}

// OFFSET: 0x00759350
// FUNCTION: fn_46702
AnimatedModelNode* C3dAnimModelRes::FindNode(const char* name) {
  for (std::list<AnimatedModelNode*>::iterator candidate = this->nodes.begin(); candidate != this->nodes.end(); ++candidate) {
    if ((*candidate)->name == name) {
      return *candidate;
    }
  }
  return nullptr;
}

// OFFSET: 0x0075C9D0
// FUNCTION: fn_45856
void GrannyAnimationLibrary::Release() {
  this->FreeInstance();

  for (int job = 0; job < 100; ++job) {
    for (int action = 0; action < 20; ++action) {
      granny_animation*& animation = this->animations[job][action];
      if (animation) {
        animation = nullptr;
      }
    }
  }

  GrannyFreeLocalPose(this->localPose);
  GrannyFreeFile(this->file);
}

// OFFSET: 0x007566B0
// FUNCTION: fn_45849
GrannyAnimationLibrary::~GrannyAnimationLibrary() {
  if (this->instance) {
    this->Release();
  }
}

// OFFSET: 0x00755320
// FUNCTION: fn_52395
GrannyAnimationLibrary::GrannyAnimationLibrary() : instance(nullptr) {
  constexpr int jobCount = sizeof(this->animations) / sizeof(this->animations[0]);
  constexpr int actionCount = sizeof(this->animations[0]) / sizeof(this->animations[0][0]);
  for (int job = 0; job < jobCount; ++job) {
    for (int action = 0; action < actionCount; ++action) {
      this->animations[job][action] = nullptr;
    }
  }
}

// OFFSET: 0x00755340
// FUNCTION: fn_07981
C3dGrannyModelRes::C3dGrannyModelRes() {
  for (int i = 0; i < 3; ++i) {
    this->position[i] = 0.0f;
  }
  this->instance = nullptr;
  this->model = nullptr;
  this->job = 0;
  this->hairPivot = 0;
}

// OFFSET: 0x00756740
// FUNCTION: fn_45857
C3dGrannyModelRes::~C3dGrannyModelRes() {
  if (this->instance) {
    this->Release();
  }
}

// OFFSET: 0x00753540
// FUNCTION: fn_07961
C3dGrannyModelRes* C3dGrannyModelRes::Create() {
  return new C3dGrannyModelRes;
}

// OFFSET: 0x00753610
// FUNCTION: fn_07962
void C3dGrannyModelRes::Unload() {
  this->Release();
}

// OFFSET: 0x00759230
// FUNCTION: fn_45853
void C3dGrannyModelRes::InitializeTexture(GrannyTextureEntry& entry, const granny_texture* texture) {
  entry.name = texture->fromFileName;
  if (texture->textureType == 0 && texture->imageCount == 1) {
    entry.texture = this->CreateTexture(texture, 0);
  } else {
    ShowErrorDialog("This sample only works with single-image : ColorMapTextureType textures", 0);
  }
}

// OFFSET: 0x00753620
// FUNCTION: fn_07963
bool C3dGrannyModelRes::Load(const char* name) {
  bool result = false;

  if (!GrannyVersionsMatch_(2, 1, 0, 5)) {
    ShowErrorDialog("doesn't match the .h file used during compilation", 0);
    return false;
  }

  this->animations = &g_grannyAnimationLibrary;
  this->modelCount = 0;
  this->maxBoneCount = 0;
  this->textureCount = 0;
  this->animationMode = GRANNY_ANIMATION_MODE_DEFAULT;
  const char* cursor = std::strchr(name, '_');

  if (!cursor) {
    return false;
  }

  ++cursor;
  char number[10];
  int length = 0;

  while (*cursor != '.' && length < 4) {
    number[length] = *cursor;
    ++length, ++cursor;
  }

  number[length] = 0;
  this->job = std::atoi(number);
  CFile file;

  if (!file.Open(name, 0, true, false)) {
    ShowErrorDialog((std::string("Cannot find File : ") + std::string(name)).c_str(), 0);
    return false;
  }

  this->file = GrannyReadEntireFileFromMemory(file.GetSize(), file.GetData());
  file.Close();

  if (this->file) {
    granny_file_info* info = GrannyGetFileInfo(this->file);
    std::strcpy(this->fileName, name);

    if (info) {
      this->textureCount = info->textureCount;
      this->textures = new GrannyTextureEntry[this->textureCount];

      for (int index = 0; index < this->textureCount; ++index) {
        GrannyTextureEntry& entry = this->textures[index];
        entry.texture = nullptr;
        this->InitializeTexture(this->textures[index], info->textures[index]);
      }

      this->modelCount = info->modelCount;
      this->instance = new GrannyModelInstance;
      const granny_model* model = info->models[0];
      this->InstantiateModel(this->instance, model);
      this->skeleton = info->skeletons[0];
      this->model = model;
      this->localPose = GrannyNewLocalPose(this->maxBoneCount);

      if (this->deformBufferSize) {
        this->animationMode = GRANNY_ANIMATION_MODE_DEFORMABLE;
      }

      result = true;
    } else {
      ShowErrorDialog("Unable to access file data .gr2", 0);
    }

    GrannyFreeFileSection(this->file, 1);
    GrannyFreeFileSection(this->file, 2);
    GrannyFreeFileSection(this->file, 4);
    GrannyFreeFileSection(this->file, 5);
  } else {
    ShowErrorDialog("Unable to load file .gr2 (C3dGrannyModelRes :: Load)", 0);
  }

  this->animationDuration = 1920.0f;

  for (int index = 0; index < this->instance->meshCount; ++index) {
    if (GrannyGetMeshIndexCount(this->instance->meshes[index].mesh) / 3 > 10000) {
      ShowErrorDialog("too many vertex granny model!", 0);
    }
  }

  for (int i = 0; i < 3; ++i) {
    this->position[i] = 0.0f;
  }
  this->baseHeight = 10.0f;
  this->topHeight = 10.0f;
  return result;
}

// INLINED
C3dAnimModelRes::C3dAnimModelRes(const char* extension, const char* prefix) : origin{0.0f, 0.0f, 0.0f} {
  ResourceMgr::Instance().Register(extension, prefix, this);
}

// OFFSET: 0x0044CEC0
// FUNCTION: fn_49183
// GLOBAL: gl_25558
C3dAnimModelRes g_rsxPrototype("rsx", "model\\");

// INLINED
C3dGrannyModelRes::C3dGrannyModelRes(const char* extension, const char* prefix) {
  for (int i = 0; i < 3; ++i) {
    this->position[i] = 0.0f;
  }
  ResourceMgr::Instance().Register(extension, prefix, this);
}

// OFFSET: 0x0044CFF0
// FUNCTION: fn_49142
// GLOBAL: gl_25559
C3dGrannyModelRes g_gr2Prototype("gr2", "model\\3dmob\\");
