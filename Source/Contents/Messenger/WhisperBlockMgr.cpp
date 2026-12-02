#include "Contents/Messenger/WhisperBlockMgr.h"
#include "Contents/Sprites/SpriteLayerDrawing.h"
#include "Network/TextEncoding.h"

#include <map>
#include <new>

// STATIC: 0x01389940
// GLOBAL: gl_24357
CWhisperBlockMgr* g_whisperBlockMgr;

// OFFSET: 0x00610E60
// FUNCTION: fn_04322
CWhisperBlockMgr::CWhisperBlockMgr() : m_tracking(false), m_changes(0) {
  this->m_enabled = true;
}

// OFFSET: 0x00610F00
// FUNCTION: fn_46471
__declspec(noinline) CWhisperBlockMgr::~CWhisperBlockMgr() = default;

// OFFSET: 0x00611040
// FUNCTION: fn_04325
bool CWhisperBlockMgr::Initialize() {
  if (g_whisperBlockMgr) {
    return false;
  }

  g_whisperBlockMgr = new (std::nothrow) CWhisperBlockMgr;
  if (!g_whisperBlockMgr) {
    return false;
  }

  if (!g_whisperBlockMgr->m_enabled) {
    delete g_whisperBlockMgr;
    g_whisperBlockMgr = nullptr;
    return false;
  }

  return true;
}

// OFFSET: 0x00611140
// FUNCTION: fn_04326
void CWhisperBlockMgr::Shutdown() {
  if (g_whisperBlockMgr) {
    delete g_whisperBlockMgr;
    g_whisperBlockMgr = nullptr;
  }
}

// OFFSET: 0x00611000
// FUNCTION: fn_04324
void CWhisperBlockMgr::Clear() {
  if (this->m_tracking) {
    ++this->m_changes;
  }

  this->m_names.clear();
}

// OFFSET: 0x00611160
// FUNCTION: fn_04327
void CWhisperBlockMgr::Add(std::string name) {
  if (this->m_tracking) {
    ++this->m_changes;
  }

  this->m_names.insert(std::string(name.c_str()));
}

// OFFSET: 0x00611370
// FUNCTION: fn_04328
bool CWhisperBlockMgr::Contains(std::string name) const {
  return this->m_names.end() != this->m_names.find(std::string(name.c_str()));
}

// OFFSET: 0x006114D0
// FUNCTION: fn_04329
void CWhisperBlockMgr::Remove(std::string name) {
  if (this->m_tracking) {
    ++this->m_changes;
  }

  this->m_names.erase(std::string(name.c_str()));
}

// OFFSET: 0x006115F0
// FUNCTION: fn_04330
void CWhisperBlockMgr::Reset() {
  this->m_names.clear();
  this->m_tracking = false;
  this->m_changes = 0;
}

struct SpriteLayerResourcesMapDtor {
  /* 0000 */ std::map<int, SpriteLayerResources> m_layers;
  ~SpriteLayerResourcesMapDtor();
};

template __declspec(noinline) std::map<int, SpriteLayerResources>::~map();

// OFFSET: 0x007D46A0
// FUNCTION: fn_47693
SpriteLayerResourcesMapDtor::~SpriteLayerResourcesMapDtor() {
}

struct TreeStringIntDtor {
  /* 0000 */ std::map<std::string, int>::_Mybase m_tree;
  ~TreeStringIntDtor();
};

template __declspec(noinline) std::map<std::string, int>::_Mybase::~_Tree();

// OFFSET: 0x00518F90
// FUNCTION: fn_47696
TreeStringIntDtor::~TreeStringIntDtor() {
}

struct MapStringIntDtor {
  /* 0000 */ std::map<std::string, int> m_map;
  ~MapStringIntDtor();
};

template __declspec(noinline) std::map<std::string, int>::~map();

// OFFSET: 0x00519F30
// FUNCTION: fn_47697
MapStringIntDtor::~MapStringIntDtor() {
}

using TreeNodeStringInt = std::_Tree_node<std::pair<const std::string, int>, void*>;
using AllocTreeNodeStringInt = std::allocator<TreeNodeStringInt>;

struct AllocConstructPtrDtor {
  /* 0000 */ std::_Alloc_construct_ptr<AllocTreeNodeStringInt> m_ptr;
  ~AllocConstructPtrDtor();
};

template __declspec(noinline) std::_Alloc_construct_ptr<AllocTreeNodeStringInt>::~_Alloc_construct_ptr();

// OFFSET: 0x00518BB0
// FUNCTION: fn_47699
AllocConstructPtrDtor::~AllocConstructPtrDtor() {
}

struct TreeTempNodeAllocDtor {
  /* 0000 */ std::_Tree_temp_node_alloc<AllocTreeNodeStringInt> m_node;
  ~TreeTempNodeAllocDtor();
};

template __declspec(noinline) std::_Tree_temp_node_alloc<AllocTreeNodeStringInt>::~_Tree_temp_node_alloc();

// OFFSET: 0x00519A50
// FUNCTION: fn_47700
TreeTempNodeAllocDtor::~TreeTempNodeAllocDtor() {
}

struct TreeTempNodeDtor {
  /* 0000 */ std::_Tree_temp_node<AllocTreeNodeStringInt> m_node;
  ~TreeTempNodeDtor();
};

template __declspec(noinline) std::_Tree_temp_node<AllocTreeNodeStringInt>::~_Tree_temp_node();

// OFFSET: 0x00519440
// FUNCTION: fn_47701
TreeTempNodeDtor::~TreeTempNodeDtor() {
}

