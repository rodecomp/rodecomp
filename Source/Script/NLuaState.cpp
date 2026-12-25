#include "Script/NLuaState.h"

#include "Contents/Tables/TableMng.h"

extern "C" {
#include <lauxlib.h>
#include <lua.h>
}
#include <memory>
#include <utility>

// GLOBAL: gl_24849
CTableMng* g_tableMng = nullptr;

// GLOBAL: gl_30413
unsigned char g_useBinaryTables = 1;

// OFFSET: 0x00CA4B60
// FUNCTION: fn_20940
void* GetEntryQueueMgr() {
  return g_tableMng;
}

bool LoadEntryQueueTable();

// OFFSET: 0x00CA4B70
// FUNCTION: fn_51654
EntryQueueInfo* GetEntryQueueInfo(unsigned int id) {
  if (g_tableMng == nullptr) {
    return nullptr;
  }
  return g_tableMng->GetEntryQueueInfo(id);
}

// OFFSET: 0x00CA4B90
// FUNCTION: fn_51657
bool CreateTableMng() {
  if (g_tableMng != nullptr) {
    delete g_tableMng;
    g_tableMng = nullptr;
  }

  g_tableMng = new CTableMng();
  if (g_tableMng == nullptr || !g_tableMng->Init()) {
    return false;
  }

  LoadEntryQueueTable();
  return true;
}

// OFFSET: 0x00CA4C60
// FUNCTION: fn_51659
bool LoadEntryQueueTable() {
  if (g_tableMng == nullptr) {
    return false;
  }
  if (!g_useBinaryTables) {
    return g_tableMng->ReadEntryQueueFromXls();
  }
  return g_tableMng->ReadEntryQueue();
}

// OFFSET: 0x00CA4C80
// FUNCTION: fn_51660
bool AddEntryQueueInfo(unsigned int id, EntryQueueInfo* info) {
  if (g_tableMng == nullptr) {
    return false;
  }
  return g_tableMng->AddEntryQueueInfo(id, info);
}

// OFFSET: 0x00CA4CA0
// FUNCTION: fn_51661
void DestroyTableMng() {
  if (g_tableMng != nullptr) {
    g_tableMng->Release();
    if (g_tableMng != nullptr) {
      delete g_tableMng;
      g_tableMng = nullptr;
    }
  }
}

// OFFSET: 0x00CA4CD0
// FUNCTION: fn_51662
bool WriteEntryQueueTable() {
  if (g_tableMng == nullptr) {
    return false;
  }
  return g_tableMng->WriteEntryQueue();
}

// OFFSET: 0x00CA4CF0
// FUNCTION: fn_20941
NLuaState::NLuaState() : m_state(nullptr), m_isValid(false) {
  this->m_state = luaL_newstate();
  if (this->m_state != nullptr) {
    this->m_isValid = true;
  }
}

// OFFSET: 0x00CA4D20
// FUNCTION: fn_20942
NLuaState::~NLuaState() {
  if (this->m_state != nullptr) {
    lua_close(this->m_state);
    this->m_state = nullptr;
  }
}

// OFFSET: 0x00CA4DF0
// FUNCTION: fn_51663
bool NLuaState::Create() {
  this->m_state = luaL_newstate();
  return this->m_state != nullptr;
}

// OFFSET: 0x00CA4E10
// FUNCTION: fn_52097
void NLuaState::Close() {
  if (this->m_state != nullptr) {
    lua_close(this->m_state);
    this->m_state = nullptr;
  }
}

// OFFSET: 0x00CA4E30
// FUNCTION: fn_46481
NLuaThread::NLuaThread(NLuaState& parent) : m_state(nullptr), m_isValid(false) {
  this->m_state = lua_newthread(parent.m_state);
  if (this->m_state != nullptr) {
    this->m_isValid = true;
  }
}

// OFFSET: 0x00CA4E80
// FUNCTION: fn_20944
NLuaThread::~NLuaThread() {
  this->m_state = nullptr;
}

// OFFSET: 0x00CA4EB0
// FUNCTION: fn_51665
bool NLuaThread::Create(NLuaState& parent) {
  this->m_state = lua_newthread(parent.m_state);
  return this->m_state != nullptr;
}
