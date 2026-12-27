#ifndef RAGNAROK_SOURCE_SCRIPT_LUASCRIPT_H
#define RAGNAROK_SOURCE_SCRIPT_LUASCRIPT_H

#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <list>
#include <map>
#include <string>
#include <string_view>
#include <vector>

struct lua_State;

enum LuaTableKeyType : int {
  LUA_TABLE_KEY_INTEGER = 0,
  LUA_TABLE_KEY_STRING = 1,
  LUA_TABLE_KEY_UNKNOWN_2 = 2,
};

int AddItmeTokafraServiceMapList(lua_State* state);
int AddItmeToExceptionMiniMapPosList(lua_State* state);
void RegisterLuaKafraServiceMaps(lua_State* state);

class LuaScript {
public:
  LuaScript();
  ~LuaScript();
  void Open();
  bool Call(std::string function, const char* signature, ...);
  bool CallTable(std::string table, std::string function, const char* signature, ...);
  bool Execute(const void* bytes, std::size_t size);
  bool Load(const char* name, bool resourcePath, bool looseOnly);
  int GlobalInteger(const char* name);
  std::string GlobalString(const char* name);
  bool HasTable(const char* name);
  bool HasTable(int keyType, const void* key);
  bool GlobalBoolean(const char* name);
  void ClearStack();
  lua_State* CreateThread(int* reference);
  std::list<int> TableKeys(std::string_view name);
  int TableInteger(std::string table, int keyType, const void* key);
  std::string TableString(std::string table, int keyType, const void* key);
  void Close();
  void Register(std::string name, int (*function)(lua_State*));
  // INLINED
  lua_State* GetState() const {
    return this->m_state;
  }

protected:
  /* 0000 */ lua_State* m_state;

private:
  void Error(const char* caption, const char* format, ...);
  bool TableField(const char* signature, ...);
  void Register();
};

extern std::map<std::string, std::vector<std::string>> g_kafraServiceMapList;

struct MiniMapPosition;
extern std::map<std::string, MiniMapPosition> g_exceptionMiniMapPosList;

#endif
