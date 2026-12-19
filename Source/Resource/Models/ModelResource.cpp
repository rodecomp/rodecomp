#include "Client/Application/ErrorDialog.h"
#include "Contents/Effects/Primitives/EffectPrim.h"
#include "Client/Session/Session.h"
#include "Contents/Jobs/JobId.h"
#include "File/File.h"
#include "File/ResourcePath.h"
#include "Render/DeviceContext/DCSurface.h"
#include "Render/Projection/RenderProjection.h"
#include "Render/Renderer.h"
#include "Render/Textures/Texture.h"
#include "Render/Textures/TextureCache.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Resource/Models/AnimatedModelResource.h"
#include "Resource/Models/GrannyModelResource.h"
#include "Resource/Models/ModelResource.h"
#include "Utility/Math/AffineMatrix.h"
#include "Resource/ResourceMgr.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <list>
#include <string>

// GLOBAL: gl_28812
char g_modelFilePath[MAX_PATH];
// GLOBAL: gl_24708
char g_modelPath[MAX_PATH];
// GLOBAL: gl_24734
char g_animationPath[MAX_PATH];
// GLOBAL: gl_24707
unsigned g_animationJobs[10] = {1288, 722, 1324, 1000, 1000, 1000, 1000, 1286, 1285, 1287};
// GLOBAL: gl_24706
const char* g_animationNames[5] = {"stand", "move", "attack", "dead", "damage"};

struct ModelFaceRecordV1 {
  // INLINED
  void CopyTo(ModelFace& face) const {
    face.vertices[0] = this->vertices[0];
    face.vertices[1] = this->vertices[1];
    face.vertices[2] = this->vertices[2];
    face.textureVertices[0] = this->textureVertices[0];
    face.textureVertices[1] = this->textureVertices[1];
    face.textureVertices[2] = this->textureVertices[2];
    face.texture = this->texture;
    face.twoSided = this->twoSided;
  }

  /* 0000 */ std::uint16_t vertices[3];
  /* 0006 */ std::uint16_t textureVertices[3];
  /* 000C */ std::uint16_t texture;
  /* 000E */ std::uint16_t padding;
  /* 0010 */ std::uint32_t twoSided;
};

struct ModelFaceRecord : ModelFaceRecordV1 {
  /* 0014 */ int smoothGroup;
};

struct ModelVolumeRecordV1 {
  // INLINED
  void CopyTo(ModelVolume& volume) const {
    for (int index = 0; index < 3; ++index) {
      volume.position.values[index] = this->position[index];
    }

    for (int index = 0; index < 3; ++index) {
      volume.rotation.values[index] = this->rotation[index];
    }

    for (int index = 0; index < 3; ++index) {
      volume.size.values[index] = this->size[index];
    }
  }

  /* 0000 */ float size[3]{};
  /* 000C */ float position[3]{};
  /* 0018 */ float rotation[3]{};
};

struct ModelVolumeRecord : ModelVolumeRecordV1 {
  /* 0024 */ int flag;
};

static_assert(sizeof(ModelFaceRecordV1) == 20);
static_assert(sizeof(ModelFaceRecord) == 24);
static_assert(sizeof(ModelVolumeRecordV1) == 36);
static_assert(sizeof(ModelVolumeRecord) == 40);
// OFFSET: 0x00755630
// FUNCTION: fn_07985
ModelNode::ModelNode() : model(nullptr), parent(nullptr), mesh(nullptr), alpha(255) {
}

// OFFSET: 0x007568E0
// FUNCTION: fn_07996
ModelNode::~ModelNode() {
  for (std::vector<CTexture*>::iterator it = this->textures.begin(); it != this->textures.end(); ++it) {
    if (*it) {
      (*it)->Release();
      g_texMgr.Remove(*it);
    }
  }

  this->textures.clear();
  if (this->mesh) {
    delete this->mesh;
    this->mesh = nullptr;
  }

  this->children.clear();
}

// INLINED
__forceinline ModelNodeV1::ModelNodeV1() = default;
// OFFSET: 0x00756A20
// FUNCTION: fn_45858
__declspec(noinline) ModelNodeV1::~ModelNodeV1() = default;
// OFFSET: 0x00756AA0
// FUNCTION: fn_45859
__declspec(noinline) ModelNodeV2::~ModelNodeV2() = default;
// OFFSET: 0x007553E0
// FUNCTION: fn_07982
__declspec(noinline) C3dModelRes::C3dModelRes() : major(0), shade(0), alpha(255) {
}

// OFFSET: 0x00755560
// FUNCTION: fn_07983
C3dModelResV1::C3dModelResV1() : animationLength(0) {
}

// INLINED
C3dModelResV1::~C3dModelResV1() = default;
// OFFSET: 0x00750A70
// FUNCTION: fn_07949
C3dModelResV1* C3dModelResV1::Create() {
  return new C3dModelResV1;
}

// OFFSET: 0x007593C0
// FUNCTION: fn_08012
__declspec(noinline) ModelNode* C3dModelRes::FindNode(const char* name) const {
  for (std::list<ModelNode*>::const_iterator it = this->nodes.begin(); it != this->nodes.end(); ++it) {
    if ((*it)->name.compare(name) == 0) {
      return *it;
    }
  }

  return nullptr;
}

// OFFSET: 0x00750950
// FUNCTION: fn_07948
void C3dModelRes::Unload() {
  for (ModelNode* node : this->nodes) {
    delete node;
  }

  this->nodes.clear();
  this->rootNames.clear();
  this->meshes.clear();
  for (ModelVolume* volume : this->volumes) {
    delete volume;
  }

  this->volumes.clear();
  this->movieNames.clear();
}

// INLINED
inline ShadeVector MatrixMult(const ShadeVector& vertex, const matrix& transform) {
  const float x = vertex.x;
  const float y = vertex.y;
  const float z = vertex.z;
  ShadeVector result;
  result.x = y * transform.values[3] + z * transform.values[6] + x * transform.values[0] + transform.values[9];
  result.y = y * transform.values[4] + z * transform.values[7] + x * transform.values[1] + transform.values[10];
  result.z = y * transform.values[5] + z * transform.values[8] + x * transform.values[2] + transform.values[11];
  return result;
}

// INLINED
static void SortModelFaces(ModelMesh& mesh) {
  std::sort(mesh.faces, mesh.faces + mesh.faceCount);
}

// OFFSET: 0x00750B10
// FUNCTION: fn_07950
bool C3dModelResV1::Load(const char* name) {
  CFile file;

  if (!file.Open(name, 0, true, false)) {
    return false;
  }

  char magic[5]{};
  file.Read(magic, 4);
  if (std::strcmp(magic, "GRSM") != 0) {
    ShowErrorDialog("모델파일이 아닙니다. 형식을 다시한번 확인해주세요.", 0);
    return false;
  }

  unsigned char major = 0;
  file.Read(&major, 1);
  this->major = major;
  unsigned char minor = 0;
  file.Read(&minor, 1);
  if (major != 1 || minor > 5) {
    ShowErrorDialog("지원되지 않는 버젼입니다. 내용물이 깨져있을 수 있습니다", 0);
    return false;
  }

  file.Read(&this->animationLength, 4);
  file.Read(&this->shade, 4);
  if (minor >= 4) {
    file.Read(&this->alpha, 1);
  } else {
    this->alpha = 255;
  }

  unsigned char reserved[16]{};
  file.Read(reserved, sizeof(reserved));
  std::vector<std::string> textureNames;
  {
    int textureCount = 0;
    file.Read(&textureCount, 4);
    char textureName[40]{};

    for (int index = 0; index < textureCount; ++index) {
      file.Read(textureName, sizeof(textureName));
      textureNames.push_back(std::string(textureName));
      if (std::strstr(textureName, ".bik")) {
        this->movieNames.push_back(std::string(textureName));
      }
    }
  }

  char rootName[40]{};
  file.Read(rootName, sizeof(rootName));
  int nodeCount = 0;
  file.Read(&nodeCount, 4);
  for (int nodeIndex = 0; nodeIndex < nodeCount; ++nodeIndex) {
    ModelNodeV1* node = new ModelNodeV1;
    node->model = this;
    node->alpha = this->alpha;
    char field[40]{};
    file.Read(field, sizeof(field));
    node->name = field;
    file.Read(field, sizeof(field));
    node->parentName = field;
    int textureCount = 0;
    file.Read(&textureCount, 4);
    for (int index = 0; index < textureCount; ++index) {
      int textureIndex = 0;
      file.Read(&textureIndex, 4);
      CTexture* texture = g_texMgr.Load(textureNames[textureIndex].c_str(), 0, false, true, false);
      node->textures.push_back(texture);
      if (texture) {
        texture->Retain();
      }
    }

    matrix transform;
    file.Read(&transform, sizeof(transform));
    file.Read(node->position, sizeof(node->position));
    file.Read(&node->angle, 4);
    file.Read(node->axis, sizeof(node->axis));
    file.Read(node->scale, sizeof(node->scale));
    node->mesh = new ModelMesh;
    int vertexCount = 0;
    file.Read(&vertexCount, 4);
    node->mesh->vertexCount = vertexCount;
    ShadeVector* vertices = new ShadeVector[vertexCount];
    file.Read(vertices, static_cast<unsigned>(vertexCount) * 12u);
    node->mesh->vertices = reinterpret_cast<std::array<float, 3>*>(vertices);
    for (int index = 0; index < vertexCount; ++index) {
      ShadeVector& vertex = vertices[index];
      vertex = MatrixMult(vertex, transform);
    }

    int textureVertexCount = 0;
    file.Read(&textureVertexCount, 4);
    node->mesh->textureVertexCount = textureVertexCount;
    ModelTextureVertex* textureVertices = new ModelTextureVertex[textureVertexCount];

    if (minor == 1) {
      for (int index = 0; index < textureVertexCount; ++index) {
        float uv[2];
        file.Read(uv, sizeof(uv));
        textureVertices[index].u = uv[0];
        textureVertices[index].shaded = 0xFFFFFFFFu;
        textureVertices[index].v = uv[1];
      }
    } else {
      file.Read(textureVertices, static_cast<unsigned>(textureVertexCount) * 12u);
    }

    node->mesh->textureVertices = textureVertices;
    int faceCount = 0;
    file.Read(&faceCount, 4);
    node->mesh->faceCount = faceCount;
    ModelFace* faces = new ModelFace[faceCount];

    if (minor == 1) {
      for (int index = 0; index < faceCount; ++index) {
        ModelFace& face = faces[index];
        ModelFaceRecordV1 record;
        file.Read(&record, sizeof(record));
        record.CopyTo(face);
        if (face.smoothing.empty()) {
          face.smoothing.push_back(0);
        }
      }
    } else {
      for (int index = 0; index < faceCount; ++index) {
        ModelFace& face = faces[index];
        ModelFaceRecord record;
        file.Read(&record, sizeof(record));
        record.CopyTo(face);
        if (face.smoothing.empty()) {
          face.smoothing.push_back(record.smoothGroup);
        }
      }
    }

    node->mesh->faces = faces;
    std::sort(node->mesh->faces, node->mesh->faces + node->mesh->faceCount);
    node->mesh->CalculateNormals();
    node->rotationKeys.Read(file);
    this->nodes.push_back(node);
    this->meshes[node->name] = node->mesh;
  }

  for (auto it = this->nodes.begin(); it != this->nodes.end(); ++it) {
    ModelNode* node = *it;
    if (!node->parentName.empty()) {
      ModelNode* parent = this->FindNode(node->parentName.c_str());
      node->parent = parent;
      parent->children.push_back(*it);
    }
  }

  this->rootNames.push_back(std::string(rootName));
  int volumeCount = 0;
  file.Read(&volumeCount, 4);
  if (major == 1) {
    if (minor > 2) {
      for (int index = 0; index < volumeCount; ++index) {
        auto* volume = new ModelVolume;
        ModelVolumeRecord record;
        file.Read(&record, sizeof(record));
        volume->flag = record.flag;
        record.CopyTo(*volume);
        if (volume->flag == 0) {
          volume->size.values[0] = volume->size.values[0] + g_masterReachDistance;
          volume->size.values[2] = volume->size.values[2] + g_masterReachDistance;
        }

        this->volumes.push_back(volume);
      }
    } else if (minor == 2) {
      for (int index = 0; index < volumeCount; ++index) {
        auto* volume = new ModelVolume;
        ModelVolumeRecordV1 record{};
        file.Read(&record, sizeof(record));
        volume->flag = 0;
        record.CopyTo(*volume);
        this->volumes.push_back(volume);
      }
    }
  }

  this->sourceName = name;
  file.Close();
  return true;
}

// OFFSET: 0x007577E0
// FUNCTION: fn_08006
void C3dGrannyModelRes::RebindMeshes(const C3dGrannyModelRes& target) {
  GrannyModelInstance* instance = this->instance;
  for (int index = 0; index < this->instance->meshCount; ++index) {
    GrannyMeshEntry& entry = instance->meshes[index];
    GrannyFreeMeshBinding(entry.binding);
    entry.binding = GrannyNewMeshBinding(entry.mesh, this->skeleton, target.skeleton);
  }
}

// OFFSET: 0x00759430
// FUNCTION: fn_45846
__forceinline GrannyTextureEntry* C3dGrannyModelRes::FindMaterialTexture(const granny_material* material) const {
  const granny_texture* texture = GrannyGetMaterialTextureByType(material, 2);
  if (texture) {
    for (int index = 0; index < this->textureCount; ++index) {
      GrannyTextureEntry* entry = &this->textures[index];
      if (std::strcmp(entry->name, texture->fromFileName) == 0) {
        return entry;
      }
    }
  }

  return nullptr;
}

// OFFSET: 0x00758B30
// FUNCTION: fn_45844
__forceinline void C3dGrannyModelRes::InitializeMesh(GrannyMeshEntry& entry, granny_mesh* mesh, granny_model_instance* instance) {
  entry.mesh = mesh;
  granny_skeleton* skeleton = GrannyGetSourceSkeleton(instance);
  entry.binding = GrannyNewMeshBinding(mesh, skeleton, skeleton);
  const unsigned int indexCount = GrannyGetMeshIndexCount(mesh);
  entry.indices = new std::uint16_t[indexCount];
  if (indexCount != 0) {
    GrannyCopyMeshIndices(mesh, 2, entry.indices);
  }

  const int vertexBytes = GrannyGetMeshVertexCount(mesh) * 32;
  entry.vertices = nullptr;
  if (GrannyMeshIsRigid(mesh)) {
    entry.vertices = new unsigned char[vertexBytes];
    GrannyCopyMeshVertices(mesh, GrannyPNT332VertexType, entry.vertices);
    entry.deformer = nullptr;
  } else {
    if (this->deformBufferSize < vertexBytes) {
      this->deformBufferSize = vertexBytes;
    }

    entry.deformer = GrannyNewMeshDeformer(GrannyGetMeshVertexType(mesh), GrannyPNT332VertexType, 2);
    if (!entry.deformer) {
      ShowErrorDialog("Granny didn't find a matching deformer for the vertex format used by mesh", 0);
    }
  }

  entry.materialCount = mesh->materialBindingCount;
  entry.textures = new GrannyTextureEntry*[entry.materialCount];

  for (int material = 0; material < entry.materialCount; ++material) {
    entry.textures[material] = this->FindMaterialTexture(mesh->materialBindings[material].material);
  }
}

// OFFSET: 0x00758E40
// FUNCTION: fn_08009
void C3dGrannyModelRes::InstantiateModel(GrannyModelInstance* target, const granny_model* model) {
  const int boneCount = model->skeleton->boneCount;
  if (this->maxBoneCount < boneCount) {
    this->maxBoneCount = boneCount;
  }

  target->instance = GrannyInstantiateModel(model);
  target->worldPose = GrannyNewWorldPose(boneCount);
  target->meshCount = model->meshBindingCount;
  target->meshes = new GrannyMeshEntry[target->meshCount];

  for (int index = 0; index < target->meshCount; ++index) {
    this->InitializeMesh(target->meshes[index], model->meshBindings[index].mesh, target->instance);
  }
}

// OFFSET: 0x00759090
// FUNCTION: fn_08010
CTexture* C3dGrannyModelRes::CreateTexture(const granny_texture* texture, int) {
  const bool hasAlpha = GrannyTextureHasAlpha(texture);
  const int width = texture->width;
  const int height = texture->height;
  unsigned char* source = new unsigned char[height * width * 4];
  unsigned char* pixels = new unsigned char[height * width * 4];
  GrannyCopyTextureImage(texture, 0, 0, GrannyRGBA8888PixelFormat, width, height, width * 4, source);
  unsigned char red;
  unsigned char green;
  unsigned char blue;
  unsigned char alpha;
  int sourceIndex = 0;
  int pixelIndex = 0;
  int format;
  if (hasAlpha) {
    for (int y = 0; y < height; ++y) {
      for (int x = 0; x < width; ++x) {
        red = source[sourceIndex + 0];
        green = source[sourceIndex + 1];
        blue = source[sourceIndex + 2];
        alpha = source[sourceIndex + 3];
        pixels[pixelIndex + 0] = blue;
        pixels[pixelIndex + 1] = green;
        pixels[pixelIndex + 2] = red;
        pixels[pixelIndex + 3] = alpha;
        pixelIndex += 4, sourceIndex += 4;
      }
    }

    format = 1;
  } else {
    for (int y = 0; y < height; ++y) {
      for (int x = 0; x < width; ++x) {
        red = source[sourceIndex + 0];
        green = source[sourceIndex + 1];
        blue = source[sourceIndex + 2];
        alpha = source[sourceIndex + 3];
        pixels[pixelIndex + 0] = blue;
        pixels[pixelIndex + 1] = green;
        pixels[pixelIndex + 2] = red;
        pixels[pixelIndex + 3] = 0xFF;
        pixelIndex += 4, sourceIndex += 4;
      }
    }

    format = 0;
  }

  CTexture* result = g_texMgr.Upload(width, height, reinterpret_cast<const std::uint32_t*>(pixels), format, 0, false, false, false);
  delete[] pixels;
  delete[] source;
  return result;
}

// OFFSET: 0x00759330
// FUNCTION: fn_08011
void C3dGrannyModelRes::FreeControl(granny_control* control) {
  if (control) {
    GrannySetControlActive(control, false);
    GrannyFreeControl(control);
  }
}

// OFFSET: 0x007598B0
// FUNCTION: fn_08019
granny_file* GrannyAnimationLibrary::ReadAnimationFile(const char* name, const char* suffix) {
  CFile file;
  std::sprintf(g_animationPath, "%s%s.gr2", name, suffix);
  if (!file.Open(g_animationPath, 0, true, false)) {
    ShowErrorDialog((std::string("Cannot find File : ") + std::string(g_animationPath)).c_str(), 0);
    return nullptr;
  }

  granny_file* result = GrannyReadEntireFileFromMemory(file.GetSize(), file.GetData());
  file.Close();
  return result;
}

// OFFSET: 0x00759BC0
// FUNCTION: fn_48555
granny_file* GrannyAnimationLibrary::ReadModelFile(const char* name, const char* suffix) {
  std::sprintf(g_modelFilePath, "%s%s.gr2", name, suffix);
  CFile file;

  if (!file.Open(g_modelFilePath, 0, true, false)) {
    ShowErrorDialog((std::string("Cannot find File : ") + std::string(g_modelFilePath)).c_str(), 0);
    return nullptr;
  }

  granny_file* result = GrannyReadEntireFileFromMemory(file.GetSize(), file.GetData());
  file.Close();
  return result;
}

// OFFSET: 0x007594B0
// FUNCTION: fn_08013
__declspec(noinline) void GrannyAnimationLibrary::FreeInstance() {
  if (GrannyModelInstance* instance = this->instance) {
    for (int index = 0; index < instance->meshCount; ++index) {
      GrannyMeshEntry& entry = instance->meshes[index];
      GrannyFreeMeshBinding(entry.binding);
      GrannyFreeMeshDeformer(entry.deformer);
      delete entry.indices;
    }

    GrannyFreeModelInstance(instance->instance);
    GrannyFreeWorldPose(instance->worldPose);
    delete[] instance->meshes;
  }

  delete this->instance;
  this->instance = nullptr;
}

// OFFSET: 0x00759550
// FUNCTION: fn_08014
void C3dModelRes::ForEachRootName(std::function<void(const std::string&)> callback) const {
  std::for_each(this->rootNames.begin(), this->rootNames.end(), callback);
}

// OFFSET: 0x007597A0
// FUNCTION: fn_08015
int C3dGrannyModelRes::GetTriangleCount(int mesh) const {
  return GrannyGetMeshIndexCount(this->instance->meshes[mesh].mesh) / 3;
}

// OFFSET: 0x007597E0
// FUNCTION: fn_08016
const void* C3dGrannyModelRes::GetRigidVertices(int mesh) const {
  const GrannyMeshEntry& entry = this->instance->meshes[mesh];

  if (GrannyMeshIsRigid(entry.mesh)) {
    return entry.vertices;
  }

  return nullptr;
}

// OFFSET: 0x00759820
// FUNCTION: fn_08017
void GrannyAnimationLibrary::Initialize() {
}

// OFFSET: 0x00759830
// FUNCTION: fn_08018
bool C3dModelRes::Load(const char*) {
  return false;
}

// OFFSET: 0x00758A60
// FUNCTION: fn_45843
__forceinline void GrannyAnimationLibrary::InitializeMesh(GrannyMeshEntry& entry, granny_mesh* mesh, granny_model_instance* instance) {
  entry.mesh = mesh;
  granny_skeleton* skeleton = GrannyGetSourceSkeleton(instance);
  entry.binding = GrannyNewMeshBinding(mesh, skeleton, skeleton);
  const unsigned int indexCount = GrannyGetMeshIndexCount(mesh);
  entry.indices = new std::uint16_t[indexCount];
  if (indexCount != 0) {
    GrannyCopyMeshIndices(mesh, 2, entry.indices);
  }

  const int vertexBytes = GrannyGetMeshVertexCount(mesh) * 32;
  if (GrannyMeshIsRigid(mesh)) {
    entry.deformer = nullptr;
  } else {
    if (this->deformBufferSize < vertexBytes) {
      this->deformBufferSize = vertexBytes;
    }

    entry.deformer = GrannyNewMeshDeformer(GrannyGetMeshVertexType(mesh), GrannyPNT332VertexType, 2);
    if (!entry.deformer) {
      ShowErrorDialog("Granny didn't find a matching deformer for the vertex format used by mesh", 0);
    }
  }
}

// OFFSET: 0x00758CE0
// FUNCTION: fn_45845
__forceinline void GrannyAnimationLibrary::InstantiateModel(GrannyModelInstance* target, const granny_model* model) {
  const int boneCount = model->skeleton->boneCount;

  if (this->maxBoneCount < boneCount) {
    this->maxBoneCount = boneCount;
  }

  target->instance = GrannyInstantiateModel(model);
  target->worldPose = GrannyNewWorldPose(boneCount);
  target->meshCount = model->meshBindingCount;
  target->meshes = new GrannyMeshEntry[target->meshCount];

  for (int index = 0; index < target->meshCount; ++index) {
    this->InitializeMesh(target->meshes[index], model->meshBindings[index].mesh, target->instance);
  }
}

// OFFSET: 0x00759840
// FUNCTION: fn_45855
__forceinline granny_animation* GrannyAnimationLibrary::LoadAnimation(const GrannyModelInstance* instance, char* name, const char* suffix) {
  granny_animation* animation = nullptr;
  if (char* extension = std::strchr(name, '.')) {
    *extension = '\0';
  }

  if (granny_file* file = this->ReadAnimationFile(name, suffix)) {
    if (granny_file_info* info = GrannyGetFileInfo(file)) {
      if (instance->instance && info->animationCount == 1) {
        animation = info->animations[0];
      } else {
        ShowErrorDialog("This sample only supports single-animation files", 0);
      }
    }
  }
  return animation;
}

// OFFSET: 0x00757390
// FUNCTION: fn_08005
bool GrannyAnimationLibrary::Load(const char* name, int job, int action) {
  bool result = false;

  if (!GrannyVersionsMatch_(2, 1, 0, 5)) {
    ShowErrorDialog("doesn't match the .h file used during compilation", 0);
    return false;
  }

  this->modelCount = 0;
  this->maxBoneCount = 0;
  this->textureCount = 0;
  this->animationMode = GRANNY_ANIMATION_MODE_DEFAULT;
  CFile file;

  if (!file.Open(name, 0, true, false)) {
    return false;
  }

  this->file = GrannyReadEntireFileFromMemory(file.GetSize(), file.GetData());
  file.Close();
  if (!this->file) {
    return false;
  }

  granny_file_info* info = GrannyGetFileInfo(this->file);
  std::strcpy(this->fileName, name);
  if (info) {
    this->textureCount = info->textureCount;
    this->modelCount = info->modelCount;

    if (this->instance) {
      this->FreeInstance();
    }

    GrannyModelInstance* instance = new GrannyModelInstance;
    this->instance = instance;
    this->InstantiateModel(instance, info->models[0]);
    if (info->animationCount != 0) {
      granny_animation* animation = this->LoadAnimation(instance, this->fileName, "");
      this->animations[job][action] = animation;
      if (!animation) {
        return false;
      }
    }

    this->localPose = GrannyNewLocalPose(this->maxBoneCount);
    if (this->deformBufferSize != 0) {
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
  this->animationDuration = 1920.0f;
  return result;
}

// OFFSET: 0x007596D0
// FUNCTION: fn_45854
granny_animation* GrannyAnimationLibrary::GetAnimation(int job, int action) {
  granny_animation* const& animation = this->animations[job][action];
  if (animation) {
    return animation;
  }

  g_modelPath[0] = '\0';
  if (job < 0 || job > JT_WIZARD || action < 0 || action > 4) {
    return nullptr;
  }
  if (action == 0) {
    std::sprintf(g_modelPath, "model\\3dmob\\%s", g_session.GetJobName(g_animationJobs[job], -1));
  } else {
    std::sprintf(g_modelPath, "model\\3dmob_bone\\%d_%s.gr2", job, g_animationNames[action]);
  }
  if (!g_modelPath[0] || !ResourceExists(g_modelPath, 0)) {
    return nullptr;
  }
  if (job != JT_SWORDMAN) {
    this->Load(g_modelPath, job, action);
  }
  return animation;
}

// OFFSET: 0x00757270
// FUNCTION: fn_08004
granny_control* C3dGrannyModelRes::PlayAnimation(unsigned action, granny_model_instance* instance, granny_control* control, int loopCount) {
  if (control == nullptr) {
    granny_animation* animation = this->animations->GetAnimation(this->job, action);
    if (animation == nullptr) {
      return nullptr;
    }
    control = GrannyPlayControlledAnimation(0.0f, animation, instance);
    if (control == nullptr) {
      return nullptr;
    }
    GrannySetControlLoopCount(control, loopCount);
  } else {
    GrannySetControlActive(control, true);
  }
  return control;
}

// INLINED
static void TransformPoint(vector3d& result, const float* point, const matrix& transform) {
  result.x = point[1] * transform.values[3];
  result.x += point[0] * transform.values[0];
  result.x += point[2] * transform.values[6];
  result.x += transform.values[9];
  result.y = point[0] * transform.values[1] + point[1] * transform.values[4] + point[2] * transform.values[7] + transform.values[10];
  result.z = point[0] * transform.values[2] + point[1] * transform.values[5] + point[2] * transform.values[8] + transform.values[11];
}

// OFFSET: 0x00758710
// FUNCTION: fn_08008
bool C3dGrannyModelRes::ProjectBounds(float* rect, const matrix& view, const matrix& world, const float* eye) const {
  matrix transform;
  transform.MakeZRotation(3.141592f);
  vector3d source;
  TransformPoint(source, this->position, transform);
  transform.Compose(world, view);
  vector3d projected;
  projected.x = source.x * transform.values[0] + source.y * transform.values[3] + source.z * transform.values[6] + transform.values[9];
  projected.y = source.x * transform.values[1] + source.y * transform.values[4] + source.z * transform.values[7] + transform.values[10];
  projected.z = source.x * transform.values[2] + source.y * transform.values[5] + source.z * transform.values[8] + transform.values[11];

  vector3d toEye;
  toEye.x = eye[0];
  toEye.y = eye[1];
  toEye.z = eye[2];
  toEye -= source;
  const float length = SquareRoot(toEye.x * toEye.x + toEye.y * toEye.y + toEye.z * toEye.z);
  const float inverse = 1.0f / length;
  toEye.x *= inverse;
  toEye.y *= inverse;
  toEye.z *= inverse;

  toEye.y = std::fabs(toEye.y);
  if (toEye.y > 1.0f) {
    toEye.y = 1.0f;
  }

  const float height = this->topHeight - (this->topHeight - this->baseHeight) * toEye.y;
  const float widthSquared = this->baseHeight * this->baseHeight * 0.5f;
  const float halfWidth = SquareRoot(widthSquared);
  const float heightSquared = height * height * 0.5f;
  const float halfHeight = SquareRoot(heightSquared);
  float x = projected.x - halfWidth;
  float y = projected.y - halfHeight;
  rect[4] = 1.0f / projected.z;
  CRenderer* horizontal = g_renderer;
  rect[0] = x * horizontal->viewport.scaleX * rect[4] + static_cast<float>(horizontal->viewport.clipCenterX);
  CRenderer* vertical = g_renderer;
  rect[1] = y * vertical->viewport.scaleY * rect[4] + static_cast<float>(vertical->viewport.clipCenterY);
  x = projected.x + halfWidth;
  y = projected.y + halfHeight;
  rect[2] = x * horizontal->viewport.scaleX * rect[4] + static_cast<float>(horizontal->viewport.clipCenterX);
  rect[3] = y * vertical->viewport.scaleY * rect[4] + static_cast<float>(vertical->viewport.clipCenterY);
  if (static_cast<unsigned>(rect[0]) > g_renderer->viewport.width && static_cast<unsigned>(rect[2]) > g_renderer->viewport.width &&
      static_cast<unsigned>(rect[1]) > g_renderer->viewport.height && static_cast<unsigned>(rect[3]) > g_renderer->viewport.height) {
    return false;
  }

  return true;
}

namespace {
  // INLINED
  float Magnitude(const ShadeVector& v) {
    const float y = v.y;
    const float x = v.x;
    const float z = v.z;
    return SquareRoot(x * x + y * y + z * z);
  }

  // INLINED
  void Normalize(ShadeVector& v) {
    const float inverse = 1.0f / SquareRoot(v.x * v.x + v.y * v.y + v.z * v.z);
    v.x *= inverse;
    const float y = v.y * inverse;
    const float z = v.z * inverse;
    v.z = z;
    v.y = y;
  }

  // INLINED
  void NormalizeVertex(ShadeVector& v) {
    const float y = v.y;
    const float x = v.x;
    const float z = v.z;
    const float inverse = 1.0f / SquareRoot(x * x + y * y + z * z);
    v.x *= inverse;
    v.y *= inverse;
    v.z *= inverse;
  }

  // INLINED
  vector3d operator-(const vector3d& a, const vector3d& b) {
    return vector3d{a.x - b.x, a.y - b.y, a.z - b.z};
  }

  // INLINED
  void CrossProduct(vector3d& out, const vector3d& a, const vector3d& b) {
    out.x = a.y * b.z - a.z * b.y;
    out.y = a.z * b.x - a.x * b.z;
    out.z = a.x * b.y - a.y * b.x;
  }

}

// OFFSET: 0x00757850
// FUNCTION: fn_08007
void AnimatedModelNode::CalcFaceLight(const float* matrix, int frame, const float* light, const float* diffuse, const float* ambient, int shadeType, int alpha) {
  // GLOBAL: gl_24735
  static ShadeVector faceNormals[30000];
  // GLOBAL: gl_24736
  static ShadeVector vertexNormals[30000];
  std::list<int> groups[32];

  int faceIndex = 0;
  switch (shadeType) {
  case ANIMATED_MODEL_SHADE_NONE: {
    for (; faceIndex < this->faceCount; ++faceIndex) {
      const std::uint32_t color = (alpha << 24) + 0xFFFFFF;
      this->faceColors[faceIndex].color[0] = color;
      this->faceColors[faceIndex].color[1] = color;
      this->faceColors[faceIndex].color[2] = color;
    }
    break;
  }
  case ANIMATED_MODEL_SHADE_FLAT: {
    for (; faceIndex < this->faceCount; ++faceIndex) {
      const AnimatedModelFace& face = this->faces[faceIndex];
      const AnimatedModelVertex* vertices = this->frames[frame].vertices;
      const std::array<float, 3>& p0 = vertices[face.vertices[0]].position;
      const std::array<float, 3>& p1 = vertices[face.vertices[1]].position;
      const std::array<float, 3>& p2 = vertices[face.vertices[2]].position;
      const vector3d v0{p0[0] * matrix[0] + p0[1] * matrix[3] + p0[2] * matrix[6] + matrix[9],
                        p0[0] * matrix[1] + p0[1] * matrix[4] + p0[2] * matrix[7] + matrix[10],
                        p0[0] * matrix[2] + p0[1] * matrix[5] + p0[2] * matrix[8] + matrix[11]};
      const vector3d v1{p1[0] * matrix[0] + p1[1] * matrix[3] + p1[2] * matrix[6] + matrix[9],
                        p1[0] * matrix[1] + p1[1] * matrix[4] + p1[2] * matrix[7] + matrix[10],
                        p1[0] * matrix[2] + p1[1] * matrix[5] + p1[2] * matrix[8] + matrix[11]};
      const vector3d v2{p2[0] * matrix[0] + p2[1] * matrix[3] + p2[2] * matrix[6] + matrix[9],
                        p2[0] * matrix[1] + p2[1] * matrix[4] + p2[2] * matrix[7] + matrix[10],
                        p2[0] * matrix[2] + p2[1] * matrix[5] + p2[2] * matrix[8] + matrix[11]};
      vector3d normal;
      CrossProduct(normal, v2 - v1, v2 - v0);
      const float inverse = 1.0f / SquareRoot(normal.y * normal.y + normal.x * normal.x + normal.z * normal.z);
      normal *= inverse;
      const float dot = normal.x * light[0] + normal.y * light[1] + normal.z * light[2];
      const float intensity = dot < 0.0f ? 0.0f : dot;
      const float redLevel = intensity * diffuse[0] + ambient[0];
      const float red = redLevel > 1.0f ? 1.0f : redLevel;
      const float greenLevel = intensity * diffuse[1] + ambient[1];
      const float green = greenLevel > 1.0f ? 1.0f : greenLevel;
      const float blueLevel = intensity * diffuse[2] + ambient[2];
      const float blue = blueLevel > 1.0f ? 1.0f : blueLevel;

      for (int corner = 0; corner < 3; ++corner) {
        int source = frame;
        if (this->sharedTextureVertices) {
          source = 0;
        }
        const ModelTextureVertex& textureVertex = this->frames[source].textureVertices[face.textureVertices[corner]];
        const float scale = textureVertex.shaded ? 128.0f : 255.0f;
        this->faceColors[faceIndex].color[corner] = ((((alpha << 8) | static_cast<int>(scale * red)) << 8 | static_cast<int>(scale * green)) << 8) | static_cast<int>(scale * blue);
      }
    }
    break;
  }
  case ANIMATED_MODEL_SHADE_SMOOTH: {
    ShadeVector* nextNormal = faceNormals;
    for (; faceIndex < this->faceCount; ++faceIndex, ++nextNormal) {
      const AnimatedModelFace& face = this->faces[faceIndex];
      const AnimatedModelVertex* vertices = this->frames[frame].vertices;
      const std::array<float, 3>& p0 = vertices[face.vertices[0]].position;
      const std::array<float, 3>& p1 = vertices[face.vertices[1]].position;
      const std::array<float, 3>& p2 = vertices[face.vertices[2]].position;
      const vector3d v0{p0[0] * matrix[0] + p0[1] * matrix[3] + p0[2] * matrix[6] + matrix[9],
                        p0[0] * matrix[1] + p0[1] * matrix[4] + p0[2] * matrix[7] + matrix[10],
                        p0[0] * matrix[2] + p0[1] * matrix[5] + p0[2] * matrix[8] + matrix[11]};
      const vector3d v1{p1[0] * matrix[0] + p1[1] * matrix[3] + p1[2] * matrix[6] + matrix[9],
                        p1[0] * matrix[1] + p1[1] * matrix[4] + p1[2] * matrix[7] + matrix[10],
                        p1[0] * matrix[2] + p1[1] * matrix[5] + p1[2] * matrix[8] + matrix[11]};
      const vector3d v2{p2[0] * matrix[0] + p2[1] * matrix[3] + p2[2] * matrix[6] + matrix[9],
                        p2[0] * matrix[1] + p2[1] * matrix[4] + p2[2] * matrix[7] + matrix[10],
                        p2[0] * matrix[2] + p2[1] * matrix[5] + p2[2] * matrix[8] + matrix[11]};
      const vector3d a = v2 - v0;
      const vector3d b = v2 - v1;
      nextNormal->x = b.y * a.z - b.z * a.y;
      nextNormal->y = a.x * b.z - b.x * a.z;
      nextNormal->z = b.x * a.y - a.x * b.y;
      Normalize(*nextNormal);
      groups[face.smoothGroup].push_back(faceIndex);
    }

    for (int group = 0; group < 32; ++group) {
      if (groups[group].empty()) {
        continue;
      }

      for (int vertex = 0; vertex < this->vertexCount; ++vertex) {
        ShadeVector& normal = vertexNormals[vertex];
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;

        for (int index = 0; index < this->faceCount; ++index) {
          const AnimatedModelFace& face = this->faces[index];
          if (face.smoothGroup == group && (face.vertices[0] == vertex || face.vertices[1] == vertex || face.vertices[2] == vertex)) {
            const ShadeVector& faceNormal = faceNormals[index];
            normal.x += faceNormal.x;
            normal.y += faceNormal.y;
            normal.z += faceNormal.z;
          }
        }

        if (Magnitude(normal) != 0.0f) {
          NormalizeVertex(normal);
        }
      }

      for (auto it = groups[group].begin(); it != groups[group].end(); it++) {
        const AnimatedModelFace& face = this->faces[*it];

        for (int corner = 0; corner < 3; ++corner) {
          const int source = this->sharedTextureVertices == 0 ? frame : 0;
          const ShadeVector& normal = vertexNormals[face.vertices[corner]];
          float product = normal.x * light[0] + normal.y * light[1] + normal.z * light[2];
          if (product < 0.0f) {
            product = 0.0f;
          }
          float red;
          float green;
          float blue;
          int intRed;
          int intGreen;
          int intBlue;
          red = ambient[0] + product * diffuse[0];
          if (red > 1.0f) {
            red = 1.0f;
          }
          green = ambient[1] + product * diffuse[1];
          if (green > 1.0f) {
            green = 1.0f;
          }
          blue = ambient[2] + product * diffuse[2];
          if (blue > 1.0f) {
            blue = 1.0f;
          }
          const ModelTextureVertex& textureVertex = this->frames[source].textureVertices[face.textureVertices[corner]];
          if (textureVertex.shaded) {
            intBlue = static_cast<int>(blue * 128.0f);
            intGreen = static_cast<int>(green * 128.0f);
            intRed = static_cast<int>(red * 128.0f);
          } else {
            intRed = static_cast<int>(red * 255.0f);
            intGreen = static_cast<int>(green * 255.0f);
            intBlue = static_cast<int>(blue * 255.0f);
          }
          this->faceColors[*it].color[corner] = (((alpha << 8 | intRed) << 8 | intGreen) << 8) | intBlue;
        }
      }
    }
    break;
  }
  default: {
    for (; faceIndex < this->faceCount; ++faceIndex) {
      const std::uint32_t color = (alpha << 24) + 0xFFFFFF;
      this->faceColors[faceIndex].color[0] = color;
      this->faceColors[faceIndex].color[1] = color;
      this->faceColors[faceIndex].color[2] = color;
    }

    ShowErrorDialog("Invalid Shade Type", 0);
    break;
  }
  }

  auto child = this->children.begin();
  while (child != this->children.end()) {
    AnimatedModelNode* node = *child;
    node->CalcFaceLight(matrix, frame, light, diffuse, ambient, shadeType, alpha);
    child++;
  }
  { std::string unused; }
}

// OFFSET: 0x0075CB30
// FUNCTION: fn_08025
const void* C3dGrannyModelRes::GetMeshRenderData(
  int mesh, CTexture** texture, std::uint16_t** indices, int* triangleCount, matrix* transform, granny_world_pose* pose
) {
  return this->GetMeshRenderData(this->instance, mesh, texture, indices, triangleCount, transform, pose);
}

// INLINED
static void SetRow(float* row, float x, float y, float z) {
  row[0] = x;
  row[1] = y;
  row[2] = z;
}

// OFFSET: 0x0075CB60
// FUNCTION: fn_08026
const void* C3dGrannyModelRes::GetMeshRenderData(
  GrannyModelInstance* model, int mesh, CTexture** texture, std::uint16_t** indices, int* triangleCount, matrix* transform,
  granny_world_pose* pose
) {
  const void* vertices = nullptr;
  if (pose == nullptr) {
    pose = model->worldPose;
  }

  const float* matrices = GrannyControlModelsNext(pose);
  GrannyMeshEntry* meshEntry = &model->meshes[mesh];
  const std::int32_t* boneIndices = GrannyGetMeshBindingToBoneIndices(meshEntry->binding);
  const std::int32_t vertexCount = GrannyGetMeshVertexCount(meshEntry->mesh);
  const granny_tri_material_group* groups = GrannyGetMeshTriangleGroups(meshEntry->mesh);
  GrannyTextureEntry* entry = meshEntry->textures[groups->materialIndex];
  if (entry != nullptr && meshEntry->materialCount > groups->materialIndex) {
    *texture = entry->texture;
  } else {
    *texture = nullptr;
  }

  if (GrannyMeshIsRigid(meshEntry->mesh)) {
    const float* composite = GrannyGetWorldPoseComposite4x4(model->worldPose, boneIndices[0]);
    SetRow(transform->values, composite[0], composite[1], composite[2]);
    SetRow(transform->values + 3, composite[4], composite[5], composite[6]);
    SetRow(transform->values + 6, composite[8], composite[9], composite[10]);
    SetRow(transform->values + 9, composite[12], composite[13], composite[14]);
    vertices = meshEntry->vertices;
    *indices = meshEntry->indices;
    *triangleCount = GrannyGetMeshIndexCount(meshEntry->mesh) / 3;
    if (std::strstr(meshEntry->mesh->name, "hair_pivot") != nullptr && this->hairPivot != nullptr) {
      this->hairPivot->transform = *transform;
    }
  } else if (meshEntry->deformer != nullptr) {
    GrannyDeformVertices(meshEntry->deformer, boneIndices, matrices, vertexCount, GrannyGetMeshVertices(meshEntry->mesh), this->deformBuffer);
    GrannyGetMeshBytesPerIndex(meshEntry->mesh);
    GrannyGetMeshIndices(meshEntry->mesh);
    vertices = this->deformBuffer;
    *indices = meshEntry->indices;
    *triangleCount = GrannyGetMeshIndexCount(meshEntry->mesh) / 3;
    transform->Identity();
  }

  return vertices;
}

// OFFSET: 0x0075CD90
// FUNCTION: fn_08027
bool C3dGrannyModelRes::FindHairPivot() {
  if (this->hairPivot == nullptr) {
    return false;
  }

  for (int mesh = 0; mesh < this->instance->meshCount; ++mesh) {
    if (std::strstr(this->instance->meshes[mesh].mesh->name, "hair_pivot") != nullptr) {
      this->hairPivot->mesh = mesh;
      return true;
    }
  }

  return false;
}

// OFFSET: 0x0075CF70
// FUNCTION: fn_45904
void GrannyAnimationLibrary::SetAnimationDuration(float duration) {
  this->animationDuration = duration / 5.0f + duration;
}

// OFFSET: 0x0075CF90
// FUNCTION: fn_45905
void C3dGrannyModelRes::SetAnimationDuration(float duration) {
  this->animationDuration = duration / 5.0f + duration;
}

// OFFSET: 0x0075CFC0
// FUNCTION: fn_08029
granny_world_pose* C3dGrannyModelRes::Animate(float seconds, granny_model_instance* instance) {
  GrannyModelInstance* model = this->instance;
  if (model == nullptr) {
    return nullptr;
  }

  granny_skeleton* skeleton = GrannyGetSourceSkeleton(instance);
  const std::int32_t boneCount = skeleton->boneCount;
  GrannySetModelClock(instance, seconds);
  GrannySampleModelAnimations(instance, 0, boneCount, this->localPose);
  GrannyBuildWorldPose(skeleton, 0, boneCount, this->localPose, nullptr, model->worldPose);
  GrannyFreeCompletedModelControls(instance);
  return model->worldPose;
}

// OFFSET: 0x0075CA20
// FUNCTION: fn_08024
void C3dGrannyModelRes::Release() {
  if (GrannyModelInstance* instance = this->instance) {
    for (int index = 0; index < instance->meshCount; ++index) {
      GrannyMeshEntry& entry = instance->meshes[index];
      GrannyFreeMeshBinding(entry.binding);
      GrannyFreeMeshDeformer(entry.deformer);
      delete[] entry.textures;
      delete entry.indices;
      if (entry.vertices != nullptr) {
        delete entry.vertices;
      }
    }

    GrannyFreeModelInstance(instance->instance);
    GrannyFreeWorldPose(instance->worldPose);
    delete[] instance->meshes;
  }

  for (int index = 0; index < this->textureCount; ++index) {
    if (this->textures[index].texture != nullptr) {
      delete this->textures[index].texture;
    }
  }

  delete[] this->textures;
  GrannyFreeLocalPose(this->localPose);
  GrannyFreeFile(this->file);
  delete this->instance;
  this->instance = nullptr;
}

// INLINED
C3dModelResV1::C3dModelResV1(const char* extension, const char* prefix) {
  ResourceMgr::Instance().Register(extension, prefix, this);
}

// GLOBAL: gl_25560
C3dModelResV1 g_rsmPrototype("rsm", "model\\");
struct ModelFaceHeader {
  /* 0000 */ std::uint16_t vertices[3];
  /* 0006 */ std::uint16_t textureVertices[3];
  /* 000C */ std::uint16_t texture;
  /* 000E */ std::uint16_t padding_000E;
  /* 0010 */ std::uint32_t twoSided;
};

// OFFSET: 0x007555C0
// FUNCTION: fn_07984
C3dModelResV2::C3dModelResV2() : framesPerSecond(0.0f), animationLength(0) {
}

// INLINED
C3dModelResV2::~C3dModelResV2() = default;
// OFFSET: 0x00751ED0
// FUNCTION: fn_07953
C3dModelResV2* C3dModelResV2::Create() {
  return new C3dModelResV2;
}

// INLINED
inline void C3dModelResV2::ReadVersion(CFile& input, unsigned minor) {
  switch (minor) {
  case 1:
    this->ReadVersion1(input);
    break;
  case 2:
    this->ReadVersion2(input);
    break;
  case 3:
    this->ReadVersion3(input);
    break;
  }
}

// OFFSET: 0x00751F70
// FUNCTION: fn_07954
bool C3dModelResV2::Load(const char* name) {
  CFile file;

  if (!file.Open(name, 0, true, false)) {
    return false;
  }

  char magic[5]{};
  file.Read(magic, 4);
  if (std::strcmp(magic, "GRSM") != 0) {
    ShowErrorDialog("모델파일이 아닙니다. 형식을 다시한번 확인해주세요.", 0);
    return false;
  }

  unsigned char major = 0;
  file.Read(&major, 1);
  this->major = major;
  unsigned char minor = 0;
  file.Read(&minor, 1);
  this->ReadVersion(file, minor);
  file.Close();
  this->sourceName = name;

  return true;
}

// OFFSET: 0x00759ED0
// FUNCTION: fn_08020
void C3dModelResV2::ReadVersion1(CFile& input) {
  input.Read(&this->animationLength, 4);
  input.Read(&this->shade, 4);
  input.Read(&this->alpha, 1);
  input.Read(&this->framesPerSecond, 4);
  int textureCount = 0;
  input.Read(&textureCount, 4);
  std::vector<std::string> textureNames;

  for (int index = 0; index < textureCount; ++index) {
    unsigned bytes = 0;
    input.Read(&bytes, 4);
    char name[40]{};
    input.Read(name, bytes);
    textureNames.push_back(name);
  }

  int rootCount = 0;
  input.Read(&rootCount, 4);
  for (int index = 0; index < rootCount; ++index) {
    unsigned bytes = 0;
    input.Read(&bytes, 4);
    char name[40]{};
    input.Read(name, bytes);
    this->rootNames.push_back(name);
  }

  int nodeCount = 0;
  input.Read(&nodeCount, 4);
  for (int index = 0; index < nodeCount; ++index) {
    auto* node = new ModelNodeV2;
    node->model = this;
    node->mesh = new ModelMesh;
    {
      unsigned bytes = 0;
      input.Read(&bytes, 4);
      char name[40]{};
      input.Read(name, bytes);
      node->name = name;
    }
    {
      unsigned bytes = 0;
    input.Read(&bytes, 4);
      if (static_cast<int>(bytes) > 0) {
        char parentName[40]{};
        input.Read(parentName, bytes);
        node->parentName = parentName;
      }
    }

    {
      int nodeTextureCount = 0;
      input.Read(&nodeTextureCount, 4);
      for (int texture = 0; texture < nodeTextureCount; ++texture) {
        int textureIndex = 0;
        input.Read(&textureIndex, 4);
        CTexture* loaded = g_texMgr.Load(textureNames[textureIndex].c_str(), 0, false, true, false);
        node->textures.push_back(loaded);
        if (loaded) {
          loaded->Retain();
        }
      }
    }

    input.Read(node->transform, sizeof(node->transform));
    int vertexCount = 0;
    input.Read(&vertexCount, 4);
    node->mesh->vertexCount = vertexCount;
    ShadeVector* vertices = new ShadeVector[vertexCount];
    input.Read(vertices, static_cast<unsigned>(vertexCount) * 12u);
    node->mesh->vertices = reinterpret_cast<std::array<float, 3>*>(vertices);
    int textureVertexCount = 0;
    input.Read(&textureVertexCount, 4);
    node->mesh->textureVertexCount = textureVertexCount;
    ModelTextureVertex* textureVertices = new ModelTextureVertex[textureVertexCount];
    input.Read(textureVertices, static_cast<unsigned>(textureVertexCount) * 12u);
    node->mesh->textureVertices = textureVertices;
    int faceCount = 0;
    input.Read(&faceCount, 4);
    node->mesh->faceCount = faceCount;
    ModelFace* faces = new ModelFace[faceCount];

    for (int face = 0; face < faceCount; ++face) {
      ModelFace& target = faces[face];
      ModelFaceRecord record;
      input.Read(&record, sizeof(record));
      record.CopyTo(target);
      if (target.smoothing.empty()) {
        target.smoothing.push_back(record.smoothGroup);
      }
    }

    node->mesh->faces = faces;
    SortModelFaces(*node->mesh);
    node->mesh->CalculateNormals();
    node->scaleKeys.Read(input);
    node->rotationKeys.Read(input);
    node->positionKeys.Read(input);
    this->nodes.push_back(node);
    this->meshes[node->name] = node->mesh;
  }

  for (auto it = this->nodes.begin(); it != this->nodes.end(); ++it) {
    ModelNode* node = *it;
    if (!node->parentName.empty()) {
      ModelNode* parent = this->FindNode(node->parentName.c_str());
      if (parent) {
        node->parent = parent;
        parent->children.push_back(*it);
      }
    }
  }

  {
    int volumeCount = 0;
    input.Read(&volumeCount, 4);
    for (int index = 0; index < volumeCount; ++index) {
      auto* volume = new ModelVolume;
      input.Read(volume, sizeof(ModelVolume));
      this->volumes.push_back(volume);
    }
  }
}

// OFFSET: 0x0075AB20
// FUNCTION: fn_08021
void C3dModelResV2::ReadVersion2(CFile& input) {
  input.Read(&this->animationLength, 4);
  input.Read(&this->shade, 4);
  input.Read(&this->alpha, 1);
  input.Read(&this->framesPerSecond, 4);
  int textureCount = 0;
  input.Read(&textureCount, 4);
  std::vector<std::string> textureNames;

  for (int index = 0; index < textureCount; ++index) {
    unsigned bytes = 0;
    input.Read(&bytes, 4);
    char name[40]{};
    input.Read(name, bytes);
    textureNames.push_back(name);
  }

  int rootCount = 0;
  input.Read(&rootCount, 4);
  for (int index = 0; index < rootCount; ++index) {
    unsigned bytes = 0;
    input.Read(&bytes, 4);
    char name[40]{};
    input.Read(name, bytes);
    this->rootNames.push_back(name);
  }

  int nodeCount = 0;
  input.Read(&nodeCount, 4);
  for (int index = 0; index < nodeCount; ++index) {
    auto* node = new ModelNodeV2;
    node->model = this;
    node->mesh = new ModelMesh;
    {
      unsigned bytes = 0;
      input.Read(&bytes, 4);
      char name[40]{};
      input.Read(name, bytes);
      node->name = name;
    }
    {
      unsigned bytes = 0;
    input.Read(&bytes, 4);
      if (static_cast<int>(bytes) > 0) {
        char parentName[40]{};
        input.Read(parentName, bytes);
        node->parentName = parentName;
      }
    }

    {
      int nodeTextureCount = 0;
      input.Read(&nodeTextureCount, 4);
      for (int texture = 0; texture < nodeTextureCount; ++texture) {
        int textureIndex = 0;
        input.Read(&textureIndex, 4);
        CTexture* loaded = g_texMgr.Load(textureNames[textureIndex].c_str(), 0, false, true, false);
        node->textures.push_back(loaded);
        if (loaded) {
          loaded->Retain();
        }
      }
    }

    input.Read(node->transform, sizeof(node->transform));
    int vertexCount = 0;
    input.Read(&vertexCount, 4);
    node->mesh->vertexCount = vertexCount;
    ShadeVector* vertices = new ShadeVector[vertexCount];
    input.Read(vertices, static_cast<unsigned>(vertexCount) * 12u);
    node->mesh->vertices = reinterpret_cast<std::array<float, 3>*>(vertices);
    int textureVertexCount = 0;
    input.Read(&textureVertexCount, 4);
    node->mesh->textureVertexCount = textureVertexCount;
    ModelTextureVertex* textureVertices = new ModelTextureVertex[textureVertexCount];
    input.Read(textureVertices, static_cast<unsigned>(textureVertexCount) * 12u);
    node->mesh->textureVertices = textureVertices;
    int faceCount = 0;
    input.Read(&faceCount, 4);
    node->mesh->faceCount = faceCount;
    ModelFace* faces = new ModelFace[faceCount];

    for (int face = 0; face < faceCount; ++face) {
      ModelFace& target = faces[face];
      unsigned bytes = 0;
      input.Read(&bytes, 4);
      std::vector<unsigned char> buffer;
      buffer.resize(bytes);
      input.Read(&buffer[0], bytes);
      ModelFaceHeader record;
      std::memcpy(&record, &buffer[0], sizeof(record));
      std::memcpy(target.vertices, record.vertices, sizeof(target.vertices));
      std::memcpy(target.textureVertices, record.textureVertices, sizeof(target.textureVertices));
      target.texture = record.texture;
      target.twoSided = record.twoSided;
      const unsigned groups = (buffer.size() - sizeof(record)) / sizeof(std::uint32_t);
      target.smoothing.resize(groups);
      std::memcpy(target.smoothing.data(), &buffer[0] + sizeof(record), groups * sizeof(std::uint32_t));
    }

    node->mesh->faces = faces;
    std::sort(node->mesh->faces, node->mesh->faces + node->mesh->faceCount);
    node->mesh->CalculateNormals();
    node->scaleKeys.Read(input);
    node->rotationKeys.Read(input);
    node->positionKeys.Read(input);
    this->nodes.push_back(node);
    this->meshes[node->name] = node->mesh;
  }

  for (auto it = this->nodes.begin(); it != this->nodes.end(); ++it) {
    ModelNode* const& node = *it;

    if (!node->parentName.empty()) {
      ModelNode* parent = this->FindNode(node->parentName.c_str());
      if (parent) {
        node->parent = parent;
        parent->children.push_back(node);
      }
    }
  }

  {
    int volumeCount = 0;
    input.Read(&volumeCount, 4);
    for (int index = 0; index < volumeCount; ++index) {
      auto* volume = new ModelVolume;
      input.Read(volume, sizeof(ModelVolume));
      this->volumes.push_back(volume);
    }
  }
}

// OFFSET: 0x0075B8E0
// FUNCTION: fn_08022
void C3dModelResV2::ReadVersion3(CFile& input) {
  input.Read(&this->animationLength, 4);
  input.Read(&this->shade, 4);
  input.Read(&this->alpha, 1);
  input.Read(&this->framesPerSecond, 4);
  int rootCount = 0;
  input.Read(&rootCount, 4);
  for (int index = 0; index < rootCount; ++index) {
    unsigned bytes = 0;
    input.Read(&bytes, 4);
    char name[40]{};
    input.Read(name, bytes);
    this->rootNames.push_back(name);
  }

  int nodeCount = 0;
  input.Read(&nodeCount, 4);
  for (int index = 0; index < nodeCount; ++index) {
    auto* node = new ModelNodeV2;
    node->model = this;
    node->mesh = new ModelMesh;
    {
      unsigned bytes = 0;
      input.Read(&bytes, 4);
      char name[40]{};
      input.Read(name, bytes);
      node->name = name;
    }
    {
      unsigned bytes = 0;
      input.Read(&bytes, 4);
      if (static_cast<int>(bytes) > 0) {
        char parentName[40]{};
        input.Read(parentName, bytes);
        node->parentName = parentName;
      }
    }

    {
      int nodeTextureCount = 0;
      input.Read(&nodeTextureCount, 4);
      for (int texture = 0; texture < nodeTextureCount; ++texture) {
        unsigned textureBytes = 0;
        input.Read(&textureBytes, 4);
        char textureName[40]{};
        input.Read(textureName, textureBytes);
        CTexture* loaded = g_texMgr.Load(textureName, 0, false, true, false);
        node->textures.push_back(loaded);
        if (loaded) {
          loaded->Retain();
        }
      }
    }

    input.Read(node->transform, sizeof(node->transform));
    int vertexCount = 0;
    input.Read(&vertexCount, 4);
    node->mesh->vertexCount = vertexCount;
    ShadeVector* vertices = new ShadeVector[vertexCount];
    input.Read(vertices, static_cast<unsigned>(vertexCount) * 12u);
    node->mesh->vertices = reinterpret_cast<std::array<float, 3>*>(vertices);
    int textureVertexCount = 0;
    input.Read(&textureVertexCount, 4);
    node->mesh->textureVertexCount = textureVertexCount;
    ModelTextureVertex* textureVertices = new ModelTextureVertex[textureVertexCount];
    input.Read(textureVertices, static_cast<unsigned>(textureVertexCount) * 12u);
    node->mesh->textureVertices = textureVertices;
    int faceCount = 0;
    input.Read(&faceCount, 4);
    node->mesh->faceCount = faceCount;
    ModelFace* faces = new ModelFace[faceCount];

    for (int face = 0; face < faceCount; ++face) {
      ModelFace& target = faces[face];
      unsigned size = 0;
      input.Read(&size, 4);
      std::vector<unsigned char> buffer;
      buffer.resize(size);
      input.Read(buffer.data(), size);
      ModelFaceHeader record;
      std::memcpy(&record, buffer.data(), sizeof(record));
      std::memcpy(target.vertices, record.vertices, sizeof(target.vertices));
      std::memcpy(target.textureVertices, record.textureVertices, sizeof(target.textureVertices));
      target.texture = record.texture;
      target.twoSided = record.twoSided;
      const unsigned groups = (buffer.size() - sizeof(record)) / sizeof(std::uint32_t);
      target.smoothing.resize(groups);
      std::memcpy(target.smoothing.data(), buffer.data() + sizeof(record), groups * sizeof(std::uint32_t));
    }

    node->mesh->faces = faces;
    std::sort(node->mesh->faces, node->mesh->faces + node->mesh->faceCount);
    node->mesh->CalculateNormals();
    node->scaleKeys.Read(input);
    node->rotationKeys.Read(input);
    node->positionKeys.Read(input);
    int textureAnimations = 0;
    input.Read(&textureAnimations, 4);
    for (int animation = 0; animation < textureAnimations; ++animation) {
      int texture = 0;
      input.Read(&texture, 4);
      ModelTextureChannels channels;
      channels.Read(input);
      node->textureKeys[texture] = channels;
    }

    this->nodes.push_back(node);
    this->meshes[node->name] = node->mesh;
  }

  for (auto it = this->nodes.begin(); it != this->nodes.end(); ++it) {
    ModelNode* const& node = *it;

    if (!node->parentName.empty()) {
      ModelNode* parent = this->FindNode(node->parentName.c_str());
      if (parent) {
        node->parent = parent;
        parent->children.push_back(node);
      }
    }
  }

  {
    int volumeCount = 0;
    input.Read(&volumeCount, 4);
    for (int index = 0; index < volumeCount; ++index) {
      auto* volume = new ModelVolume;
      input.Read(volume, sizeof(ModelVolume));
      this->volumes.push_back(volume);
    }
  }
  { std::string unused; }
  { std::string unused; }
  { std::string unused; }

}

// INLINED
C3dModelResV2::C3dModelResV2(const char* extension, const char* prefix) {
  ResourceMgr::Instance().Register(extension, prefix, this);
}

// GLOBAL: gl_25561
C3dModelResV2 g_rsm2Prototype("rsm2", "model\\");