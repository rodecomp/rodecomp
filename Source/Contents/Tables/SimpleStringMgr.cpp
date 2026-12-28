#include "Contents/Tables/SimpleStringMgr.h"
#include "Contents/Tables/MessageTable.h"
#include "File/CommonObject.h"
#include "Utility/Text/StringUtil.h"

#include <cstring>
#include <new>
#include <utility>

// GLOBAL: gl_24840
CSimpleStringMgr* g_simpleStringMgr = nullptr;

// OFFSET: 0x004645F0
// FUNCTION: fn_49052
// GLOBAL: gl_24863
static CCommonObject g_simpleStringObject;

// GLOBAL: gl_28814
const char g_emptyText[] = "";

// OFFSET: 0x007A9580
// FUNCTION: fn_09076
bool CSimpleStringMgr::Create() {
  if (g_simpleStringMgr) {
    return false;
  }

  g_simpleStringMgr = new (std::nothrow) CSimpleStringMgr();
  if (!g_simpleStringMgr) {
    return false;
  }

  if (!g_simpleStringMgr->m_initialized) {
    delete g_simpleStringMgr;
    g_simpleStringMgr = nullptr;
    return false;
  }

  return true;
}

// OFFSET: 0x007A96A0
// FUNCTION: fn_09077
void CSimpleStringMgr::Destroy() {
  if (g_simpleStringMgr) {
    delete g_simpleStringMgr;
    g_simpleStringMgr = nullptr;
  }
}

// OFFSET: 0x007A96C0
// FUNCTION: fn_51438
void CSimpleStringMgr::InsertFields(const std::vector<const char*>& fields, std::any type) {
  const int count = static_cast<int>(fields.size());
  if (count >= 2) {
    const STR_TYPE table = std::any_cast<STR_TYPE>(type);
    this->AddString(table, fields[0], fields[count - 1]);
  }
}

// OFFSET: 0x007A9C00
// FUNCTION: fn_48554
const char* CSimpleStringMgr::GetStringOrEmpty(const char* key) const {
  STR_TYPE type = static_cast<STR_TYPE>(2);
  const char* result;
  if (key == nullptr || std::strlen(key) == 0) {
    result = nullptr;
  } else {
    auto table = this->m_tables.find(type);
    if (this->m_tables.end() == table) {
      result = nullptr;
    } else {
      auto entry = table->second.find(std::string(key));
      result = table->second.end() != entry ? entry->second.c_str() : nullptr;
    }
  }
  return result != nullptr ? result : g_emptyText;
}

// OFFSET: 0x007A9DA0
// FUNCTION: fn_09079
const char* CSimpleStringMgr::GetString(const char* key) {
  STR_TYPE type = STR_TYPE_EMOTION;
  if (key == nullptr || std::strlen(key) == 0) {
    return nullptr;
  }

  auto table = this->m_tables.find(type);
  if (this->m_tables.end() == table) {
    return nullptr;
  }

  auto entry = table->second.find(std::string(key));
  if (table->second.end() == entry) {
    return nullptr;
  }

  return entry->second.c_str();
}

// OFFSET: 0x007A9780
// FUNCTION: fn_09078
std::vector<std::string> CSimpleStringMgr::TransformFields(const std::vector<std::string>& fields) {
  std::vector<std::string> result;
  if (!fields.empty()) {
    result.reserve(fields.size());
  }
  for (std::string field : fields) {
    if (field.empty()) {
      field = "NO MSG";
    } else {
      ReplaceAll(field, "\\r", "\r");
      ReplaceAll(field, "\\n", "\n");
      ReplaceAll(field, "\\t", "\t");
      ReplaceAll(field, "\\'", "'");
      ReplaceAll(field, "\\\"", "\"");
      ReplaceAll(field, "\\\\", "\\");
    }
    result.push_back(std::move(field));
  }
  return result;
}

// OFFSET: 0x007AA270
// FUNCTION: fn_09080
void CSimpleStringMgr::Init() {
  this->LoadCsv("simplemsg\\msg_emotion.csv",
                [this](const std::vector<std::string>& fields) { return this->TransformFields(fields); },
                [this](const std::vector<const char*>& fields, std::any context) { this->InsertFields(fields, context); },
                STR_TYPE_EMOTION);
}

// OFFSET: 0x007AA360
// FUNCTION: fn_09081
void CSimpleStringMgr::LoadCsv(const char* name, std::function<std::vector<std::string>(std::vector<std::string>&)> transform,
                              std::function<void(std::vector<const char*>&, std::any)> insert, std::any context) {
  g_simpleStringObject.LoadCsv(name, transform, insert, context);
}

// OFFSET: 0x007AA4A0
// FUNCTION: fn_09082
void CSimpleStringMgr::AddString(STR_TYPE type, const char* key, const char* value) {
  if (IsNullOrEmpty(key) || IsNullOrEmpty(value)) {
    return;
  }

  auto table = this->m_tables.find(type);
  if (this->m_tables.end() == table) {
    std::unordered_map<std::string, std::string> entries;
    entries.emplace(key, value);
    this->m_tables.emplace(type, std::move(entries));
  } else {
    table->second.try_emplace(std::string(key), value);
  }
}

using MessageMap = std::unordered_map<int, std::string, MessageIdHash>;
using MessageBucket = MessageMap::_Unchecked_iterator;

// OFFSET: 0x00B00360
// FUNCTION: fn_18368
void FillMessageBuckets(MessageBucket* first, MessageBucket* last, const MessageBucket& value) {
  for (; first != last; ++first) {
    *first = value;
  }
}
