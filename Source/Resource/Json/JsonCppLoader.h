#ifndef RAGNAROK_SOURCE_RESOURCE_JSON_JSONCPPLOADER_H
#define RAGNAROK_SOURCE_RESOURCE_JSON_JSONCPPLOADER_H

#include <cstddef>
#include <list>
#include <map>
#include <string>
#include <vector>

#include <jsoncons/json.hpp>

#include "Contents/Repute/ReputeRecords.h"

struct EZ2STREffectRecord;

struct JsonSampleRecord {
  /* 0000 */ int intValue;
  /* 0004 */ std::string stringValue;
  /* 001C */ std::vector<int> intVectorValue;
  /* 0028 */ std::map<std::string, bool> boolValues;
  /* 0030 */ std::map<std::string, std::string> stringValues;
};

struct SelectPackageItemRecord {
  /* 0000 */ std::string item;
  /* 0018 */ int cnt;
  /* 001C */ int hour;
  /* 0020 */ bool guid;
  /* 0024 */ int refine;
  /* 0028 */ std::string randomOption;
  /* 0040 */ bool enabled;
};

struct NProtectAuthErrorRecord {
  /* 0000 */ std::vector<int> errorCodes;
  /* 000C */ int banCount;
  /* 0010 */ int intervalMinute;
  /* 0014 */ int blockPeriodDay;
};

struct SkillInfoRecord {
  /* 0000 */ std::map<std::string, int> maxLevel;
  /* 0008 */ std::map<std::string, std::string> type;
  /* 0010 */ std::map<std::string, std::string> pattern;
  /* 0018 */ std::map<std::string, std::vector<int>> costSp;
  /* 0020 */ std::map<std::string, std::vector<int>> range;
  /* 0028 */ std::map<std::string, std::vector<int>> castFixedDelay;
  /* 0030 */ std::map<std::string, std::vector<int>> castStatDelay;
  /* 0038 */ std::map<std::string, std::vector<int>> singlePostDelay;
  /* 0040 */ std::map<std::string, std::vector<int>> globalPostDelay;
  /* 0048 */ std::map<std::string, std::vector<int>> data1;
  /* 0050 */ std::map<std::string, std::vector<int>> data2;
  /* 0058 */ std::string unknown_0058;
};

struct FormulaRecord {
  /* 0000 */ int version;
  /* 0004 */ std::map<std::string, std::vector<std::vector<int>>> data;
};

class JsonCppLoader {
public:
  JsonCppLoader();
  virtual ~JsonCppLoader();
  jsoncons::json GetValue(const std::string& key, const jsoncons::json& node, jsoncons::json_type type);
  jsoncons::json_type GetValueType(const jsoncons::json& value);
  void Fail(const char* format, ...);
  bool LoadBson(const std::string& path);
  bool GetIntValue(const jsoncons::json& node, const std::string& key, int* out);
  bool GetDoubleValue(const jsoncons::json& node, const std::string& key, double* out);
  bool GetStringValue(const jsoncons::json& node, const std::string& key, std::string* out);
  bool GetMapStringIntValue(const jsoncons::json& node, const std::string& key, std::map<std::string, int>* out);
  bool GetMapStringStringValue(const jsoncons::json& node, const std::string& key, std::map<std::string, std::string>* out);
  bool GetMapStringIntVectorValue(const jsoncons::json& node, const std::string& key, std::map<std::string, std::vector<int>>* out);
  bool GetMapStringBoolValue(const jsoncons::json& node, const std::string& key, std::map<std::string, bool>* out);
  bool GetIntVectorValue(const jsoncons::json& node, const std::string& key, std::vector<int>* out);
  bool GetDoubleVectorValue(const jsoncons::json& node, const std::string& key, std::vector<double>* out);
  bool GetBoolValue(const jsoncons::json& node, const std::string& key, bool* out);
  bool Load(const std::string& path);
  bool Load(const std::vector<unsigned char>& buffer, bool bson);
  bool LoadBson(const std::vector<unsigned char>& buffer);
  bool LoadJson(const std::string& path);
  bool LoadJson(const std::vector<unsigned char>& buffer);
  bool GetMapIntStringData(std::map<int, std::string>* out);
  bool GetNProtectAuthErrorData(NProtectAuthErrorRecord* out);
  bool GetFormulaData(std::map<std::string, FormulaRecord>* out);
  bool GetSkillInfoData(std::map<std::string, SkillInfoRecord>* out);
  bool GetEZ2STREffect(std::map<std::string, EZ2STREffectRecord>* out);
  bool GetReputeGroupData(std::map<int, ReputeGroupRecord>* out);
  bool GetReputeInfoData(std::map<int, ReputeInfoRecord>* out);
  bool GetSelectPackageItemData(std::map<std::string, std::vector<std::vector<SelectPackageItemRecord>>>* out);
  bool GetStringListData(std::vector<std::string>* out);
  bool GetStringList(std::list<std::string>* out);
  bool GetSampleData(JsonSampleRecord* out);
private:
  JsonCppLoader(const JsonCppLoader&) = delete;
public:
  /* 0008 */ jsoncons::json document;
  /* 0018 */ std::string error;
  /* 0030 */ bool loaded;
  /* 0031 */ bool succeeded;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(jsoncons::json) == 0x10);
static_assert(offsetof(JsonCppLoader, document) == 0x08);
static_assert(offsetof(JsonCppLoader, error) == 0x18);
static_assert(offsetof(JsonCppLoader, loaded) == 0x30);
static_assert(offsetof(JsonCppLoader, succeeded) == 0x31);
static_assert(sizeof(JsonCppLoader) == 0x38);
#endif

#endif
