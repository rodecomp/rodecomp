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

// OFFSET: 0x00755310
// FUNCTION: fn_07980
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
  this->vertices = new vector3d[count];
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
  this->origin.Set(0.0f, 0.0f, 0.0f);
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
    file.Read(&this->origin, sizeof(this->origin));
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
      file.Read(node->frames[frameIndex].vertices, node->vertexCount * sizeof(vector3d));
    }

    file.Read(&node->textureVertexCount, 4);
    file.Read(&node->sharedTextureVertices, 4);

    if (node->sharedTextureVertices) {
      AnimatedModelFrame& frame = node->frames[0];
      frame.AllocateTextureVertices(node->textureVertexCount);
      file.Read(node->frames[0].textureVertices, node->textureVertexCount * sizeof(ModelTextureVertex));
    } else {
      for (int frameIndex = 0; frameIndex < this->frameCount; ++frameIndex) {
        AnimatedModelFrame& frame = node->frames[frameIndex];
        frame.AllocateTextureVertices(node->textureVertexCount);
        file.Read(node->frames[frameIndex].textureVertices, node->textureVertexCount * sizeof(ModelTextureVertex));
      }
    }

    file.Read(&node->faceCount, 4);
    node->faceColors = new AnimatedModelFaceLight[node->faceCount];
    node->faces = new AnimatedModelFace[node->faceCount];
    file.Read(node->faces, node->faceCount * sizeof(AnimatedModelFace));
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

  this->position.Set(0.0f, 0.0f, 0.0f);
  this->baseHeight = 10.0f;
  this->topHeight = 10.0f;
  return result;
}

// INLINED
C3dAnimModelRes::C3dAnimModelRes(const char* extension, const char* prefix) {
  ResourceMgr::Instance().Register(extension, prefix, this);
}

// OFFSET: 0x0044CEC0
// FUNCTION: fn_49183
// GLOBAL: gl_25558
C3dAnimModelRes g_rsxPrototype("rsx", "model\\");

// INLINED
C3dGrannyModelRes::C3dGrannyModelRes(const char* extension, const char* prefix) {
  ResourceMgr::Instance().Register(extension, prefix, this);
}

// OFFSET: 0x0044CFF0
// FUNCTION: fn_49142
// GLOBAL: gl_25559
C3dGrannyModelRes g_gr2Prototype("gr2", "model\\3dmob\\");

#include "Client/Replay/Replay.h"
#include "UI/Window/UIEnums.h"
#include "Contents/Items/ItemInfo.h"
#include "Client/Mode/ModeDragState.h"
#include "Contents/Items/ItemId.h"
#include "Client/Session/Session.h"
#include "Client/Input/InputCharset.h"
#include "File/File.h"
#include "Contents/Items/ItemDescription.h"
#include "Contents/Items/ItemNaming.h"
#include "UI/Window/UIWindow.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Shop/UIMerchantMirrorItemWnd.h"
#include "Contents/Items/ItemType.h"
#include "Contents/CombatTypes.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "Utility/Text/FormatString.h"
#include "Contents/Tables/MessageTable.h"
#include "Contents/Actors/PlayerNameDictionary.h"
#include "UI/Text/UITextViewer.h"
#include "Resource/MSGSTRINGID.h"
#include "Client/Application/ErrorDialog.h"
#include "File/CommonObject.h"
#include "File/ResourcePath.h"
#include "Resource/Bitmap/BitmapResource.h"
#include "Contents/Items/ItemInfoMgr.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <list>
#include <vector>

static_assert(sizeof(ReplayTaggedRecordHeader) == 6);

template <>
// OFFSET: 0x006D4B60
// FUNCTION: fn_49399
inline std::map<int, std::vector<const char*>>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

template <>
// OFFSET: 0x006D4BC0
// FUNCTION: fn_49406
inline std::map<int, ITEM_DESC>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

// OFFSET: 0x0042BAA0
// FUNCTION: fn_49039
// GLOBAL: gl_24727
std::map<int, std::vector<const char*>> g_bookItemNames;

// OFFSET: 0x0042BB00
// FUNCTION: fn_49040
// GLOBAL: gl_24675
std::map<int, ItemCardName> g_itemCardNames;

// OFFSET: 0x0042BB60
// FUNCTION: fn_48382
// GLOBAL: gl_24500
std::map<int, ITEM_DESC> g_itemDescriptions;

// OFFSET: 0x0042BBC0
// FUNCTION: fn_49041
// GLOBAL: gl_24725
std::map<int, ItemMoveInfo> g_itemMoveInfo;

// OFFSET: 0x0042BC20
// FUNCTION: fn_49042
// GLOBAL: gl_24726
std::map<int, std::vector<const char*>> g_metalProcessItems;

// OFFSET: 0x0042BC80
// FUNCTION: fn_49043
// GLOBAL: gl_24730
CCommonObject g_tableStorage;

// GLOBAL: gl_24720
unsigned char g_digitCharacters[256] = {
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

// OFFSET: 0x006D47E0
// FUNCTION: fn_06562
ITEM_INFO::ITEM_INFO() {
  this->Reset();
}

// OFFSET: 0x006D4750
// FUNCTION: fn_06561
ITEM_INFO::ITEM_INFO(int) {
  this->Reset();
}

// OFFSET: 0x005D8F90
// FUNCTION: fn_03753
ITEM_INFO::ITEM_INFO(const ITEM_INFO& other) = default;

// OFFSET: 0x006D52B0
// FUNCTION: fn_06569
ITEM_INFO& ITEM_INFO::operator=(const ITEM_INFO& other) {
  this->itemType = other.itemType;
  this->itemIndex = other.itemIndex;
  this->location = other.location;
  this->wearLocation = other.wearLocation;
  this->quantity = other.quantity;
  this->price = other.price;
  this->realPrice = other.realPrice;
  memcpy_s(this->cards, sizeof(this->cards), other.cards, sizeof(other.cards));
  this->itemId = other.itemId;
  this->displayName = other.displayName;
  this->identified = other.identified;
  this->damaged = other.damaged;
  this->refiningLevel = other.refiningLevel;
  this->bindOnEquip = other.bindOnEquip;
  this->durationInHours = other.durationInHours;
  this->expireTime = other.expireTime;
  this->priceFactor = other.priceFactor;
  this->sprite = other.sprite;
  this->placeEtcTab = other.placeEtcTab;
  this->selected = other.selected;
  this->flagged = other.flagged;
  this->optionCount = other.optionCount;
  memcpy_s(this->options, sizeof(this->options), other.options, sizeof(other.options));
  this->uniqueItem = other.uniqueItem;
  this->costume = other.costume;
  this->purchaseCount = other.purchaseCount;
  this->startTime = other.startTime;
  this->endTime = other.endTime;
  this->grade = other.grade;
  this->productId = other.productId;
  return *this;
}

// OFFSET: 0x006D5550
// FUNCTION: fn_06573
std::uint32_t ITEM_INFO::Assign(const ModeDragState& item) {
  this->itemType = item.type;
  this->itemIndex = item.id;
  this->quantity = item.quantity;
  this->price = item.itemValue;
  this->realPrice = item.price;

  for (int index = 0; index < 4; ++index) {
    this->cards[index] = item.cards[index];
  }

  this->itemId = item.name;

  this->identified = item.identified;
  this->refiningLevel = item.refine;

  this->optionCount = item.optionCount > 5 ? 0 : item.optionCount;

  for (int index = 0; index < this->optionCount; ++index) {
    this->options[index] = item.options[index];
  }

  this->grade = item.grade;
  this->uniqueItem = item.uniqueItem;
  this->location = item.equipmentLocation;
  this->sprite = static_cast<std::uint32_t>(item.viewId);

  return this->sprite;
}

// OFFSET: 0x006D8A90
// FUNCTION: fn_06606
void ITEM_INFO::Reset() {
  this->itemType = 0;
  this->itemIndex = 0;
  this->location = 0;
  this->wearLocation = 0;
  this->quantity = 0;
  this->price = 0;
  this->realPrice = 0;
  std::memset(this->cards, 0, sizeof(this->cards));
  this->itemId = "";
  this->displayName = "";
  this->identified = this->damaged = 0;
  this->refiningLevel = 0;
  this->bindOnEquip = 0;
  this->durationInHours = 0;
  this->expireTime = 0;
  this->priceFactor = 0;
  this->sprite = 0;
  this->placeEtcTab = 0;
  this->selected = 0;
  this->flagged = 0;
  this->optionCount = 0;
  SecureZeroMemory(this->options, sizeof(this->options));
  this->uniqueItem = 0;
  this->costume = 0;
  this->startTime = 0;
  this->endTime = 0;
  this->purchaseCount = 0;
  this->grade = 0;
  this->productId = 0;
}

// OFFSET: 0x006D5450
// FUNCTION: fn_06570
ITEM_INFO& ITEM_INFO::AssignBasic(const RawItemBasic& item) {
  this->itemIndex = item.id;
  this->price = item.price;
  this->realPrice = item.realPrice;
  this->itemType = item.type;
  this->identified = item.identified;
  this->itemId = item.itemId;
  this->sprite = item.sprite;
  this->location = item.location;
  this->uniqueItem = item.id != -1;
  return *this;
}

// INLINED
static bool HasItemCardName(int id) {
  return g_itemCardNames.find(id) != g_itemCardNames.end();
}

// OFFSET: 0x006D8B60
// FUNCTION: fn_06607
std::list<int> SearchItemIds(std::string query, unsigned char cardsOnly, unsigned char partial) {
  std::list<int> result;
  for (auto entryIt = g_itemDescriptions.begin(); entryIt != g_itemDescriptions.end(); ++entryIt) {
    const auto& entry = *entryIt;
    if (cardsOnly == 1 && !HasItemCardName(entry.first)) {
      continue;
    }

    if (entry.second.identifiedName == nullptr || *entry.second.identifiedName == '\0') {
      continue;
    }

    if (MatchItemName(entry.second.identifiedName, query, partial, &result, entry.first)) {
      continue;
    }

    if (!HasItemCardName(entry.first)) {
      continue;
    }

    if (FindItemCardName(entry.first, g_itemCardNames).prefix != nullptr &&
        MatchItemName(FindItemCardName(entry.first, g_itemCardNames).prefix, query, partial, &result, entry.first)) {
      continue;
    }

    if (FindItemCardName(entry.first, g_itemCardNames).suffix != nullptr) {
      MatchItemName(FindItemCardName(entry.first, g_itemCardNames).suffix, query, partial, &result, entry.first);
    }
  }

  return result;
}

// OFFSET: 0x006D8E60
// FUNCTION: fn_06608
bool MatchItemName(std::string name, std::string query, unsigned char partial, std::list<int>* result, int id) {
  if ((partial == 1 && name.find(query) != std::string::npos) || name == query) {
    result->push_back(id);
    return true;
  }

  return false;
}

// OFFSET: 0x006D8FE0
// FUNCTION: fn_06609
bool ITEM_INFO::SetName(const char* name) {
  this->displayName = name;
  return this->displayName.empty();
}

// OFFSET: 0x006D9010
// FUNCTION: fn_06610
void ITEM_INFO::SetItemId(int value) {
  char buffer[16] = {};
  this->itemId = _itoa(value, buffer, 10);
}

// OFFSET: 0x006D90C0
// FUNCTION: fn_06612
std::uint32_t ITEM_INFO::Deserialize(const std::vector<unsigned char>& data) {
  if (data.begin() == data.end()) {
    return 0xFFFFFFFF;
  }

  ReplayTaggedRecordHeader header;
  header.Read(data.data());
  std::uint32_t offset = sizeof(ReplayTaggedRecordHeader);
  if (ITEM_INFO_TAG_BEGIN != header.id) {
    return 0xFFFFFFFF;
  }

  while (data.size() > offset) {
    header.Read(data.data() + offset);
    offset += sizeof(ReplayTaggedRecordHeader);
    switch (header.id) {
    case ITEM_INFO_TAG_END:
      return offset;
    case ITEM_INFO_TAG_ITEM_TYPE:
      std::memcpy(&this->itemType, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case ITEM_INFO_TAG_ITEM_INDEX:
      std::memcpy(&this->itemIndex, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case ITEM_INFO_TAG_LOCATION:
      std::memcpy(&this->location, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case ITEM_INFO_TAG_WEAR_LOCATION:
      std::memcpy(&this->wearLocation, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case ITEM_INFO_TAG_QUANTITY:
      std::memcpy(&this->quantity, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case ITEM_INFO_TAG_PRICE:
      std::memcpy(&this->price, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case ITEM_INFO_TAG_REAL_PRICE:
      std::memcpy(&this->realPrice, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case ITEM_INFO_TAG_CARDS:
      std::memcpy(this->cards, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case ITEM_INFO_TAG_ITEM_ID: {
      int id = 0;
      std::memcpy(&id, data.data() + offset, header.bytes);
      offset += header.bytes;
      char buffer[16] = {};
      this->itemId = _itoa(id, buffer, 10);
      break;
    }
    case ITEM_INFO_TAG_DISPLAY_NAME: {
      char buffer[260];
      std::memset(buffer, 0, sizeof(buffer));
      std::memcpy(buffer, data.data() + offset, header.bytes);
      offset += header.bytes;
      this->displayName = buffer;
      break;
    }
    case ITEM_INFO_TAG_IDENTIFIED:
      std::memcpy(&this->identified, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case ITEM_INFO_TAG_DAMAGED:
      std::memcpy(&this->damaged, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case ITEM_INFO_TAG_REFINING_LEVEL:
      std::memcpy(&this->refiningLevel, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case ITEM_INFO_TAG_BIND_ON_EQUIP:
      std::memcpy(&this->bindOnEquip, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case ITEM_INFO_TAG_EXPIRE_TIME:
      std::memcpy(&this->expireTime, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case ITEM_INFO_TAG_SPRITE:
      std::memcpy(&this->sprite, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case ITEM_INFO_TAG_GRADE:
      std::memcpy(&this->grade, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case ITEM_INFO_TAG_OPTION_COUNT:
      std::memcpy(&this->optionCount, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    case ITEM_INFO_TAG_OPTIONS:
      std::memcpy(this->options, data.data() + offset, header.bytes);
      offset += header.bytes;
      break;
    default:
      offset += header.bytes;
      break;
    }
  }

  return offset;
}

// OFFSET: 0x006D88D0
// FUNCTION: fn_06600
bool ITEM_INFO::HasSpecialCard() const {
  const std::uint32_t card = this->cards[0];
  return card == 254 || card == 255;
}

// OFFSET: 0x006D88F0
// FUNCTION: fn_52147
bool ITEM_INFO::IsWeddingRing() const {
  const int id = std::atoi(this->itemId.c_str());
  return id == ITEMID_BRIDEGROOM_RING || id == ITEMID_BRIDE_RING;
}

// OFFSET: 0x006D8920
// FUNCTION: fn_06601
bool ITEM_INFO::IsForgeMaterial() const {
  return std::atoi(this->itemId.c_str()) == ITEMID_STAR_CRUMB || this->IsElementalStone();
}


// OFFSET: 0x006D8A10
// FUNCTION: fn_06604
bool ITEM_INFO::IsElementalStone() const {
  switch (std::atoi(this->itemId.c_str())) {
  case ITEMID_FLAME_HEART:
  case ITEMID_MISTIC_FROZEN:
  case ITEMID_ROUGH_WIND:
  case ITEMID_GREAT_NATURE:
    return true;
  default:
    return false;
  }
}

// OFFSET: 0x006D8A50
// FUNCTION: fn_06605
bool ITEM_INFO::IsAboveItemId600() const {
  return std::atoi(this->itemId.c_str()) > 500 && std::atoi(this->itemId.c_str()) > 600;
}

// OFFSET: 0x006D9070
// FUNCTION: fn_06611
void ITEM_INFO::SetOption(ItemOptionRecord option, const int& index) {
  if (index < 5) {
    this->options[index].id = option.id;
    this->options[index].parameter = option.parameter;
    this->options[index].value = option.value;
  }
}

// OFFSET: 0x006D9590
// FUNCTION: fn_06613
void ITEM_INFO::SetCard(const int& card, const int& index) {
  if (index < 4) {
    this->cards[index] = card;
  }
}

// OFFSET: 0x006D95B0
// FUNCTION: fn_52148
void ITEM_INFO::AddWritten(int written, int& total, int& capacity, unsigned char consume) const {
  if (written <= 0) {
    return;
  }

  total += written;
  if (consume) {
    capacity -= written;
  }
}

// OFFSET: 0x006D9620
// FUNCTION: fn_06614
bool LoadItemIntegerTable(std::vector<int>& values, const char* name) {
  values.clear();
  CFile file;
  if (g_serverLanguage != nullptr) {
    name = g_serverLanguage->ServiceName(name);
  }
  if (!file.Open(name, 0, true, false)) {
    MessageBoxA(nullptr, "Can't open file", "ErrorMessage", 0);
    return false;
  }

  const unsigned int size = file.GetSize();
  char* buffer = new char[size + 1];
  values.reserve(size);
  file.Read(buffer, size);
  buffer[size] = '\0';
  file.Close();

  char* token = buffer;
  for (int index = 0; index < static_cast<int>(size); ++index) {
    if (buffer[index] == '/' && buffer[index + 1] == '/') {
      do {
        if (buffer[index] == '\r' || index >= static_cast<int>(size)) {
          break;
        }
        ++index;
      } while (buffer[index] != '\n');
      token = buffer + index + 1;
    }
    switch (buffer[index]) {
    case '\t':
    case ' ':
      buffer[index] = '\0';
      values.push_back(std::atoi(token));
      token = buffer + index + 1;
      break;
    case '\n':
    case '\r':
      token = buffer + index + 1;
      break;
    }
  }
  if (buffer != nullptr) {
    delete[] buffer;
  }
  std::vector<int>(values).swap(values);
  return true;
}

// OFFSET: 0x00DDA740
// FUNCTION: fn_23342
bool CSession::RemoveMerchantMyShopItem(const ITEM_INFO& item, int type, unsigned char refresh) {
  for (auto it = this->m_merchantMyShopItems.begin(); it != this->m_merchantMyShopItems.end(); ++it) {
    if (it->itemIndex == item.itemIndex) {
      if (type != MERCHANT_MIRROR_VENDING) {
        this->m_merchantMyShopItems.erase(it);
      } else {
        it->quantity -= item.quantity;
        if (it->quantity <= 0) {
          this->m_merchantMyShopItems.erase(it);
        }
      }

      if (refresh == 1) {
        UIWindow* window;
        if (type == MERCHANT_MIRROR_BUYING) {
          window = g_windowMgr.buyingShopMirrorItemWnd;
        } else {
          window = type == MERCHANT_MIRROR_PURCHASE ? g_windowMgr.purchaseMirrorItemWnd : g_windowMgr.merchantMirrorItemWnd;
        }

        if (window) {
          window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
        }
      }
      return true;
    }
  }

  if (refresh == 1) {
    UIWindow* window;
    if (type == MERCHANT_MIRROR_BUYING) {
      window = g_windowMgr.buyingShopMirrorItemWnd;
    } else {
      window = type == MERCHANT_MIRROR_PURCHASE ? g_windowMgr.purchaseMirrorItemWnd : g_windowMgr.merchantMirrorItemWnd;
    }

    if (window) {
      window->SendMsg(nullptr, UM_REFRESHITEM, 0, 0, 0, 0);
    }
  }
  return false;
}

// OFFSET: 0x006D3540
// FUNCTION: fn_06540
ITEM_DESC::ITEM_DESC()
    : identifiedName(nullptr), identifiedResource(nullptr), unidentifiedName(nullptr), unidentifiedResource(nullptr), descriptionFlags(0), slots(0),
      viewId(0) {
}

// OFFSET: 0x006D46A0
// FUNCTION: fn_06560
ITEM_DESC::ITEM_DESC(const ITEM_DESC&) = default;

// OFFSET: 0x006D5160
// FUNCTION: fn_06568
ITEM_DESC& ITEM_DESC::operator=(const ITEM_DESC& other) = default;

// OFFSET: 0x006D3A00
// FUNCTION: fn_06545
ITEM_DESC& FindItemDescription(int id, std::map<int, ITEM_DESC>& values) {
  // GLOBAL: gl_24674
  static ITEM_DESC missingDescription;
  const auto entry = values.find(id);
  return entry == values.end() ? missingDescription : entry->second;
}

// OFFSET: 0x006D3C10
// FUNCTION: fn_06547
std::vector<const char*>& EnsureItemDescriptionLines(int id, std::map<int, std::vector<const char*>>& values) {
  const auto entry = values.find(id);
  if (entry != values.end()) {
    return entry->second;
  }

  const auto inserted = values.insert(std::pair<int, std::vector<const char*>>(id, std::vector<const char*>()));
  return inserted.first->second;
}

// OFFSET: 0x006D5890
// FUNCTION: fn_06579
ITEM_DESC& FindItemDescription(int id) {
  return FindItemDescription(id, g_itemDescriptions);
}

// OFFSET: 0x006D3DC0
// FUNCTION: fn_06548
ITEM_DESC& EnsureItemDescription(int id, std::map<int, ITEM_DESC>& values) {
  const auto entry = values.find(id);
  if (entry != values.end()) {
    return entry->second;
  }

  const auto inserted = values.insert({id, ITEM_DESC()});
  return inserted.first->second;
}

// OFFSET: 0x006D5730
// FUNCTION: fn_06576
const std::vector<const char*>& ITEM_INFO::Description() const {
  if (this->identified == 1) {
    const int id = std::atoi(this->itemId.c_str());
    return FindItemDescription(id, g_itemDescriptions).identifiedDescription;
  }

  const int id = std::atoi(this->itemId.c_str());
  return FindItemDescription(id, g_itemDescriptions).unidentifiedDescription;
}

// OFFSET: 0x006D5810
// FUNCTION: fn_06578
int ITEM_INFO::GetIdDisplayName(char* output, int& capacity, unsigned char consume) const {
  const int id = std::atoi(this->itemId.c_str());
  const ITEM_DESC& desc = FindItemDescription(id, g_itemDescriptions);
  if (desc.identifiedName) {
    return this->WriteText(output, capacity, desc.identifiedName, consume);
  }
  return this->WriteText(output, capacity, " ", consume);
}


namespace {
  // GLOBAL: gl_25966
  const char* const s_unknownItemName = "Unknown Item";

  // INLINED
  int CardId(const ITEM_INFO& item, int index) {
    int id;
    std::memcpy(&id, &item.cards[index], sizeof(id));
    return id;
  }

  // INLINED
  ItemCardName MakeEmptyItemCardName() {
    return ItemCardName{nullptr, nullptr, nullptr};
  }

  // INLINED
  static bool IsDecimalText(const char* text) {
    for (unsigned index = 0; index < std::strlen(text); ++index) {
      if (!g_digitCharacters[static_cast<unsigned char>(text[index])]) {
        return false;
      }
    }

    return true;
  }
}

// OFFSET: 0x006D95D0
// FUNCTION: fn_52149
int ITEM_INFO::WriteText(char* output, int& capacity, const char* text, unsigned char consume) const {
  const int error = strncpy_s(output, capacity, text, _TRUNCATE);
  if (error != 0 && error != 80) {
    return 0;
  }

  const int written = !output ? 0 : static_cast<int>(strnlen(output, capacity));
  if (consume) {
    capacity -= written;
  }
  return written;
}

// OFFSET: 0x006D89D0
// FUNCTION: fn_06603
bool ITEM_INFO::IsApprenticeItem() const {
  const int id = std::atoi(this->itemId.c_str());
  if (id >= 9001 && id < 9500) {
    return true;
  }
  if (id >= 10000 && id < 11000) {
    return true;
  }
  return false;
}

// OFFSET: 0x006D77E0
// FUNCTION: fn_06595
bool ITEM_INFO::HasCards() const {
  const bool first = g_itemCardNames.find(CardId(*this, 0)) != g_itemCardNames.end();

  if (this->IsApprenticeItem() || CardId(*this, 0) == 254 || CardId(*this, 0) == 255 || this->IsEquipment() != true) {
    return first;
  }

  return first || IsItemCard(CardId(*this, 1)) || IsItemCard(CardId(*this, 2)) || IsItemCard(CardId(*this, 3));
}

// OFFSET: 0x006D5780
// FUNCTION: fn_06577
int ITEM_INFO::Grade(char* output, int& capacity, unsigned char consume) const {
  char grade[2] = {};
  if (1 == this->grade) {
    grade[0] = 'D';
  } else if (2 == this->grade) {
    grade[0] = 'C';
  } else if (3 == this->grade) {
    grade[0] = 'B';
  } else if (4 == this->grade) {
    grade[0] = 'A';
  }

  const int bytes = StringFormat(output, capacity, _TRUNCATE, "[%s] ", grade);
  if (bytes > 0) {
    if (consume) {
      capacity -= bytes;
    }
    return bytes;
  }

  return 0;
}

// OFFSET: 0x006D6C10
// FUNCTION: fn_06585
int ITEM_INFO::Creator(char* output, int& capacity, unsigned char consume) const {
  std::string name = LookupPlayerName(static_cast<unsigned>(CardId(*this, 2)) + (static_cast<unsigned>(CardId(*this, 3)) << 16));

  if (name.empty()) {
    name = LookupMessage(MSI_NAMELESS_USER);
  }

  return this->WriteText(output, capacity, name.c_str(), consume);
}

// OFFSET: 0x006D6F50
// FUNCTION: fn_06588
int ITEM_INFO::Prefixes(char* output, int& capacity, unsigned char consume) const {
  char* cursor = output;
  int ids[4] = {CardId(*this, 0), CardId(*this, 1), CardId(*this, 2), CardId(*this, 3)};
  int remaining = capacity;

  for (int index = 0; index < 4; ++index) {
    if (ids[index] <= 0) {
      continue;
    }

    const char* prefix = FindItemCardName(ids[index], g_itemCardNames).prefix;
    if (!prefix || !*prefix) {
      continue;
    }

    int count = 1;

    for (int next = index + 1; next < 4; ++next) {
      if (ids[next] == ids[index]) {
        ids[next] = 0;
        ++count;
      }
    }

    int bytes = 0;
    switch (count) {
    case 2:
      bytes = StringFormat(cursor, remaining, _TRUNCATE, "%s ", LookupMessage(MSI_DOUBLE));
      if (bytes > 0) {
        cursor += bytes;
        remaining -= bytes;
      }
      break;
    case 3:
      bytes = StringFormat(cursor, remaining, _TRUNCATE, "%s ", LookupMessage(MSI_TRIPLE));
      if (bytes > 0) {
        cursor += bytes;
        remaining -= bytes;
      }
      break;
    case 4:
      bytes = StringFormat(cursor, remaining, _TRUNCATE, "%s ", LookupMessage(MSI_QUADROPLE));
      if (bytes > 0) {
        cursor += bytes;
        remaining -= bytes;
      }
      break;
    }

    bytes = StringFormat(cursor, remaining, _TRUNCATE, "%s ", FindItemCardName(ids[index], g_itemCardNames).prefix);
    if (bytes > 0) {
      cursor += bytes;
      remaining -= bytes;
    }
  }

  const int bytes = static_cast<int>(cursor - output);
  if (consume) {
    capacity -= bytes;
  }

  return bytes;
}

// OFFSET: 0x006D6DB0
// FUNCTION: fn_06587
int ITEM_INFO::Suffixes(char* output, int& capacity, unsigned char consume) const {
  char* cursor = output;
  int ids[4] = {CardId(*this, 0), CardId(*this, 1), CardId(*this, 2), CardId(*this, 3)};
  int remaining = capacity;

  for (int index = 0; index < 4; ++index) {
    if (ids[index] <= 0) {
      continue;
    }

    const char* suffix = FindItemCardName(ids[index], g_itemCardNames).suffix;
    if (!suffix || !*suffix) {
      continue;
    }

    int count = 1;

    for (int next = index + 1; next < 4; ++next) {
      if (ids[next] == ids[index]) {
        ids[next] = 0;
        ++count;
      }
    }

    int bytes = StringFormat(cursor, remaining, _TRUNCATE, " %s", FindItemCardName(ids[index], g_itemCardNames).suffix);
    if (bytes > 0) {
      cursor += bytes;
      remaining -= bytes;
    }

    switch (count) {
    case 2:
      bytes = StringFormat(cursor, remaining, _TRUNCATE, " %s", LookupMessage(MSI_DOUBLE));
      if (bytes > 0) {
        cursor += bytes;
        remaining -= bytes;
      }
      break;
    case 3:
      bytes = StringFormat(cursor, remaining, _TRUNCATE, " %s", LookupMessage(MSI_TRIPLE));
      if (bytes > 0) {
        cursor += bytes;
        remaining -= bytes;
      }
      break;
    case 4:
      bytes = StringFormat(cursor, remaining, _TRUNCATE, " %s", LookupMessage(MSI_QUADROPLE));
      if (bytes > 0) {
        cursor += bytes;
        remaining -= bytes;
      }
      break;
    }
  }

  const int bytes = static_cast<int>(cursor - output);
  if (consume) {
    capacity -= bytes;
  }

  return bytes;
}

// OFFSET: 0x006D76E0
// FUNCTION: fn_06593
int ITEM_INFO::Slots(char* output, int& capacity, unsigned char consume) const {
  const int id = std::atoi(this->itemId.c_str());
  const int slots = FindItemDescription(id, g_itemDescriptions).slots;
  if (slots == 0) {
    return 0;
  }

  const int bytes = StringFormat(output, capacity, _TRUNCATE, " [%d]", slots);
  if (bytes > 0) {
    if (consume) {
      capacity -= bytes;
    }

    return bytes;
  }

  return 0;
}

// OFFSET: 0x006D59A0
// FUNCTION: fn_06581
std::string ITEM_INFO::DisplayName(unsigned char detailed) const {
  char text[128] = {};
  int capacity = 128;
  std::string result;
  result.reserve(150);

  if (this->identified == 1) {
    if (this->IsApprenticeItem() && CardId(*this, 3) == 1) {
      [&](const char* text) { result.append(text, std::strlen(text)); }(this->Apprentice(text, capacity, 0) <= 0 ? "" : text);
      [&](const char* text) { result.append(text, std::strlen(text)); }(this->GetIdDisplayName(text, capacity, 0) <= 0 ? "" : text);
    } else if (CardId(*this, 0) == 254 && CardId(*this, 1) == 0) {
      if (this->refiningLevel > 0) {
        [&](const char* text) { result.append(text, std::strlen(text)); }(this->Refine(text, capacity, 0) <= 0 ? "" : text);
      }

      if (0 < this->grade) {
        [&](const char* text) { result.append(text, std::strlen(text)); }(this->Grade(text, capacity, 0) > 0 ? text : "");
      }

      if (g_serviceType != ServiceBrazil && g_serviceType != ServiceRussia) {
        result += this->Creator(text, capacity, 0) > 0 ? text : "";
        result += this->Element(text, capacity, 0) <= 0 ? "" : text;
        result += this->GetIdDisplayName(text, capacity, 0) <= 0 ? "" : text;
      } else {
        [&](const char* text) { result.append(text, std::strlen(text)); }(this->GetIdDisplayName(text, capacity, 0) <= 0 ? "" : text);
        [&](const char* text) { result.append(text, std::strlen(text)); }(this->Element(text, capacity, 0) <= 0 ? "" : text);
        [&](const char* text) { result.append(text, std::strlen(text)); }(this->Creator(text, capacity, 0) > 0 ? text : "");
      }
    } else {
      bool equipment = true;
      switch (this->itemType) {
      case TYPE_ARMOR:
      case TYPE_WEAPON:
      case TYPE_BOW:
      case TYPE_BOTHHAND:
      case TYPE_ARMORTM:
      case TYPE_ARMORTB:
      case TYPE_ARMORMB:
      case TYPE_ARMORTMB:
      case TYPE_GUN:
      case TYPE_UNKNOWN_21:
        break;
      default:
        equipment = false;
        break;
      }
      if (!equipment && detailed == 0) {
        [&](const char* text) { result.append(text, std::strlen(text)); }(this->GetIdDisplayName(text, capacity, 0) <= 0 ? "" : text);
      } else {
        if (this->refiningLevel > 0) {
          [&](const char* text) { result.append(text, std::strlen(text)); }(this->Refine(text, capacity, 0) <= 0 ? "" : text);
        }

        if (0 < this->grade) {
          [&](const char* text) { result.append(text, std::strlen(text)); }(this->Grade(text, capacity, 0) > 0 ? text : "");
        }

        if (this->HasCards() == true) {
          [&](const char* text) { result.append(text, std::strlen(text)); }(this->Prefixes(text, capacity, 0) > 0 ? text : "");
          [&](const char* text) { result.append(text, std::strlen(text)); }(this->GetIdDisplayName(text, capacity, 0) <= 0 ? "" : text);
          [&](const char* text) { result.append(text, std::strlen(text)); }(this->Suffixes(text, capacity, 0) > 0 ? text : "");
          [&](const char* text) { result.append(text, std::strlen(text)); }(this->Slots(text, capacity, 0) <= 0 ? "" : text);
        } else if (CardId(*this, 0) != 254 && CardId(*this, 0) != 255) {
          [&](const char* text) { result.append(text, std::strlen(text)); }(this->GetIdDisplayName(text, capacity, 0) <= 0 ? "" : text);
          [&](const char* text) { result.append(text, std::strlen(text)); }(this->Slots(text, capacity, 0) > 0 ? text : "");
        } else {
          if (g_serviceType == ServiceBrazil) {
            result += this->GetIdDisplayName(text, capacity, 0) <= 0 ? "" : text;
            result += this->Element(text, capacity, 0) <= 0 ? "" : text;
            result += this->Star(text, capacity, 0) <= 0 ? "" : text;
            result += this->Creator(text, capacity, 0) > 0 ? text : "";
            goto finished;
          }
          if (g_serviceType == ServiceRussia) {
            result += this->Star(text, capacity, 0) <= 0 ? "" : text;
            result += this->GetIdDisplayName(text, capacity, 0) <= 0 ? "" : text;
            result += this->Element(text, capacity, 0) <= 0 ? "" : text;
            result += this->Creator(text, capacity, 0) > 0 ? text : "";
            goto finished;
          }
          result += this->Star(text, capacity, 0) <= 0 ? "" : text;
          result += this->Creator(text, capacity, 0) > 0 ? text : "";
          result += this->Element(text, capacity, 0) <= 0 ? "" : text;
          result += this->GetIdDisplayName(text, capacity, 0) <= 0 ? "" : text;
        }
      }
    }
  } else {
    [&](const char* text) { result.append(text, std::strlen(text)); }(this->UnidentifiedName(text, capacity, 0) <= 0 ? "" : text);
  }

finished:
  return result;
}

// OFFSET: 0x006D3930
// FUNCTION: fn_49011
std::vector<const char*>& FindItemDescriptionLines(int id, std::map<int, std::vector<const char*>>& values) {
  // GLOBAL: gl_24728
  static std::vector<const char*> missingLines;
  const auto entry = values.find(id);
  if (entry == values.end()) {
    return missingLines;
  }

  return entry->second;
}

// OFFSET: 0x006D69C0
// FUNCTION: fn_06582
const std::vector<const char*>& FindMetalProcessItems(int id) {
  return FindItemDescriptionLines(id, g_metalProcessItems);
}

// INLINED
static void AppendReplayRecord(std::vector<unsigned char>& records, const std::vector<unsigned char>& record) {
  records.insert(records.end(), record.begin(), record.end());
}

// OFFSET: 0x006D70E0
// FUNCTION: fn_06590
std::vector<unsigned char> ITEM_INFO::Serialize() const {
  std::vector<unsigned char> result;
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_BEGIN, nullptr, 0));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_ITEM_TYPE, &this->itemType, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_ITEM_INDEX, &this->itemIndex, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_LOCATION, &this->location, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_WEAR_LOCATION, &this->wearLocation, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_QUANTITY, &this->quantity, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_PRICE, &this->price, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_REAL_PRICE, &this->realPrice, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_CARDS, this->cards, 16));
  const int id = std::atoi(this->itemId.c_str());
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_ITEM_ID, &id, 4));
  AppendReplayRecord(
    result, BuildReplayTaggedRecord(ITEM_INFO_TAG_DISPLAY_NAME, this->displayName.c_str(), static_cast<std::uint32_t>(this->displayName.size()))
  );
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_IDENTIFIED, &this->identified, 1));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_DAMAGED, &this->damaged, 1));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_REFINING_LEVEL, &this->refiningLevel, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_BIND_ON_EQUIP, &this->bindOnEquip, 2));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_EXPIRE_TIME, &this->expireTime, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_SPRITE, &this->sprite, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_GRADE, &this->grade, 2));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_OPTION_COUNT, &this->optionCount, 4));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_OPTIONS, this->options, 25));
  AppendReplayRecord(result, BuildReplayTaggedRecord(ITEM_INFO_TAG_END, nullptr, 0));
  return result;
}

// OFFSET: 0x006D8850
// FUNCTION: fn_06598
bool IsBookItem(int id) {
  return g_bookItemNames.find(id) != g_bookItemNames.end();
}

// OFFSET: 0x006D8890
// FUNCTION: fn_06599
bool IsItemCard(int id) {
  return g_itemCardNames.find(id) != g_itemCardNames.end();
}

// OFFSET: 0x006D7660
// FUNCTION: fn_06591
const char* ITEM_INFO::ResourcePath() const {
  if (this->identified == 1) {
    const int id = std::atoi(this->itemId.c_str());
    return FindItemDescription(id, g_itemDescriptions).identifiedResource;
  }

  const int id = std::atoi(this->itemId.c_str());
  return FindItemDescription(id, g_itemDescriptions).unidentifiedResource;
}

// OFFSET: 0x006D76B0
// FUNCTION: fn_06592
int ITEM_INFO::SlotCount() const {
  int id = std::atoi(this->itemId.c_str());
  return FindItemDescription(id, g_itemDescriptions).slots;
}

// OFFSET: 0x006D7740
// FUNCTION: fn_52150
const char* TextIfPositive(int count, const char* text) {
  return count > 0 ? text : "";
}

// OFFSET: 0x006D7760
// FUNCTION: fn_06594
int ITEM_INFO::UnidentifiedName(char* output, int& capacity, unsigned char consume) const {
  const int id = std::atoi(this->itemId.c_str());
  const ITEM_DESC& desc = FindItemDescription(id, g_itemDescriptions);
  if (desc.unidentifiedName) {
    return this->WriteText(output, capacity, desc.unidentifiedName, consume);
  }
  return this->WriteText(output, capacity, " ", consume);
}

// OFFSET: 0x006D3770
// FUNCTION: fn_06544
ItemCardName& FindItemCardName(int id, std::map<int, ItemCardName>& values) {
  // GLOBAL: gl_24676
  static ItemCardName missing = MakeEmptyItemCardName();
  const auto entry = values.find(id);
  return entry == values.end() ? missing : entry->second;
}

// OFFSET: 0x006D3AE0
// FUNCTION: fn_06546
ItemCardName& EnsureItemCardName(int id, std::map<int, ItemCardName>& values) {
  const auto entry = values.find(id);
  if (entry != values.end()) {
    return entry->second;
  }

  const auto inserted = values.insert({id, ItemCardName{nullptr, nullptr, nullptr}});
  return inserted.first->second;
}

// OFFSET: 0x006D3850
// FUNCTION: fn_45456
ItemMoveInfo& FindItemMoveInfo(int id, std::map<int, ItemMoveInfo>& values) {
  // GLOBAL: gl_24789
  static ItemMoveInfo missingMoveInfo;
  const auto entry = values.find(id);
  return entry == values.end() ? missingMoveInfo : entry->second;
}

// OFFSET: 0x006D5630
// FUNCTION: fn_06574
ItemCardName& FindItemCardName(int id) {
  return FindItemCardName(id, g_itemCardNames);
}

// OFFSET: 0x006D58B0
// FUNCTION: fn_06580
ItemMoveInfo& FindItemMoveInfo(int id) {
  return FindItemMoveInfo(id, g_itemMoveInfo);
}

// OFFSET: 0x006D78C0
// FUNCTION: fn_06596
void LoadItemNameTables() {
  std::vector<char*> tokens;
  g_itemDescriptions.clear();
  g_itemCardNames.clear();
  g_metalProcessItems.clear();
  g_tableStorage.Clear();
  g_bookItemNames.clear();

  if (tokens.capacity() < 20000) {
    tokens.reserve(20000);
  }

  unsigned char loaded = 0;
  const char* itemFiles[2] = {"item.txt", "eventItem.txt"};

  for (int index = 0; index < 2; ++index) {
    if (!ResourceExists(itemFiles[index], 0)) {
      continue;
    }

    g_tableStorage.LoadTokens(tokens, itemFiles[index], COMMON_OBJECT_TOKENS_HASH_OR_LINE_WITH_SENTINEL);
    std::vector<char*>::iterator cursor = tokens.begin();

    while (cursor < tokens.end()) {
      ITEM_DESC& desc = EnsureItemDescription(std::atoi(*cursor), g_itemDescriptions);
      cursor += 2;
      if (cursor >= tokens.end()) {
        ShowErrorDialog("item.txt 스크립트를 확인해주세요.", 0);
      }

      char* name = *cursor;
      if (name != nullptr) {
        g_session.ConvertTooltipText(name, name);
        name = *cursor;
      }
      desc.identifiedName = name;
      cursor += 2;
      if (cursor >= tokens.end()) {
        ShowErrorDialog("item.txt 스크립트를 확인해주세요.", 0);
      }

      while (*cursor != nullptr) {
        desc.identifiedDescription.push_back(*cursor);
        ++cursor;
      }

      ++cursor;
      if (cursor >= tokens.end()) {
        ShowErrorDialog("item.txt 스크립트를 확인해주세요.", 0);
      }

      if (*cursor == nullptr || std::strstr(*cursor, "idenitfied equal unidentified") != nullptr) {
        desc.unidentifiedName = desc.identifiedName;
        desc.unidentifiedDescription = desc.identifiedDescription;
        ++cursor;
      } else {
        g_session.ConvertTooltipText(*cursor, *cursor);
        desc.unidentifiedName = *cursor;
        cursor += 2;
        if (cursor >= tokens.end()) {
          ShowErrorDialog("item.txt 스크립트를 확인해주세요.", 0);
        }

        while (*cursor != nullptr) {
          desc.unidentifiedDescription.push_back(*cursor);
          ++cursor;
        }
      }

      ++cursor;
    }

    loaded = 1;
  }

  if (loaded == 0) {
    if (ResourceExists("EventNum2ItemDisplayNameTable.txt", 0)) {
      g_tableStorage.LoadTokens(tokens, "EventNum2ItemDisplayNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
      for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); token += 2) {
        ITEM_DESC& desc = EnsureItemDescription(std::atoi(*token), g_itemDescriptions);
        g_session.ConvertTooltipText(token[1], token[1]);
        desc.unidentifiedName = token[1];
      }
    }

    if (ResourceExists("EventNum2itemDescTable.txt", 0)) {
      int id = 0;
      g_tableStorage.LoadTokens(tokens, "EventNum2itemDescTable.txt", COMMON_OBJECT_TOKENS_HASH_OR_LINE);
      for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); ++token) {
        char* text = *token;
        if (text == nullptr || *text == '\0') {
          continue;
        }

        if (IsDecimalText(text)) {
          id = std::atoi(text);
        } else {
          DecodeMessageRot(text);
          EnsureItemDescription(id, g_itemDescriptions).unidentifiedDescription.push_back(*token);
        }
      }
    }

    if (ResourceExists("EventIdNum2ItemDisplayNameTable.txt", 0)) {
      g_tableStorage.LoadTokens(tokens, "EventIdNum2ItemDisplayNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
      for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); token += 2) {
        ITEM_DESC& desc = EnsureItemDescription(std::atoi(*token), g_itemDescriptions);
        g_session.ConvertTooltipText(token[1], token[1]);
        desc.identifiedName = token[1];
      }
    }

    if (ResourceExists("EventIdNum2itemDescTable.txt", 0)) {
      int id = 0;
      g_tableStorage.LoadTokens(tokens, "EventIdNum2itemDescTable.txt", COMMON_OBJECT_TOKENS_HASH_OR_LINE);
      for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); ++token) {
        char* text = *token;
        if (text == nullptr || *text == '\0') {
          continue;
        }

        if (IsDecimalText(text)) {
          id = std::atoi(text);
        } else {
          DecodeMessageRot(text);
          EnsureItemDescription(id, g_itemDescriptions).identifiedDescription.push_back(*token);
        }
      }
    }

    g_itemInfoMgr->SetItemInfo(g_itemDescriptions);
  }

  if (ResourceExists("EventNum2ItemResNameTable.txt", 0)) {
    g_tableStorage.LoadTokens(tokens, "EventNum2ItemResNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
    for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); token += 2) {
      ITEM_DESC& desc = EnsureItemDescription(std::atoi(*token), g_itemDescriptions);
      desc.unidentifiedResource = token[1];
    }
  }

  if (ResourceExists("EventIdNum2ItemResNameTable.txt", 0)) {
    g_tableStorage.LoadTokens(tokens, "EventIdNum2ItemResNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
    for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); token += 2) {
      ITEM_DESC& desc = EnsureItemDescription(std::atoi(*token), g_itemDescriptions);
      desc.identifiedResource = token[1];
    }
  }

  g_tableStorage.LoadTokens(tokens, "itemSlotTable.txt", COMMON_OBJECT_TOKENS_HASH);
  for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); token += 2) {
    ITEM_DESC& desc = EnsureItemDescription(std::atoi(*token), g_itemDescriptions);
    desc.descriptionFlags = std::atoi(token[1]);
  }

  g_tableStorage.LoadTokens(tokens, "itemParamTable.txt", COMMON_OBJECT_TOKENS_HASH);
  for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); token += 3) {
    ITEM_DESC& desc = EnsureItemDescription(std::atoi(*token), g_itemDescriptions);
    desc.descriptionValues.push_back(std::atoi(token[1]));
    desc.descriptionValues.push_back(std::atoi(token[2]));
  }

  g_tableStorage.LoadTokens(tokens, "CardItemNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
  for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); ++token) {
    EnsureItemCardName(std::atoi(*token), g_itemCardNames);
  }

  g_tableStorage.LoadTokens(tokens, "Num2CardIllustNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
  for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); token += 2) {
    ItemCardName& card = EnsureItemCardName(std::atoi(*token), g_itemCardNames);
    card.name = token[1];
  }

  g_tableStorage.LoadTokens(tokens, "CardPrefixNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
  for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); token += 2) {
    ItemCardName& card = EnsureItemCardName(std::atoi(*token), g_itemCardNames);
    card.prefix = token[1];
  }

  g_tableStorage.LoadTokens(tokens, "CardPostfixNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
  for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); ++token) {
    ItemCardName& card = EnsureItemCardName(std::atoi(*token), g_itemCardNames);
    card.suffix = card.prefix;
    card.prefix = "";
  }

  g_tableStorage.LoadTokens(tokens, "BookItemNameTable.txt", COMMON_OBJECT_TOKENS_HASH);
  for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); ++token) {
    EnsureItemDescriptionLines(std::atoi(*token), g_bookItemNames).push_back(*token);
  }

  int metalId = 0;
  g_tableStorage.LoadTokens(tokens, "MetalProcessItemList.txt", COMMON_OBJECT_TOKENS_HASH_OR_LINE);
  for (std::vector<char*>::iterator token = tokens.begin(); token != tokens.end(); ++token) {
    char* text = *token;
    if (text == nullptr || *text == '\0') {
      continue;
    }

    if (IsNumericText(text)) {
      metalId = std::atoi(text);
    } else {
      if (std::strlen(text) != 0) {
        EnsureItemDescriptionLines(metalId, g_metalProcessItems).push_back(*token);
      }
    }
  }

  ITEM_DESC& unknownItemDesc = FindItemDescription(0, g_itemDescriptions);
  unknownItemDesc.identifiedName = s_unknownItemName;
  unknownItemDesc.identifiedResource = "사과";
  unknownItemDesc.identifiedDescription.push_back(s_unknownItemName);
  unknownItemDesc.unidentifiedName = s_unknownItemName;
  unknownItemDesc.unidentifiedResource = "사과";
  unknownItemDesc.unidentifiedDescription.push_back(s_unknownItemName);
  ITEM_DESC& invalidItemDesc = FindItemDescription(-1, g_itemDescriptions);
  invalidItemDesc = unknownItemDesc;

  ItemCardName& sorry = FindItemCardName(0, g_itemCardNames);
  sorry.name = "sorry";
  sorry.prefix = "";
  sorry.suffix = "";
  ItemCardName& fallback = FindItemCardName(-1, g_itemCardNames);
  fallback = sorry;

  std::vector<int> moveInfo;
  if (LoadItemIntegerTable(moveInfo, "ItemMoveInfoV5.txt") && !moveInfo.empty()) {
    for (std::vector<int>::iterator value = moveInfo.begin(); value != moveInfo.end(); ++value) {
      ItemMoveInfo flags;
      flags.itemId = *value;
      if (*(++value) != 0) {
        flags.drop = true;
      }
      if (*(++value) != 0) {
        flags.trade = true;
      }
      if (*(++value) != 0) {
        flags.storage = true;
      }
      if (*(++value) != 0) {
        flags.cart = true;
      }
      if (*(++value) != 0) {
        flags.sellToNpc = true;
      }
      if (*(++value) != 0) {
        flags.mail = true;
      }
      if (*(++value) != 0) {
        flags.auction = true;
      }
      if (*(++value) != 0) {
        flags.guildStorage = true;
      }
      g_itemMoveInfo.insert(std::make_pair(flags.itemId, flags));
    }
  }
}

// OFFSET: 0x006D5650
// FUNCTION: fn_06575
std::uint32_t ITEM_INFO::CardColor() const {
  const std::uint32_t colors[5] = {0, 0x00ADFF2F, 0x0000BFFF, 0x00FFA500, 0x009400D3};
  if (this->HasCards() == true) {
    int count = 0;
    const int id = std::atoi(this->itemId.c_str());
    const int slots = FindItemDescription(id, g_itemDescriptions).slots;
    for (int index = 0; index < 4; ++index) {
      if (index >= slots && IsItemCard(CardId(*this, index))) {
        ++count;
      }
    }
    return colors[count];
  }

  return 0;
}

struct ForgedItemCards {
  /* 0000 */ unsigned char unknown_0000[4];
  /* 0004 */ unsigned char element;
  /* 0005 */ unsigned char star;
  /* 0006 */ unsigned char unknown_0006[10];
};

static_assert(sizeof(ForgedItemCards) == sizeof(ITEM_INFO::cards));

// OFFSET: 0x006D6AA0
// FUNCTION: fn_06583
int ITEM_INFO::Element(char* output, int& capacity, unsigned char consume) const {
  auto WriteText = [](char* output, int& capacity, const char* text, unsigned char consume) {
    const int error = strncpy_s(output, capacity, text, _TRUNCATE);
    if (error != 0 && error != 80) {
      return 0;
    }
    const int written = !output ? 0 : static_cast<int>(strnlen(output, capacity));
    if (consume) {
      capacity -= written;
    }
    return written;
  };
  switch (reinterpret_cast<const ForgedItemCards*>(this->cards)->element) {
  case ELE_NEUTRAL: {
    const int id = std::atoi(this->itemId.c_str());
    if (id == 2634 || id == 2635) {
      return WriteText(output, capacity, LookupMessage(MSI_MANUFACTURED_MARRIAGERING_ITEM), consume);
    }
    return WriteText(output, capacity, LookupMessage(MSI_MANUFACTURED_NORMAL_ITEM), consume);
  }
  case ELE_WATER:
    return WriteText(output, capacity, LookupMessage(MSI_MANUFACTURED_ICE_ITEM), consume);
  case ELE_EARTH:
    return WriteText(output, capacity, LookupMessage(MSI_MANUFACTURED_EARTH_ITEM), consume);
  case ELE_FIRE:
    return WriteText(output, capacity, LookupMessage(MSI_MANUFACTURED_FIRE_ITEM), consume);
  case ELE_WIND:
    return WriteText(output, capacity, LookupMessage(MSI_MANUFACTURED_WIND_ITEM), consume);
  default:
    return 0;
  }
}

// OFFSET: 0x006D6B90
// FUNCTION: fn_06584
int ITEM_INFO::Star(char* output, int& capacity, unsigned char consume) const {
  auto WriteText = [](char* output, int& capacity, const char* text, unsigned char consume) {
    const int error = strncpy_s(output, capacity, text, _TRUNCATE);
    if (error != 0 && error != 80) {
      return 0;
    }
    const int written = !output ? 0 : static_cast<int>(strnlen(output, capacity));
    if (consume) {
      capacity -= written;
    }
    return written;
  };
  switch (reinterpret_cast<const ForgedItemCards*>(this->cards)->star) {
  case 5:
    return WriteText(output, capacity, LookupMessage(MSI_ONE_STARPIECE), consume);
  case 10:
    return WriteText(output, capacity, LookupMessage(MSI_TWO_STARPIECE), consume);
  case 15:
    return WriteText(output, capacity, LookupMessage(MSI_THREE_STARPIECE), consume);
  default:
    return 0;
  }
}

// OFFSET: 0x006D6D00
// FUNCTION: fn_52151
int ITEM_INFO::FormatText(char* output, int& capacity, unsigned char consume, const char* format, ...) const {
  if (!output) {
    return 0;
  }

  va_list arguments;
  va_start(arguments, format);
  _vsnprintf_s(output, capacity, _TRUNCATE, format, arguments);
  va_end(arguments);

  const int written = static_cast<int>(strnlen(output, capacity));
  if (consume) {
    capacity -= written;
  }
  return written;
}

// OFFSET: 0x006D6D50
// FUNCTION: fn_06586
int ITEM_INFO::Apprentice(char* output, int& capacity, unsigned char consume) const {
  const char* text = LookupMessage(MSI_NAMED_PET);
  const int error = strncpy_s(output, capacity, text, _TRUNCATE);
  if (error != 0 && error != 80) {
    return 0;
  }

  const int written = !output ? 0 : static_cast<int>(strnlen(output, capacity));
  if (consume) {
    capacity -= written;
  }
  return written;
}

// OFFSET: 0x006D70A0
// FUNCTION: fn_06589
int ITEM_INFO::Refine(char* output, int& capacity, unsigned char consume) const {
  const int bytes = StringFormat(output, capacity, static_cast<std::size_t>(-1), "+%d ", this->refiningLevel);

  if (bytes > 0) {
    if (consume) {
      capacity -= bytes;
    }

    return bytes;
  }
  return 0;
}

// INLINED
static CWorldViewMap* MapAt(const CWorldViewWorld* world, unsigned int mapIndex) {
  return world->maps[mapIndex];
}

// OFFSET: 0x006145E0
// FUNCTION: fn_04367
CWorldViewMgr::CWorldViewMgr() {
  this->screenScale = 0;
  this->dungeonColor = 0;
  this->dungeonOverlayColor = 0;
  this->dungeonFontColor = 0xFFFFFFFF;
  this->dungeonFontOutline = 0xFF000000;
  this->dungeonSelectColor = 0xFFFFFFFF;
  this->dungeonSelectTextColor = 0xFFFFFFFF;
  this->mobLevelColor = 0xFFFFFFFF;
  this->mobLevelOutline = 0xFF000000;
  this->mobColor = 0xFFFFFFFF;
  this->mobOutline = 0xFF000000;
  this->boxLineColor = 0x282828;

  const std::string base = "유저인터페이스\\worldview_interface\\wv_Sreach";
  for (int index = 0; index < 16; ++index) {
    this->searchColors[index] = 0xEEFFFFFF;
    this->searchImages[index] = base + "NoImage.bmp";
  }

  this->searchImages[0] = base + "Map.bmp";
  this->searchImages[1] = base + "Mob1.bmp";
  this->searchImages[2] = base + "Mob2.bmp";
  this->searchImages[3] = base + "Mob3.bmp";
  this->searchImages[4] = base + "Mob4.bmp";
  this->searchImages[5] = base + "Mob5.bmp";
  this->searchImages[10] = base + "Npc.bmp";
  this->searchImages[11] = base + "Npc_Mob1.bmp";
  this->searchImages[12] = base + "Npc_Mob2.bmp";
  this->searchImages[13] = base + "Npc_Mob3.bmp";
  this->searchImages[14] = base + "Npc_Mob4.bmp";
  this->searchImages[15] = base + "Npc_Mob5.bmp";

  this->runColor = 0;
  this->runFontColor = 0xFF000000;
  for (int index = 0; index < 4; ++index) {
    this->dungeonFontSize[index] = 10;
    this->mobLevelFont[index] = 10;
    this->mobFont[index] = 10;
    this->runFont[index] = 10;
  }
}

// OFFSET: 0x006152E0
// FUNCTION: fn_46320
CWorldViewMgr::~CWorldViewMgr() {
  this->ClearMarks();
  this->ClearLevels();
  this->ResetSelection();
  for (auto it = this->worlds.begin(); it != this->worlds.end(); ++it) {
    delete *it;
  }
  this->worlds.clear();
}

// OFFSET: 0x00617880
// FUNCTION: fn_46323
void CWorldViewMgr::ScaleArea(int* area, int topOffset, int textureWidth, int textureHeight) {
  if (!area) {
    return;
  }

  const float scaleX = static_cast<float>(g_renderer->viewport.width) / static_cast<float>(textureWidth);
  const float scaleY = static_cast<float>(g_renderer->viewport.height - topOffset) / static_cast<float>(textureHeight);
  area[0] = static_cast<int>(static_cast<float>(area[0]) * scaleX + 0.5);
  area[1] = static_cast<int>(static_cast<float>(area[1]) * scaleY + 0.5) + topOffset;
  area[2] = static_cast<int>(static_cast<float>(area[2]) * scaleX + 0.5);
  area[3] = static_cast<int>(static_cast<float>(area[3]) * scaleY + 0.5) + topOffset;
}

// OFFSET: 0x006166E0
// FUNCTION: fn_04374
bool CWorldViewMgr::ScaleToScreen() {
  for (std::vector<CWorldViewWorld*>::iterator it = this->worlds.begin(); it != this->worlds.end(); ++it) {
    if (!(*it)->texture) {
      continue;
    }

    const int textureWidth = (*it)->texture->Width();
    const int textureHeight = (*it)->texture->Height();
    const auto mapEnd = (*it)->maps.end();
    for (auto mapIt = (*it)->maps.begin(); mapIt != mapEnd; ++mapIt) {
      this->ScaleArea(&(*mapIt)->left, 17, textureWidth, textureHeight);
      const auto fieldEnd = (*mapIt)->fields.end();
      for (auto fieldIt = (*mapIt)->fields.begin(); fieldIt != fieldEnd; ++fieldIt) {
        this->ScaleArea(&(*fieldIt)->left, 17, textureWidth, textureHeight);
      }
    }
  }

  return true;
}

// OFFSET: 0x006172A0
// FUNCTION: fn_46725
void CWorldViewMgr::UpdateScreenScale() {
  constexpr int firstScaleTierWidth = 640;
  constexpr int secondScaleTierWidth = 800;
  constexpr int thirdScaleTierWidth = 1024;
  const int width = g_renderer->viewport.width;
  if (width > firstScaleTierWidth) {
    if (width <= secondScaleTierWidth) {
      this->screenScale = 1;
    } else {
      this->screenScale = (width > thirdScaleTierWidth) + 2;
    }
  }
}

// OFFSET: 0x006168F0
// FUNCTION: fn_04375
void CWorldViewMgr::LoadTextures() {
  this->UpdateScreenScale();

  for (std::vector<CWorldViewWorld*>::iterator it = this->worlds.begin(); it != this->worlds.end(); ++it) {
    (*it)->LoadTexture();
  }

  if (g_session.mapPositionsScaled == 0) {
    g_session.mapPositionsScaled = this->ScaleToScreen();
    g_session.ScaleMapPositions();
  }
}

// OFFSET: 0x00616970
// FUNCTION: fn_04376
unsigned int CWorldViewMgr::FindWorld(int mapId) {
  std::string name;
  if (mapId == -1) {
    CGameMode* mode = g_modeMgr.GetGameMode();
    if (!mode) {
      return 0;
    }
    const std::string modeName(reinterpret_cast<const char*>(mode->SendMsg(MM_QUERYRSWNAME, 0, 0, 0, 0)));
    name = modeName;
  }

  for (unsigned int index = 0; index < this->worlds.size(); ++index) {
    if (this->worlds[index]->FindField(name.c_str())) {
      return index;
    }
  }

  return 0;
}

// OFFSET: 0x00616C20
// FUNCTION: fn_04377
void CWorldViewMgr::ResetSelection() {
  this->selection.worldIndex = 0;
  this->selection.mapIndex = 0;
  this->selection.name.clear();
  this->selection.area.left = 0;
  this->selection.area.top = 0;
  this->selection.area.right = 0;
  this->selection.area.bottom = 0;
  this->selection.relatedNames.clear();
}

// OFFSET: 0x00616CC0
// FUNCTION: fn_04378
bool CWorldViewMgr::SelectField(const char* name) {
  this->ResetSelection();
  if (!name) {
    return false;
  }

  unsigned int mapIndex = static_cast<unsigned int>(-1);
  for (unsigned int index = 0; index < this->worlds.size(); ++index) {
    CWorldViewField* field = this->worlds[index]->FindField(mapIndex, name);
    if (field && MapAt(this->worlds[index], mapIndex)->id >= 100) {
      this->selection.mapIndex = mapIndex;
      this->selection.worldIndex = index;
      this->selection.name = field->name;
      this->selection.area = field->area;
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00616D80
// FUNCTION: fn_04379
void CWorldViewMgr::Draw(int unused, int x, int y, int width, int height) {
  if (this->currentWorld < 0) {
    this->currentWorld = 0;
  }

  const unsigned int count = this->worlds.size();
  if (count <= static_cast<unsigned int>(this->currentWorld)) {
    this->currentWorld = count - 1;
  }

  this->worlds[this->currentWorld]->Draw(unused, x, y, width, height);
}

// OFFSET: 0x00617090
// FUNCTION: fn_46321
WorldViewRecord* CWorldViewMgr::FindMark(const char* name) {
  const std::string key(name);
  for (std::vector<WorldViewRecord>::iterator it = this->marks.begin(); it != this->marks.end(); ++it) {
    if (it->name == key) {
      return &*it;
    }
  }

  return nullptr;
}

// OFFSET: 0x00616DD0
// FUNCTION: fn_04380
bool CWorldViewMgr::AddMark(const char* name) {
  if (!name) {
    return false;
  }

  if (this->FindMark(name)) {
    return true;
  }

  unsigned int mapIndex = static_cast<unsigned int>(-1);
  for (unsigned int index = 0; index < this->worlds.size(); ++index) {
    CWorldViewField* field = this->worlds[index]->FindField(mapIndex, name);
    if (field && MapAt(this->worlds[index], mapIndex)->id >= 100) {
      WorldViewRecord mark;
      mark.worldIndex = index;
      mark.mapIndex = mapIndex;
      mark.level = 0;
      mark.name = field->name;
      mark.area = field->area;
      this->marks.push_back(mark);
      return true;
    }
  }

  return false;
}

// OFFSET: 0x00617070
// FUNCTION: fn_04381
void CWorldViewMgr::ClearMarks() {
  this->marks.clear();
}

// OFFSET: 0x006171D0
// FUNCTION: fn_04382
WorldViewRecord* CWorldViewMgr::MarkAt(int index, bool currentWorldOnly) {
  if (index < 0 || this->marks.size() <= index || (currentWorldOnly && this->marks[index].worldIndex != this->currentWorld)) {
    return nullptr;
  }

  return &this->marks[index];
}

// OFFSET: 0x00617220
// FUNCTION: fn_04383
int* CWorldViewMgr::MarkAreaAt(int index, bool currentWorldOnly) {
  if (index < 0 || this->marks.size() <= index || (currentWorldOnly && this->marks[index].worldIndex != this->currentWorld)) {
    return nullptr;
  }

  return &this->marks[index].area.left;
}

// OFFSET: 0x00617270
// FUNCTION: fn_04384
int CWorldViewMgr::MarkCount() {
  return static_cast<int>(this->marks.size());
}

// OFFSET: 0x00617290
// FUNCTION: fn_04385
int CWorldViewMgr::SelectCurrentWorld() {
  return this->currentWorld = this->FindWorld(-1);
}

// OFFSET: 0x006175F0
// FUNCTION: fn_46322
WorldViewRecord* CWorldViewMgr::FindLevel(const char* name) {
  const std::string key(name);
  for (std::vector<WorldViewRecord>::iterator it = this->levels.begin(); it != this->levels.end(); ++it) {
    if (it->name == key) {
      return &*it;
    }
  }

  return nullptr;
}

// OFFSET: 0x006172E0
// FUNCTION: fn_04386
bool CWorldViewMgr::AddLevel(const char* name, int level) {
  if (!name) {
    return false;
  }

  if (WorldViewRecord* found = this->FindLevel(name)) {
    if (level != 0) {
      const int current = found->level;
      if (level == 10000) {
        if (current < 10000) {
          found->level = current + 10000;
        }
      } else if (current >= 10000) {
        if (level > current - 10000) {
          found->level = level + 10000;
        }
      } else if (level > current) {
        found->level = level;
      }
    }
    return true;
  }

  unsigned int mapIndex = static_cast<unsigned int>(-1);
  for (unsigned int index = 0; index < this->worlds.size(); ++index) {
    CWorldViewField* field = this->worlds[index]->FindField(mapIndex, name);
    if (field && MapAt(this->worlds[index], mapIndex)->id >= 100) {
      WorldViewRecord record;
      record.worldIndex = index;
      record.mapIndex = mapIndex;
      record.name = field->name;
      record.area = field->area;
      record.level = level;
      this->levels.push_back(record);
      return true;
    }
  }

  return false;
}

// OFFSET: 0x006175D0
// FUNCTION: fn_04387
void CWorldViewMgr::ClearLevels() {
  this->levels.clear();
}

// OFFSET: 0x00617730
// FUNCTION: fn_04388
int* CWorldViewMgr::LevelAreaAt(int& kind, int index, bool currentWorldOnly) {
  if (index < 0 || this->levels.size() <= index || (currentWorldOnly && this->levels[index].worldIndex != this->currentWorld)) {
    return nullptr;
  }

  int value = this->levels[index].level;
  if (value >= 10000) {
    kind = 10;
  }
  value %= 10000;

  int delta;
  if (value > 99) {
    delta = 5;
  } else if (value > 49 && value <= 99) {
    delta = 4;
  } else if (value > 19 && value <= 49) {
    delta = 3;
  } else if (value > 4 && value <= 19) {
    delta = 2;
  } else if (value > 0 && value <= 4) {
    delta = 1;
  } else {
    delta = 0;
  }
  kind += delta;

  return &this->levels[index].area.left;
}

// OFFSET: 0x00617860
// FUNCTION: fn_04389
int CWorldViewMgr::LevelCount() {
  return static_cast<int>(this->levels.size());
}

// OFFSET: 0x00617940
// FUNCTION: fn_04390
CWorldViewWorld* CWorldViewMgr::CurrentWorld() {
  return this->worlds[this->currentWorld];
}

// OFFSET: 0x00617950
// FUNCTION: fn_04391
bool CWorldViewMgr::IsMapDisplayNameTranslated(const char* mapName) {
  const std::string placeholder = LookupMessage(MSI_NOWHERE);
  const std::string displayName = g_session.GetMapDisplayName(mapName);
  const char* translated = displayName.c_str();
  const char* untranslated = placeholder.c_str();
  return placeholder.size() != displayName.size() || std::memcmp(untranslated, translated, placeholder.size()) != 0;
}

// OFFSET: 0x00615450
// FUNCTION: fn_04373
void CWorldViewMgr::Load(LuaScript& script) {
  const bool loaded = script.Load("Lua Files\\worldviewdata\\worldviewdata_Language", true, false) &&
                      script.Load("Lua Files\\worldviewdata\\worldviewdata_list", true, false) &&
                      script.Load("Lua Files\\worldviewdata\\worldviewdata_table", true, false) &&
                      script.Load("Lua Files\\worldviewdata\\worldviewdata_f", true, false) &&
                      script.Load("Lua Files\\worldviewdata\\worldviewdata_Info", true, false);
  if (!loaded) {
    return;
  }

  int mapId = -1;
  WorldViewArea area = {};
  const char* mapName;
  const char* fieldName;
  const char* description;
  int worldIndex = 1;
  do {
    const char* imageName = nullptr;
    const char* fieldTable = nullptr;
    const char* mapTable = nullptr;
    const char* worldName = nullptr;
    if (!script.Call("queryWorld_List", "d>ssss", worldIndex, &worldName, &mapTable, &fieldTable, &imageName)) {
      char error[260] = {};
      std::sprintf(error, "queryWorld_List // Line %d 읽기 실패", worldIndex);
      MessageBoxA(hWnd, error, "Error", 0);
      break;
    }
    if (!worldName) {
      break;
    }

    CWorldViewWorld* world = new CWorldViewWorld(worldName, imageName);
    this->worlds.push_back(world);
    if (mapTable) {
      const std::string tableName(mapTable);
      if (!tableName.empty()) {
        int index = 1;
        do {
          description = nullptr;
          fieldName = nullptr;
          mapName = nullptr;
          mapId = -1;
          area.bottom = -1;
          area.right = -1;
          area.top = -1;
          area.left = -1;
          if (!script.Call("querymaptable_load", "sd>dsddddss", mapTable, index, &mapId, &mapName,
                           &area.left, &area.top, &area.right, &area.bottom, &fieldName, &description)) {
            char error[260] = {};
            std::sprintf(error, "querymaptable_load // %s Line %d 읽기 실패", mapTable, worldIndex);
            MessageBoxA(hWnd, error, "Error", 0);
            break;
          }
          if (!mapName) {
            break;
          }
          if (this->IsMapDisplayNameTranslated(mapName)) {
            CWorldViewField* field = new CWorldViewField(area, mapName, fieldName, description);
            world->AddField(mapId, mapName, field);
          }
        } while (++index < 400);
      }
    }

    if (fieldTable) {
      const std::string tableName(fieldTable);
      if (!tableName.empty()) {
        int index = 1;
        do {
          description = nullptr;
          mapName = nullptr;
          mapId = -1;
          area.bottom = -1;
          area.right = -1;
          area.top = -1;
          area.left = -1;
          if (!script.Call("queryfieldtable_load", "sd>dddddss", fieldTable, index, &mapId,
                           &area.left, &area.top, &area.right, &area.bottom, &mapName, &description)) {
            char error[260] = {};
            std::sprintf(error, "queryfieldtable_load // %s Line %d 읽기 실패", fieldTable, worldIndex);
            MessageBoxA(hWnd, error, "Error", 0);
            break;
          }
          if (!mapName) {
            break;
          }
          if (CWorldViewMap* map = world->FindMap(mapId)) {
            map->displayName = description;
            map->name = mapName;
            map->area = area;
          }
        } while (++index < 400);
      }
    }
  } while (++worldIndex < 400);

  int red = 0;
  int green = 0;
  int blue = 0;
  int fourth = 0;
  int fifth = 0;
  int sixth = 0;
  int alpha = 0;
  if (script.Call("Get_Worldview_info_Dungeon",
                  ">dddd", &red, &green, &blue, &this->dungeonOverlayColor)) {
    const std::uint32_t opacity = g_worldViewMgr.dungeonOverlayColor << 24;
    this->dungeonColor = opacity + RGB(blue, green, red);
    this->dungeonOverlayColor = opacity + 0xFFFFFF;
  }
  if (script.Call("Get_Worldview_info_Dungeon_FontColor",
                  ">dddddd", &red, &green, &blue, &fourth, &fifth, &sixth)) {
    this->dungeonFontColor = RGB(red, green, blue);
    this->dungeonFontOutline = RGB(fourth, fifth, sixth);
  }
  if (script.Call("Get_Worldview_info_Dungeon_FontSize",
                  ">dddd", &red, &green, &blue, &fourth)) {
    this->dungeonFontSize[0] = red;
    this->dungeonFontSize[1] = green;
    this->dungeonFontSize[2] = blue;
    this->dungeonFontSize[3] = fourth;
  }
  if (script.Call("Get_Worldview_info_Dungeon_SelectColor",
                  ">ddd", &red, &green, &blue)) {
    this->dungeonSelectTextColor = RGB(red, green, blue);
    this->dungeonSelectColor = RGB(blue, green, red);
  }
  if (script.Call("Get_Worldview_info_Mob_Color",
                  ">dddddd", &red, &green, &blue, &fourth, &fifth, &sixth)) {
    this->mobColor = RGB(red, green, blue);
    this->mobOutline = RGB(fourth, fifth, sixth);
  }
  if (script.Call("Get_Worldview_info_Mob_font",
                  ">dddd", &red, &green, &blue, &fourth)) {
    this->mobFont[0] = red;
    this->mobFont[1] = green;
    this->mobFont[2] = blue;
    this->mobFont[3] = fourth;
  }
  if (script.Call("Get_Worldview_info_MobLv_Color",
                  ">dddddd", &red, &green, &blue, &fourth, &fifth, &sixth)) {
    this->mobLevelColor = RGB(red, green, blue);
    this->mobLevelOutline = RGB(fourth, fifth, sixth);
  }
  if (script.Call("Get_Worldview_info_MobLv_font",
                  ">dddd", &red, &green, &blue, &fourth)) {
    this->mobLevelFont[0] = red;
    this->mobLevelFont[1] = green;
    this->mobLevelFont[2] = blue;
    this->mobLevelFont[3] = fourth;
  }
  if (script.Call("Get_Worldview_info_BoxLine_Color",
                  ">ddd", &red, &green, &blue)) {
    this->boxLineColor = RGB(blue, green, red);
  }
  if (script.Call("Get_Worldview_info_Sreach_Alpha",
                  ">ddddddd", &red, &green, &blue, &fourth, &fifth, &sixth, &alpha)) {
    this->searchColors[0] = static_cast<std::uint32_t>(red) << 24;
    this->searchColors[1] = static_cast<std::uint32_t>(green) << 24;
    this->searchColors[2] = static_cast<std::uint32_t>(blue) << 24;
    this->searchColors[3] = static_cast<std::uint32_t>(fourth) << 24;
    this->searchColors[4] = static_cast<std::uint32_t>(fifth) << 24;
    this->searchColors[5] = static_cast<std::uint32_t>(sixth) << 24;
    this->searchColors[10] = static_cast<std::uint32_t>(alpha) << 24;
    std::uint32_t* searchColor = this->searchColors;
    for (int index = 0; index < 16; ++index, ++searchColor) {
      if (script.Call("Get_Worldview_info_Sreach_Color",
                      "d>ddd", index, &red, &green, &blue)) {
        *searchColor += RGB(blue, green, red);
      }
    }
    this->searchColors[11] = this->searchColors[1];
    this->searchColors[12] = this->searchColors[2];
    this->searchColors[13] = this->searchColors[3];
    this->searchColors[14] = this->searchColors[4];
    this->searchColors[15] = this->searchColors[5];
  }
  if (script.Call("Get_Worldview_info_Run",
                  ">dddd", &red, &green, &blue, &alpha)) {
    this->runColor = (static_cast<std::uint32_t>(alpha) << 24) + RGB(blue, green, red);
  }
  if (script.Call("Get_Worldview_info_Run_fontColor",
                  ">dddddd", &red, &green, &blue, &fourth, &fifth, &sixth)) {
    this->runFontColor = RGB(red, green, blue);
    this->runFontOutline = RGB(fourth, fifth, sixth);
  }
  if (script.Call("Get_Worldview_info_Run_font",
                  ">dddd", &red, &green, &blue, &fourth)) {
    this->runFont[0] = red;
    this->runFont[1] = green;
    this->runFont[2] = blue;
    this->runFont[3] = fourth;
  }
  if (script.Call("Get_Worldview_info_SelectBox_Color",
                  ">dddd", &red, &green, &blue, &fourth)) {
    this->selectBoxColor = (static_cast<std::uint32_t>(fourth) << 24) + RGB(blue, green, red);
  }
}
