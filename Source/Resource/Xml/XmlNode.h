#ifndef RAGNAROK_SOURCE_RESOURCE_XML_XMLNODE_H
#define RAGNAROK_SOURCE_RESOURCE_XML_XMLNODE_H

#include <cstdint>
#include <string>

struct XmlNode {
  explicit XmlNode(const char* name);
  ~XmlNode();
  XmlNode* AppendChild(XmlNode* node);
  XmlNode* AppendSibling(XmlNode* node);
  __declspec(noinline) void Clear();
  XmlNode* FindChild(const char* name);
  __declspec(noinline) XmlNode* FindSibling(const char* name);
  const std::string& Text();
  std::string DecodeEntity(const char* begin, const char* end);

  /* 0000 */ const char* name;
  /* 0004 */ char* sourceBegin;
  /* 0008 */ char* sourceEnd;
  /* 000C */ std::string text;
  /* 0024 */ XmlNode* sibling;
  /* 0028 */ XmlNode* child;
};

struct XmlDocument : XmlNode {
  // INLINED
  XmlDocument() : XmlNode("XMLDocument"), buffer(nullptr) {
  }
  // OFFSET: 0x00DC6F40
  // FUNCTION: fn_48404
  ~XmlDocument() {
    this->Reset();
  }
  void Reset();
  char* TerminateName(char* begin, char* end);
  char* ParseElement(XmlNode* parent, char* cursor, char* end);
  char* ParseElements(XmlNode* parent, char* cursor, char* end);
  bool Parse(const char* begin, const char* end);

  /* 002C */ void* buffer;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(XmlNode) == 44);
static_assert(sizeof(XmlDocument) == 48);
#endif

#endif
