#ifndef RAGNAROK_SOURCE_FILE_COMMONOBJECT_H
#define RAGNAROK_SOURCE_FILE_COMMONOBJECT_H

#include <any>
#include <functional>
#include <string>
#include <vector>

class CFile;

enum CommonObjectTokenMode : int {
  COMMON_OBJECT_TOKENS_HASH = 0,
  COMMON_OBJECT_TOKENS_HASH_OR_LINE = 1,
  COMMON_OBJECT_TOKENS_HASH_OR_LINE_WITH_SENTINEL = 2,
};

class CCommonObject {
public:
  // INLINED
  CCommonObject() {
    this->Clear();
  }
  // OFFSET: 0x006D50F0
  // FUNCTION: fn_52718
  virtual ~CCommonObject() {
    this->Clear();
  }
  void Clear();
  bool LoadTokens(std::vector<char*>& tokens, const char* name, int mode);
  bool LoadCsv(const char* name, std::vector<std::string> (*transform)(const std::vector<std::string>&), void (*insert)(std::vector<const char*>&));
  bool LoadCsv(
    const char* name, std::function<std::vector<std::string>(std::vector<std::string>&)> transform,
               std::function<void(std::vector<const char*>&, std::any)> insert, std::any context);

  void DecodeField(std::string& field, std::vector<std::string>& row, bool force);
private:
  int DetectEncoding(const unsigned char* data, unsigned int size) const;
  bool OpenCsv(const char* name, CFile& file);
  std::vector<std::string> ReadCsvRow(CFile& file, char separator);
  /* 0004 */ std::vector<char*> m_buffers;
  CCommonObject(const CCommonObject&) = delete;
  CCommonObject& operator=(const CCommonObject&) = delete;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CCommonObject) == 16);
#endif

#endif
