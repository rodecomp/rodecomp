#ifndef RAGNAROK_SOURCE_UTILITY_TEXT_TEXTESCAPES_H
#define RAGNAROK_SOURCE_UTILITY_TEXT_TEXTESCAPES_H

#include <string>

void DecodeTextEscapes(std::string& text);
std::string FormatHexBytes(const char* bytes);
bool CopyTextToClipboard(std::string text);
std::string RemoveEscapeCharacters(const std::string& text);

#endif
