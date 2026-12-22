#ifndef RAGNAROK_SOURCE_UTILITY_TEXT_TEXTESCAPES_H
#define RAGNAROK_SOURCE_UTILITY_TEXT_TEXTESCAPES_H

#include <string>

void DecodeTextEscapes(std::string& text);
bool CopyTextToClipboard(std::string text);

#endif
