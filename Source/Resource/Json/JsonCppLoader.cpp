#include "Resource/Json/JsonCppLoader.h"
#include "Contents/Effects/EffectResourceSwitcher.h"

#include <jsoncons_ext/bson/bson.hpp>

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <locale>
#include <regex>

struct FacetGuardHolder {
  /* 0000 */ int unknown_0000;
  /* 0004 */ std::locale::facet* facet;

  void Release() noexcept;
};

// OFFSET: 0x004F18A0
// FUNCTION: fn_52508
void FacetGuardHolder::Release() noexcept {
  if (this->facet != nullptr) {
    delete this->facet->_Decref();
  }
}

template <>
// OFFSET: 0x00518A70
// FUNCTION: fn_52510
constexpr std::_Alloc_construct_ptr<std::allocator<std::_List_node<std::string, void*>>>::~_Alloc_construct_ptr() {
  if (this->_Ptr) {
    this->_Al.deallocate(this->_Ptr, 1);
  }
}

template <>
// OFFSET: 0x00519050
// FUNCTION: fn_52520
inline std::map<std::string, std::vector<int>>::_Mybase::~_Tree() noexcept {
  const auto scary = this->_Get_scary();
  scary->_Erase_head(this->_Getal());
}

namespace {
  // INLINED
  jsoncons::json_type NormalizeValueType(const jsoncons::json& value) {
    const jsoncons::json_type type = value.type();
    if (type == jsoncons::json_type::uint64_value) {
      return jsoncons::json_type::int64_value;
    }

    return type;
  }
}

// OFFSET: 0x004F3690
// FUNCTION: fn_00483
jsoncons::json JsonCppLoader::GetValue(const std::string& key, const jsoncons::json& node, jsoncons::json_type type) {
  if (node.is_null() == true) {
    return jsoncons::json::null();
  }

  if (!node.is_object()) {
    return jsoncons::json::null();
  }

  if (node.object_range().end() == node.find(key)) {
    return jsoncons::json::null();
  }

  jsoncons::json value = node.at(key);
  if (NormalizeValueType(value) != type) {
    return jsoncons::json::null();
  }
  return value;
}

// OFFSET: 0x004F3820
// FUNCTION: fn_00484
__declspec(noinline) jsoncons::json_type JsonCppLoader::GetValueType(const jsoncons::json& value) {
  return NormalizeValueType(value);
}

// OFFSET: 0x00509940
// FUNCTION: fn_00891
bool JsonCppLoader::GetMapStringBoolValue(const jsoncons::json& node, const std::string& key, std::map<std::string, bool>* out) {
  jsoncons::json value = this->GetValue(key, node, jsoncons::json_type::object_value);
  if (value.is_null() == true) {
    this->Fail("key 에 해당하는 데이터를 찾지 못했습니다. (keyName : %s)", key.c_str());
    return false;
  }

  for (auto& member : value.object_range()) {
    std::string name = member.key();
    jsoncons::json element = member.value();
    if (this->GetValueType(element) != jsoncons::json_type::bool_value) {
      this->Fail("잘못된 데이터가 입력되었습니다. boolValue 가 입력되어야 합니다. (keyName : %s)", key.c_str());
      return false;
    }

    const auto inserted = out->insert(std::map<std::string, bool>::value_type(name, element.as<bool>()));
    if (!inserted.second) {
      this->Fail("중복키가 입력되었습니다. (keyName : %s)", key.c_str());
      return false;
    }
  }

  return true;
}

// OFFSET: 0x005086D0
// FUNCTION: fn_00887
bool JsonCppLoader::GetStringValue(const jsoncons::json& node, const std::string& key, std::string* out) {
  const jsoncons::json value = this->GetValue(key, node, jsoncons::json_type::string_value);
  if (value.is_null() == true) {
    this->Fail("key 에 해당하는 데이터를 찾지 못했습니다. (keyName : %s)", key.c_str());
    return false;
  }

  *out = value.as<std::string>();
  return true;
}

// OFFSET: 0x004F3A60
// FUNCTION: fn_52158
bool JsonCppLoader::Load(const std::string& path) {
  std::smatch match;
  if (!std::regex_search(path, match, std::regex("(\\w+)(\\.json|\\.bson)"))) {
    this->Fail("error : JsonCppLoader::Load failed (reason : 지원하지 않는 파일 형식이 전달되었습니다.)");
    return false;
  }

  if (match[2].compare(".bson") == 0) {
    if (!this->LoadBson(path)) {
      return false;
    }
  } else {
    if (!this->LoadJson(path)) {
      return false;
    }
  }

  this->loaded = true;
  return true;
}

// OFFSET: 0x004F3CC0
// FUNCTION: fn_00487
bool JsonCppLoader::LoadBson(const std::string& path) {
  try {
    std::ifstream file(path.c_str(), std::ios::binary);
    if (!file.is_open()) {
      return false;
    }

    this->document = jsoncons::bson::decode_bson<jsoncons::json>(file);
    file.close();
  } catch (std::exception& exception) {
    this->Fail("error : JsonCppLoader::LoadBson failed (reason : %s)", exception.what());
    return false;
  }

  return true;
}

// OFFSET: 0x004F3ED0
// FUNCTION: fn_00489
bool JsonCppLoader::LoadJson(const std::string& path) {
  try {
    std::ifstream file(path.c_str());
    if (!file.is_open()) {
      return false;
    }

    this->document = jsoncons::json::parse(file);
    file.close();
  } catch (std::exception& exception) {
    this->Fail("error : JsonCppLoader::LoadJson failed (reason : %s)", exception.what());
    return false;
  }

  return true;
}

// OFFSET: 0x004F3C70
// FUNCTION: fn_00486
bool JsonCppLoader::Load(const std::vector<unsigned char>& buffer, bool bson) {
  if (buffer.empty()) {
    this->Fail("error : JsonCppLoader::Load failed (reason : 비어있는 버퍼가 전달되었습니다.)");
    return false;
  }

  bool parsed;
  if (bson == true) {
    parsed = this->LoadBson(buffer);
  } else {
    parsed = this->LoadJson(buffer);
  }

  if (parsed) {
    this->loaded = true;
    return true;
  }

  return false;
}

// OFFSET: 0x004F3DF0
// FUNCTION: fn_00488
__declspec(noinline) bool JsonCppLoader::LoadBson(const std::vector<unsigned char>& buffer) {
  if (buffer.empty()) {
    this->Fail("비어있는 버퍼가 전달되었습니다.");
    return false;
  }

  try {
    this->document = jsoncons::bson::decode_bson<jsoncons::json>(buffer);
  } catch (std::exception& exception) {
    this->Fail("error : JsonCppLoader::LoadBson failed (reason : %s)", exception.what());
    return false;
  }

  return true;
}

// OFFSET: 0x004F4040
// FUNCTION: fn_00490
__declspec(noinline) bool JsonCppLoader::LoadJson(const std::vector<unsigned char>& buffer) {
  if (buffer.empty()) {
    this->Fail("비어있는 버퍼가 전달되었습니다.");
    return false;
  }

  if (buffer.back() != '\0') {
    this->Fail("문자열 끝이 존재하지 않습니다.");
    return false;
  }

  try {
    this->document = jsoncons::json::parse(reinterpret_cast<const char*>(buffer.data()));
  } catch (std::exception& exception) {
    this->Fail("error : JsonCppLoader::LoadJson failed (reason : %s)", exception.what());
    return false;
  }

  return true;
}

// OFFSET: 0x004EEC60
// FUNCTION: fn_00337
JsonCppLoader::JsonCppLoader() : document(jsoncons::json::null()), loaded(false), succeeded(true) {
}

// OFFSET: 0x004F2840
// FUNCTION: fn_00446
JsonCppLoader::~JsonCppLoader() {
}

// OFFSET: 0x004F4180
// FUNCTION: fn_00491
void JsonCppLoader::Fail(const char* format, ...) {
  char buffer[0x800];
  std::memset(buffer, 0, sizeof(buffer));
  va_list arguments;
  va_start(arguments, format);
  vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, format, arguments);
  va_end(arguments);
  this->error.assign(buffer, std::strlen(buffer));
  this->succeeded = false;
}

// OFFSET: 0x00508570
// FUNCTION: fn_00886
bool JsonCppLoader::GetIntValue(const jsoncons::json& node, const std::string& key, int* out) {
  const jsoncons::json value = this->GetValue(key, node, jsoncons::json_type::int64_value);
  if (value.is_null() == true) {
    this->Fail("key 에 해당하는 데이터를 찾지 못했습니다. (keyName : %s)", key.c_str());
    return false;
  }

  *out = value.as<int>();
  return true;
}

// OFFSET: 0x00508620
// FUNCTION: fn_52275
bool JsonCppLoader::GetDoubleValue(const jsoncons::json& node, const std::string& key, double* out) {
  const jsoncons::json value = this->GetValue(key, node, jsoncons::json_type::double_value);
  if (value.is_null() == true) {
    this->Fail("key 에 해당하는 데이터를 찾지 못했습니다. (keyName : %s)", key.c_str());
    return false;
  }

  *out = value.as<double>();
  return true;
}

// OFFSET: 0x005087D0
// FUNCTION: fn_00888
bool JsonCppLoader::GetMapStringIntValue(const jsoncons::json& node, const std::string& key, std::map<std::string, int>* out) {
  jsoncons::json value = this->GetValue(key, node, jsoncons::json_type::object_value);
  if (value.is_null() == true) {
    this->Fail("key 에 해당하는 데이터를 찾지 못했습니다. (keyName : %s)", key.c_str());
    return false;
  }

  for (auto& member : value.object_range()) {
    std::string name = member.key();
    jsoncons::json element = member.value();
    if (this->GetValueType(element) != jsoncons::json_type::int64_value) {
      this->Fail("잘못된 데이터가 입력되었습니다. intValue 가 입력되어야 합니다. (keyName : %s)", key.c_str());
      return false;
    }

    const auto inserted = out->insert(std::map<std::string, int>::value_type(name, element.as<int>()));
    if (!inserted.second) {
      this->Fail("중복키가 입력되었습니다. (keyName : %s)", key.c_str());
      return false;
    }
  }

  return true;
}

// OFFSET: 0x00508BD0
// FUNCTION: fn_00889
bool JsonCppLoader::GetMapStringStringValue(const jsoncons::json& node, const std::string& key, std::map<std::string, std::string>* out) {
  jsoncons::json value = this->GetValue(key, node, jsoncons::json_type::object_value);
  if (value.is_null() == true) {
    this->Fail("key 에 해당하는 데이터를 찾지 못했습니다. (keyName : %s)", key.c_str());
    return false;
  }

  for (auto& member : value.object_range()) {
    std::string name = member.key();
    jsoncons::json element = member.value();
    if (this->GetValueType(element) != jsoncons::json_type::string_value) {
      this->Fail("잘못된 데이터가 입력되었습니다. stringValue 가 입력되어야 합니다. (keyName : %s)", key.c_str());
      return false;
    }

    const auto inserted = out->insert(std::map<std::string, std::string>::value_type(name, element.as<std::string>()));
    if (!inserted.second) {
      this->Fail("중복키가 입력되었습니다. (keyName : %s)", key.c_str());
      return false;
    }
  }

  return true;
}

// OFFSET: 0x00509130
// FUNCTION: fn_00890
bool JsonCppLoader::GetMapStringIntVectorValue(const jsoncons::json& node, const std::string& key, std::map<std::string, std::vector<int> >* out) {
  jsoncons::json value = this->GetValue(key, node, jsoncons::json_type::object_value);
  if (value.is_null() == true) {
    this->Fail("key 에 해당하는 데이터를 찾지 못했습니다. (keyName : %s)", key.c_str());
    return false;
  }

  for (auto& member : value.object_range()) {
    std::string name = member.key();
    jsoncons::json element = member.value();
    if (this->GetValueType(element) != jsoncons::json_type::array_value) {
      this->Fail("잘못된 데이터가 입력되었습니다. arrayValue 가 입력되어야 합니다. (keyName : %s)", key.c_str());
      return false;
    }

    std::vector<int> values;
    for (const jsoncons::json& item : element.array_range()) {
      if (this->GetValueType(item) != jsoncons::json_type::int64_value) {
        this->Fail("잘못된 데이터가 입력되었습니다. intValue 가 입력되어야 합니다. (keyName : %s)", key.c_str());
        return false;
      }

      values.push_back(item.as<int>());
    }

    const auto inserted = out->insert(std::map<std::string, std::vector<int>>::value_type(name, values));
    if (!inserted.second) {
      this->Fail("중복키가 입력되었습니다. (keyName : %s)", key.c_str());
      return false;
    }
  }

  return true;
}

// OFFSET: 0x00509D40
// FUNCTION: fn_00892
__declspec(noinline) bool JsonCppLoader::GetIntVectorValue(const jsoncons::json& node, const std::string& key, std::vector<int>* out) {
  const jsoncons::json value = this->GetValue(key, node, jsoncons::json_type::array_value);
  if (value.is_null() == true) {
    this->Fail("key 에 해당하는 데이터를 찾지 못했습니다. (keyName : %s)", key.c_str());
    return false;
  }

  auto range = value.array_range();
  for (auto it = range.begin(); it != range.end(); ++it) {
    const jsoncons::json& item = *it;
    if (this->GetValueType(item) != jsoncons::json_type::int64_value) {
      this->Fail("잘못된 데이터가 입력되었습니다. intValue 가 입력되어야 합니다. (keyName : %s)", key.c_str());
      return false;
    }

    out->push_back(item.as<int>());
  }

  return true;
}

// OFFSET: 0x00509E50
// FUNCTION: fn_48564
bool JsonCppLoader::GetDoubleVectorValue(const jsoncons::json& node, const std::string& key, std::vector<double>* out) {
  jsoncons::json value = this->GetValue(key, node, jsoncons::json_type::array_value);
  if (value.is_null() == true) {
    this->Fail("key 에 해당하는 데이터를 찾지 못했습니다. (keyName : %s)", key.c_str());
    return false;
  }

  auto range = value.array_range();
  for (const jsoncons::json& item : range) {
    if (this->GetValueType(item) != jsoncons::json_type::double_value) {
      this->Fail("잘못된 데이터가 입력되었습니다. doubleValue 가 입력되어야 합니다. (keyName : %s)", key.c_str());
      return false;
    }

    out->push_back(item.as<double>());
  }

  return true;
}

// OFFSET: 0x00509F70
// FUNCTION: fn_00893
bool JsonCppLoader::GetBoolValue(const jsoncons::json& node, const std::string& key, bool* out) {
  const jsoncons::json value = this->GetValue(key, node, jsoncons::json_type::bool_value);
  if (value.is_null() == true) {
    this->Fail("key 에 해당하는 데이터를 찾지 못했습니다. (keyName : %s)", key.c_str());
    return false;
  }

  *out = value.as_bool();
  return true;
}

// OFFSET: 0x0050A020
// FUNCTION: fn_52159
bool JsonCppLoader::GetMapIntStringData(std::map<int, std::string>* out) {
  if (!this->loaded) {
    this->Fail("초기화가 되어야 합니다.");
    return false;
  }

  for (const auto& member : this->document.object_range()) {
    const int key = atoi(member.key().c_str());
    const std::string value = member.value().as_string();
    (*out)[key] = value;
  }

  return this->succeeded;
}

// OFFSET: 0x0050A210
// FUNCTION: fn_52162
bool JsonCppLoader::GetNProtectAuthErrorData(NProtectAuthErrorRecord* out) {
  if (!this->loaded) {
    this->Fail("초기화가 되어야 합니다.");
    return false;
  }

  if (this->document.object_range().end() == this->document.find("NProtectGameGuardCSAuthErrorCode")) {
    this->Fail("키에 해당하는 데이터가 없습니다. (key : %s)", "NProtectGameGuardCSAuthErrorCode");
    return false;
  }

  const jsoncons::json node = this->document["NProtectGameGuardCSAuthErrorCode"];
  NProtectAuthErrorRecord record;
  this->GetIntVectorValue(node, "ErrorCode", &record.errorCodes);
  this->GetIntValue(node, "BanCount", &record.banCount);
  this->GetIntValue(node, "IntervalMinute", &record.intervalMinute);
  this->GetIntValue(node, "BlockPeriodDay", &record.blockPeriodDay);
  *out = record;
  return this->succeeded;
}

// OFFSET: 0x0050AE30
// FUNCTION: fn_00894
bool JsonCppLoader::GetReputeGroupData(std::map<int, ReputeGroupRecord>* out) {
  if (!this->loaded) {
    this->Fail("초기화가 되어야 합니다.");
    return false;
  }

  if (this->document.object_range().end() == this->document.find("ReputeGroup")) {
    this->Fail("키에 해당하는 데이터가 없습니다. (key : %s)", "ReputeGroup");
    return false;
  }

  for (const auto& member : this->document["ReputeGroup"].object_range()) {
    const std::string name = member.key();
    const jsoncons::json node = member.value();
    ReputeGroupRecord record;
    this->GetStringValue(node, "ID", &record.id);
    this->GetStringValue(node, "Name", &record.name);
    this->GetIntVectorValue(node, "ReputeList", &record.reputes);
    if (!out->insert({std::stoi(name), record}).second) {
      this->Fail("중복키가 입력되었습니다. (name : %s)", name.c_str());
      return false;
    }
  }

  return this->succeeded;
}

// OFFSET: 0x0050A7A0
// FUNCTION: fn_52278
bool JsonCppLoader::GetStringList(std::list<std::string>* out) {
  if (!this->loaded) {
    this->Fail("초기화가 되어야 합니다.");
    return false;
  }

  if (this->document.type() == jsoncons::json_type::array_value) {
    jsoncons::json values = this->document.array_value();
    for (auto& value : values.array_range()) {
      if (value.is_string() == true) {
        out->push_back(value.as_string());
      }
    }
  }

  return this->succeeded;
}

// OFFSET: 0x0050A9D0
// FUNCTION: fn_52283
bool JsonCppLoader::GetSampleData(JsonSampleRecord* out) {
  if (!this->loaded) {
    this->Fail("[초기화가 되어야 합니다.]");
    return false;
  }

  this->GetIntValue(this->document, "IntValue", &out->intValue);
  this->GetStringValue(this->document, "StringValue", &out->stringValue);
  this->GetIntVectorValue(this->document, "VectorIntValue", &out->intVectorValue);
  this->GetMapStringBoolValue(this->document, "MapStringBoolValue", &out->boolValues);
  this->GetMapStringStringValue(this->document, "MapStringStringValue", &out->stringValues);
  return this->succeeded;
}

// OFFSET: 0x0050B830
// FUNCTION: fn_00895
bool JsonCppLoader::GetReputeInfoData(std::map<int, ReputeInfoRecord>* out) {
  if (!this->loaded) {
    this->Fail("초기화가 되어야 합니다.");
    return false;
  }

  if (this->document.object_range().end() == this->document.find("reputeInfo")) {
    this->Fail("키에 해당하는 데이터가 없습니다. (key : %s)", "reputeInfo");
    return false;
  }

  for (const auto& member : this->document["reputeInfo"].object_range()) {
    const std::string name = member.key();
    const jsoncons::json node = member.value();
    ReputeInfoRecord record;
    this->GetStringValue(node, "Name", &record.name);
    this->GetIntValue(node, "MaxPoint_Positive", &record.maxPointPositive);
    this->GetIntValue(node, "MaxPoint_Negative", &record.maxPointNegative);
    this->GetStringValue(node, "Invisible", &record.invisible);
    if (!out->insert(std::pair<int, ReputeInfoRecord>(std::stoi(name), record)).second) {
      this->Fail("중복키가 입력되었습니다. (key : %s)", name.c_str());
      return false;
    }
  }

  return this->succeeded;
}

// OFFSET: 0x0050C2A0
// FUNCTION: fn_00896
bool JsonCppLoader::GetEZ2STREffect(std::map<std::string, EZ2STREffectRecord>* out) {
  if (!this->loaded) {
    this->Fail("초기화가 되어야 합니다.");
    return false;
  }

  if (this->document.object_range().end() == this->document.find("EZ2STREffect")) {
    this->Fail("키에 해당하는 데이터가 없습니다. (key : %s)", "EZ2STREffect");
    return false;
  }

  for (const auto& member : this->document["EZ2STREffect"].object_range()) {
    const std::string name = member.key();
    const jsoncons::json node = member.value();
    EZ2STREffectRecord record;
    this->GetStringValue(node, "FilePath", &record.name);
    this->GetDoubleValue(node, "PosX", &record.offsetX);
    this->GetDoubleValue(node, "PosY", &record.offsetY);
    this->GetBoolValue(node, "IsInfinite", &record.infinite);
    this->GetBoolValue(node, "IsFloor", &record.floor);
    this->GetBoolValue(node, "IsAboveUI", &record.aboveUi);
    this->GetStringValue(node, "SoundPath", &record.soundPath);
    this->GetBoolValue(node, "IsSoundLoop", &record.soundLoop);
    this->GetIntValue(node, "QuakeDelay", &record.quakeDelay);
    this->GetIntValue(node, "StartDelayTime", &record.startDelayTime);
    this->GetBoolValue(node, "IsToGround", &record.toGround);

    if (!out->insert(std::pair<const std::string, EZ2STREffectRecord>(name, record)).second) {
      this->Fail("중복키가 입력되었습니다. (key : %s)", name.c_str());
      return false;
    }
  }

  return this->succeeded;
}

// OFFSET: 0x0050D1B0
// FUNCTION: fn_52280
bool JsonCppLoader::GetFormulaData(std::map<std::string, FormulaRecord>* out) {
  if (!this->loaded) {
    this->Fail("초기화가 되어야 합니다.");
    return false;
  }

  if (this->document.object_range().end() == this->document.find("data")) {
    this->Fail("키에 해당하는 데이터가 없습니다. (key : %s)", "data");
    return false;
  }

  for (const auto& member : this->document["data"].object_range()) {
    const std::string name = member.key();
    jsoncons::json node = member.value();
    FormulaRecord record;
    this->GetIntValue(node, "FormulaVersion", &record.version);

    const jsoncons::json formulas = this->GetValue("FormulaData", node, jsoncons::json_type::array_value);
    if (formulas.is_null() == true) {
      this->Fail("key 에 해당하는 데이터를 찾지 못했습니다. (keyName : %s)", "FormulaData");
      return false;
    }

    if (static_cast<int>(node["FormulaData"].size()) <= record.version) {
      this->Fail("FormulaVersion 에 맞는 FormulaData 데이터가 없습니다. (key : %d)", record.version);
      return false;
    }

    for (const auto& item : node["FormulaData"][record.version].object_range()) {
      const std::string key = item.key();
      jsoncons::json value = item.value();
      if (!value.is_array()) {
        continue;
      }

      std::vector<std::vector<int>> rows;
      std::vector<int> row;
      for (jsoncons::json& element : value.array_range()) {
        const jsoncons::json_type type = this->GetValueType(element);
        if (type == jsoncons::json_type::int64_value) {
          row.push_back(element.as<int>());
        } else if (type == jsoncons::json_type::array_value) {
          row.clear();
          for (jsoncons::json& cell : element.array_range()) {
            if (this->GetValueType(cell) != jsoncons::json_type::int64_value) {
              this->Fail("잘못된 데이터가 입력되었습니다. intValue 가 입력되어야 합니다. (keyName : %s)", name.c_str());
              return false;
            }

            row.push_back(cell.as<int>());
          }
          rows.push_back(row);
        } else {
          this->Fail("잘못된 데이터가 입력되었습니다. intValue 혹은 array 가 입력되어야 합니다. (keyName : %s)", name.c_str());
          return false;
        }
      }

      if (rows.empty() && !row.empty()) {
        rows.push_back(row);
      }
      record.data.insert(std::pair<const std::string, std::vector<std::vector<int>>>(key, rows));
    }

    out->insert(std::pair<const std::string, FormulaRecord>(name, record));
  }

  return this->succeeded;
}

// OFFSET: 0x0050E020
// FUNCTION: fn_52166
bool JsonCppLoader::GetSkillInfoData(std::map<std::string, SkillInfoRecord>* out) {
  if (!this->loaded) {
    this->Fail("초기화가 되어야 합니다.");
    return false;
  }

  for (const auto& member : this->document.object_range()) {
    const std::string name = member.key();
    const jsoncons::json node = member.value();
    SkillInfoRecord record;
    this->GetMapStringIntValue(node, "SkillMaxLevel", &record.maxLevel);
    this->GetMapStringStringValue(node, "SkillType", &record.type);
    this->GetMapStringStringValue(node, "SkillPattern", &record.pattern);
    this->GetMapStringIntVectorValue(node, "SkillCostSP", &record.costSp);
    this->GetMapStringIntVectorValue(node, "SkillRange", &record.range);
    this->GetMapStringIntVectorValue(node, "SkillCastFixedDelay", &record.castFixedDelay);
    this->GetMapStringIntVectorValue(node, "SkillCastStatDelay", &record.castStatDelay);
    this->GetMapStringIntVectorValue(node, "SkillSinglePostDelay", &record.singlePostDelay);
    this->GetMapStringIntVectorValue(node, "SkillGlobalPostDelay", &record.globalPostDelay);
    this->GetMapStringIntVectorValue(node, "SkillData1", &record.data1);
    this->GetMapStringIntVectorValue(node, "SkillData2", &record.data2);
    if (!out->insert(std::pair<const std::string, SkillInfoRecord>(name, record)).second) {
      this->Fail("중복키가 입력되었습니다. (name : %s)", name.c_str());
      return false;
    }
  }

  return this->succeeded;
}

// OFFSET: 0x0050EBF0
// FUNCTION: fn_49001
bool JsonCppLoader::GetSelectPackageItemData(std::map<std::string, std::vector<std::vector<SelectPackageItemRecord>>>* out) {
  if (!this->loaded) {
    this->Fail("초기화가 되어야 합니다.");
    return false;
  }

  if (this->document.object_range().end() == this->document.find("SelectPackageItemData")) {
    this->Fail("키에 해당하는 데이터가 없습니다. (key : %s)", "SelectPackageItemData");
    return false;
  }

  for (const auto& member : this->document["SelectPackageItemData"].object_range()) {
    const std::string name = member.key();
    jsoncons::json node = member.value();

    std::vector<std::vector<SelectPackageItemRecord>> groups;
    std::size_t count = node.size();
    for (const auto& item : node.object_range()) {
      jsoncons::json value = item.value();
      if (!value.is_array()) {
        --count;
        continue;
      }
    }
    groups.resize(count);

    for (const auto& item : node.object_range()) {
      const std::string key = item.key();
      jsoncons::json value = item.value();
      if (!value.is_array()) {
        continue;
      }

      std::vector<SelectPackageItemRecord> items;
      SelectPackageItemRecord record;
      for (const auto& element : value.array_range()) {
        this->GetStringValue(element, "item", &record.item);
        this->GetIntValue(element, "cnt", &record.cnt);
        this->GetIntValue(element, "hour", &record.hour);
        this->GetBoolValue(element, "guid", &record.guid);
        this->GetIntValue(element, "refine", &record.refine);
        this->GetStringValue(element, "randomOption", &record.randomOption);
        items.push_back(record);
      }
      groups[atoi(key.c_str())] = items;
    }
    out->insert(std::map<std::string, std::vector<std::vector<SelectPackageItemRecord>>>::value_type(name, groups));
  }

  return this->succeeded;
}

// OFFSET: 0x0050FD50
// FUNCTION: fn_52170
bool JsonCppLoader::GetStringListData(std::vector<std::string>* out) {
  if (!this->loaded) {
    this->Fail("초기화가 되어야 합니다.");
    return false;
  }

  jsoncons::json& document = this->document;
  switch (document.type()) {
  case jsoncons::json_type::array_value: {
    const jsoncons::json values = document.array_value();
    for (const auto& value : values.array_range()) {
      out->emplace_back(value.as_string());
    }
    break;
  }
  case jsoncons::json_type::object_value: {
    const jsoncons::json values = document.object_value();
    for (const auto& member : values.object_range()) {
      out->emplace_back(member.value().as_string());
    }
    break;
  }
  default:
    this->Fail("invalid object type");
    break;
  }

  return this->succeeded;
}

struct JsonKeyValueDtor : jsoncons::key_value<std::string, jsoncons::json> {
  ~JsonKeyValueDtor();
};

// OFFSET: 0x004F0A50
// FUNCTION: fn_52799
JsonKeyValueDtor::~JsonKeyValueDtor() {
}

struct MapStringIntVectorDtor : std::map<std::string, std::vector<int>> {
  ~MapStringIntVectorDtor();
};

// OFFSET: 0x00519FF0
// FUNCTION: fn_52585
MapStringIntVectorDtor::~MapStringIntVectorDtor() {
}

template <>
// OFFSET: 0x00502010
// FUNCTION: fn_52698
inline void jsoncons::basic_json_parser<char, std::allocator<char>>::parse_string(jsoncons::basic_json_visitor<char>& visitor, std::error_code& ec) {
    const char* local_input_end = end_input_;
    const char* sb = input_ptr_;

    switch (state_)
    {
        case json_parse_state::string:
            goto string_u1;
        case json_parse_state::escape:
            goto escape;
        case json_parse_state::escape_u1:
            goto escape_u1;
        case json_parse_state::escape_u2:
            goto escape_u2;
        case json_parse_state::escape_u3:
            goto escape_u3;
        case json_parse_state::escape_u4:
            goto escape_u4;
        case json_parse_state::escape_expect_surrogate_pair1:
            goto escape_expect_surrogate_pair1;
        case json_parse_state::escape_expect_surrogate_pair2:
            goto escape_expect_surrogate_pair2;
        case json_parse_state::escape_u5:
            goto escape_u5;
        case json_parse_state::escape_u6:
            goto escape_u6;
        case json_parse_state::escape_u7:
            goto escape_u7;
        case json_parse_state::escape_u8:
            goto escape_u8;
        default:
            JSONCONS_UNREACHABLE();
    }

string_u1:
    while (input_ptr_ < local_input_end)
    {
        switch (*input_ptr_)
        {
            JSONCONS_ILLEGAL_CONTROL_CHARACTER:
            {
                position_ += (input_ptr_ - sb + 1);
                more_ = err_handler_(json_errc::illegal_control_character, *this);
                if (!more_)
                {
                    ec = json_errc::illegal_control_character;
                    state_ = json_parse_state::string;
                    return;
                }

                string_buffer_.append(sb,input_ptr_-sb);
                ++input_ptr_;
                state_ = json_parse_state::string;
                return;
            }
            case '\r':
            {
                position_ += (input_ptr_ - sb + 1);
                more_ = err_handler_(json_errc::illegal_character_in_string, *this);
                if (!more_)
                {
                    ec = json_errc::illegal_character_in_string;
                    state_ = json_parse_state::string;
                    return;
                }

                string_buffer_.append(sb, input_ptr_ - sb + 1);
                ++input_ptr_;
                push_state(state_);
                state_ = json_parse_state::cr;
                return;
            }
            case '\n':
            {
                ++line_;
                ++position_;
                mark_position_ = position_;
                more_ = err_handler_(json_errc::illegal_character_in_string, *this);
                if (!more_)
                {
                    ec = json_errc::illegal_character_in_string;
                    state_ = json_parse_state::string;
                    return;
                }

                string_buffer_.append(sb, input_ptr_ - sb + 1);
                ++input_ptr_;
                return;
            }
            case '\t':
            {
                position_ += (input_ptr_ - sb + 1);
                more_ = err_handler_(json_errc::illegal_character_in_string, *this);
                if (!more_)
                {
                    ec = json_errc::illegal_character_in_string;
                    state_ = json_parse_state::string;
                    return;
                }

                string_buffer_.append(sb, input_ptr_ - sb + 1);
                ++input_ptr_;
                state_ = json_parse_state::string;
                return;
            }
            case '\\':
            {
                string_buffer_.append(sb,input_ptr_-sb);
                position_ += (input_ptr_ - sb + 1);
                ++input_ptr_;
                goto escape;
            }
            case '\"':
            {
                position_ += (input_ptr_ - sb + 1);
                if (string_buffer_.length() == 0)
                {
                    end_string_value(sb,input_ptr_-sb, visitor, ec);
                    if (ec) {return;}
                }
                else
                {
                    string_buffer_.append(sb,input_ptr_-sb);
                    end_string_value(string_buffer_.data(),string_buffer_.length(), visitor, ec);
                    if (ec) {return;}
                }
                ++input_ptr_;
                return;
            }
        default:
            break;
        }
        ++input_ptr_;
    }


    {
        string_buffer_.append(sb,input_ptr_-sb);
        position_ += (input_ptr_ - sb);
        state_ = json_parse_state::string;
        return;
    }

escape:
    if (JSONCONS_UNLIKELY(input_ptr_ >= local_input_end))
    {
        state_ = json_parse_state::escape;
        return;
    }
    switch (*input_ptr_)
    {
    case '\"':
        string_buffer_.push_back('\"');
        sb = ++input_ptr_;
        ++position_;
        goto string_u1;
    case '\\':
        string_buffer_.push_back('\\');
        sb = ++input_ptr_;
        ++position_;
        goto string_u1;
    case '/':
        string_buffer_.push_back('/');
        sb = ++input_ptr_;
        ++position_;
        goto string_u1;
    case 'b':
        string_buffer_.push_back('\b');
        sb = ++input_ptr_;
        ++position_;
        goto string_u1;
    case 'f':
        string_buffer_.push_back('\f');
        sb = ++input_ptr_;
        ++position_;
        goto string_u1;
    case 'n':
        string_buffer_.push_back('\n');
        sb = ++input_ptr_;
        ++position_;
        goto string_u1;
    case 'r':
        string_buffer_.push_back('\r');
        sb = ++input_ptr_;
        ++position_;
        goto string_u1;
    case 't':
        string_buffer_.push_back('\t');
        sb = ++input_ptr_;
        ++position_;
        goto string_u1;
    case 'u':
         cp_ = 0;
         ++input_ptr_;
         ++position_;
         goto escape_u1;
    default:
        err_handler_(json_errc::illegal_escaped_character, *this);
        ec = json_errc::illegal_escaped_character;
        more_ = false;
        state_ = json_parse_state::escape;
        return;
    }

escape_u1:
    if (JSONCONS_UNLIKELY(input_ptr_ >= local_input_end))
    {
        state_ = json_parse_state::escape_u1;
        return;
    }
    {
        cp_ = append_to_codepoint(0, *input_ptr_, ec);
        if (ec)
        {
            state_ = json_parse_state::escape_u1;
            return;
        }
        ++input_ptr_;
        ++position_;
        goto escape_u2;
    }

escape_u2:
    if (JSONCONS_UNLIKELY(input_ptr_ >= local_input_end))
    {
        state_ = json_parse_state::escape_u2;
        return;
    }
    {
        cp_ = append_to_codepoint(cp_, *input_ptr_, ec);
        if (ec)
        {
            state_ = json_parse_state::escape_u2;
            return;
        }
        ++input_ptr_;
        ++position_;
        goto escape_u3;
    }

escape_u3:
    if (JSONCONS_UNLIKELY(input_ptr_ >= local_input_end))
    {
        state_ = json_parse_state::escape_u3;
        return;
    }
    {
        cp_ = append_to_codepoint(cp_, *input_ptr_, ec);
        if (ec)
        {
            state_ = json_parse_state::escape_u3;
            return;
        }
        ++input_ptr_;
        ++position_;
        goto escape_u4;
    }

escape_u4:
    if (JSONCONS_UNLIKELY(input_ptr_ >= local_input_end))
    {
        state_ = json_parse_state::escape_u4;
        return;
    }
    {
        cp_ = append_to_codepoint(cp_, *input_ptr_, ec);
        if (ec)
        {
            state_ = json_parse_state::escape_u4;
            return;
        }
        if (unicode_traits::is_high_surrogate(cp_))
        {
            ++input_ptr_;
            ++position_;
            goto escape_expect_surrogate_pair1;
        }
        else
        {
            unicode_traits::convert(&cp_, 1, string_buffer_);
            sb = ++input_ptr_;
            ++position_;
            state_ = json_parse_state::string;
            return;
        }
    }

escape_expect_surrogate_pair1:
    if (JSONCONS_UNLIKELY(input_ptr_ >= local_input_end))
    {
        state_ = json_parse_state::escape_expect_surrogate_pair1;
        return;
    }
    {
        switch (*input_ptr_)
        {
        case '\\':
            cp2_ = 0;
            ++input_ptr_;
            ++position_;
            goto escape_expect_surrogate_pair2;
        default:
            err_handler_(json_errc::expected_codepoint_surrogate_pair, *this);
            ec = json_errc::expected_codepoint_surrogate_pair;
            more_ = false;
            state_ = json_parse_state::escape_expect_surrogate_pair1;
            return;
        }
    }

escape_expect_surrogate_pair2:
    if (JSONCONS_UNLIKELY(input_ptr_ >= local_input_end))
    {
        state_ = json_parse_state::escape_expect_surrogate_pair2;
        return;
    }
    {
        switch (*input_ptr_)
        {
        case 'u':
            ++input_ptr_;
            ++position_;
            goto escape_u5;
        default:
            err_handler_(json_errc::expected_codepoint_surrogate_pair, *this);
            ec = json_errc::expected_codepoint_surrogate_pair;
            more_ = false;
            state_ = json_parse_state::escape_expect_surrogate_pair2;
            return;
        }
    }

escape_u5:
    if (JSONCONS_UNLIKELY(input_ptr_ >= local_input_end))
    {
        state_ = json_parse_state::escape_u5;
        return;
    }
    {
        cp2_ = append_to_codepoint(0, *input_ptr_, ec);
        if (ec)
        {
            state_ = json_parse_state::escape_u5;
            return;
        }
    }
    ++input_ptr_;
    ++position_;
    goto escape_u6;

escape_u6:
    if (JSONCONS_UNLIKELY(input_ptr_ >= local_input_end))
    {
        state_ = json_parse_state::escape_u6;
        return;
    }
    {
        cp2_ = append_to_codepoint(cp2_, *input_ptr_, ec);
        if (ec)
        {
            state_ = json_parse_state::escape_u6;
            return;
        }
        ++input_ptr_;
        ++position_;
        goto escape_u7;
    }

escape_u7:
    if (JSONCONS_UNLIKELY(input_ptr_ >= local_input_end))
    {
        state_ = json_parse_state::escape_u7;
        return;
    }
    {
        cp2_ = append_to_codepoint(cp2_, *input_ptr_, ec);
        if (ec)
        {
            state_ = json_parse_state::escape_u7;
            return;
        }
        ++input_ptr_;
        ++position_;
        goto escape_u8;
    }

escape_u8:
    if (JSONCONS_UNLIKELY(input_ptr_ >= local_input_end))
    {
        state_ = json_parse_state::escape_u8;
        return;
    }
    {
        cp2_ = append_to_codepoint(cp2_, *input_ptr_, ec);
        if (ec)
        {
            state_ = json_parse_state::escape_u8;
            return;
        }
        uint32_t cp = 0x10000 + ((cp_ & 0x3FF) << 10) + (cp2_ & 0x3FF);
        unicode_traits::convert(&cp, 1, string_buffer_);
        sb = ++input_ptr_;
        ++position_;
        goto string_u1;
    }

    JSONCONS_UNREACHABLE();
}

template <>
// OFFSET: 0x004F83E0
// FUNCTION: fn_52558
inline bool std::_Matcher<std::string::const_iterator, char, std::regex_traits<char>, std::string::const_iterator>::_Match_pat(std::_Node_base* _Nx) {
    if (0 < _Max_stack_count && --_Max_stack_count <= 0) {
        std::_Xregex_error(std::regex_constants::error_stack);
    }

    if (0 < _Max_complexity_count && --_Max_complexity_count <= 0) {
        std::_Xregex_error(std::regex_constants::error_complexity);
    }

    bool _Failed = false;
    while (_Nx) {
        switch (_Nx->_Kind) {
        case std::_N_nop:
            break;

        case std::_N_bol:
            if ((_Mflags & std::regex_constants::match_prev_avail)
                || _Tgt_state._Cur != _Begin) {
                _Failed = *std::_Prev_iter(_Tgt_state._Cur) != std::_Meta_nl;
            } else {
                _Failed = (_Mflags & std::regex_constants::match_not_bol) != 0;
            }

            break;

        case std::_N_eol:
            if (_Tgt_state._Cur == _End) {
                _Failed = (_Mflags & std::regex_constants::match_not_eol) != 0;
            } else {
                _Failed = *_Tgt_state._Cur != std::_Meta_nl;
            }

            break;

        case std::_N_wbound:
            _Failed = _Is_wbound() == ((_Nx->_Flags & std::_Fl_negate) != 0);
            break;

        case std::_N_dot:
            if (_Tgt_state._Cur == _End || *_Tgt_state._Cur == std::_Meta_nl || *_Tgt_state._Cur == std::_Meta_cr) {
                _Failed = true;
            } else {
                ++_Tgt_state._Cur;
            }

            break;

        case std::_N_str:
            {
                std::_Node_str<char>* _Node = static_cast<std::_Node_str<char>*>(_Nx);
                std::string::const_iterator _Res0;
                if ((_Res0 = std::_Compare(_Tgt_state._Cur, _End, _Node->_Data._Str(),
                         _Node->_Data._Str() + _Node->_Data._Size(), _Traits, _Sflags))
                    != _Tgt_state._Cur) {
                    _Tgt_state._Cur = _Res0;
                } else {
                    _Failed = true;
                }

                break;
            }

        case std::_N_class:
            {
                _Failed = _Tgt_state._Cur == _End || !_Do_class(_Nx);
                break;
            }

        case std::_N_group:
            break;

        case std::_N_end_group:
            break;

        case std::_N_neg_assert:
        case std::_N_assert:
            {
                std::string::const_iterator _Ch              = _Tgt_state._Cur;
                bool _Neg            = _Nx->_Kind == std::_N_neg_assert;
                std::_Bt_state_t<std::string::const_iterator> _St = _Tgt_state;
                if (_Match_pat(static_cast<std::_Node_assert*>(_Nx)->_Child) == _Neg) {

                    _Tgt_state = _St;
                    _Failed    = true;
                } else {
                    _Tgt_state._Cur = _Ch;
                }

                break;
            }

        case std::_N_end_assert:
            _Nx = nullptr;
            break;

        case std::_N_capture:
            {
                std::_Node_capture* _Node                 = static_cast<std::_Node_capture*>(_Nx);
                _Tgt_state._Grps[_Node->_Idx]._Begin = _Tgt_state._Cur;
                for (std::size_t _Idx = _Tgt_state._Grp_valid.size(); _Node->_Idx < _Idx;) {
                    _Tgt_state._Grp_valid[--_Idx] = false;
                }

                break;
            }

        case std::_N_end_capture:
            {
                std::_Node_end_group* _Node = static_cast<std::_Node_end_group*>(_Nx);
                std::_Node_capture* _Node0  = static_cast<std::_Node_capture*>(_Node->_Back);
                if (_Cap || _Node0->_Idx != 0) {
                    _Tgt_state._Grp_valid[_Node0->_Idx] = true;
                    _Tgt_state._Grps[_Node0->_Idx]._End = _Tgt_state._Cur;
                }
                break;
            }

        case std::_N_back:
            {
                std::_Node_back* _Node = static_cast<std::_Node_back*>(_Nx);
                if (_Tgt_state._Grp_valid[_Node->_Idx]) {
                    std::string::const_iterator _Res0 = _Tgt_state._Cur;
                    std::string::const_iterator _Bx   = _Tgt_state._Grps[_Node->_Idx]._Begin;
                    std::string::const_iterator _Ex   = _Tgt_state._Grps[_Node->_Idx]._End;
                    if (_Bx != _Ex
                        && (_Res0 = std::_Compare(_Tgt_state._Cur, _End, _Bx, _Ex, _Traits, _Sflags)) == _Tgt_state._Cur) {
                        _Failed = true;
                    } else {
                        _Tgt_state._Cur = _Res0;
                    }
                }
                break;
            }

        case std::_N_if:
            if (!_Do_if(static_cast<std::_Node_if*>(_Nx))) {
                _Failed = true;
            }

            _Nx = nullptr;
            break;

        case std::_N_endif:
            break;

        case std::_N_rep:
            if (!_Do_rep(static_cast<std::_Node_rep*>(_Nx), (_Nx->_Flags & std::_Fl_greedy) != 0, 0)) {
                _Failed = true;
            }

            _Nx = nullptr;
            break;

        case std::_N_end_rep:
            {
                std::_Node_rep* _Nr      = static_cast<std::_Node_end_rep*>(_Nx)->_Begin_rep;
                std::_Loop_vals_t* _Psav = &_Loop_vals[_Nr->_Loop_number];

                if (_Nr->_Simple_loop == 0 && !_Do_rep(_Nr, (_Nr->_Flags & std::_Fl_greedy) != 0, _Psav->_Loop_idx)) {
                    _Failed = true;
                }

                _Nx = nullptr;
                break;
            }

        case std::_N_begin:
            break;

        case std::_N_end:
            if (((_Mflags & (std::regex_constants::match_not_null | std::regex_constants::_Match_not_null))
                    && _Begin == _Tgt_state._Cur)
                || (_Full && _Tgt_state._Cur != _End)) {
                _Failed = true;
            } else if (!_Matched || _Better_match()) {
                _Res     = _Tgt_state;
                _Matched = true;
            }
            _Nx = nullptr;
            break;

        case std::_N_none:
        default:
            std::_Xregex_error(std::regex_constants::error_parse);
        }

        if (_Failed) {
            _Nx = nullptr;
        } else if (_Nx) {
            _Nx = _Nx->_Next;
        }
    }

    if (0 < _Max_stack_count) {
        ++_Max_stack_count;
    }

    return !_Failed;
}
